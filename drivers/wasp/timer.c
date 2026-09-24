#include <linux/interrupt.h>
#include <linux/slab.h>
#include <linux/wasp_bus.h>
#include <linux/clocksource.h>
#include <linux/clockchips.h>

#define WASP_TIMER_NAME "wasp_timer"

enum wasp_timer_command {
	CMD_START = 256,
	CMD_STOP = 257,
	CMD_SET = 258,
	CMD_TIME_GET = 259,
};

struct wasp_timer_set_cmd {
	s32 result;
	u64 timeout_ns;
	u32 repeat_count;
} __packed;

struct wasp_timer_time_get_cmd {
	s32 result;
	u64 timestamp_ns;
} __packed;

struct wasp_timer {
	struct wasp_device *wdev;
	int irq;

	struct clock_event_device ced;
	struct clocksource cs;

	bool irq_requested;
	bool clocksource_registered;
};

static struct wasp_timer *wasp_timer_global;

static void wasp_timer_io(struct wasp_timer *timer, unsigned int cmd, void *buf,
			  size_t len)
{
	int ret = wasp_bus_io(timer->wdev, cmd, buf, len);
	if (ret)
		BUG();
}

static int wasp_timer_start(struct wasp_timer *timer)
{
	s32 result = -1;

	wasp_timer_io(timer, CMD_START, &result, sizeof(result));

	return result;
}

static int wasp_timer_stop(struct wasp_timer *timer)
{
	s32 result = -1;

	wasp_timer_io(timer, CMD_STOP, &result, sizeof(result));

	return result;
}

static int wasp_timer_set(struct wasp_timer *timer, u64 timeout_ns,
			  u32 repeat_count)
{
	struct wasp_timer_set_cmd cmd;

	cmd.result = -1;
	cmd.timeout_ns = timeout_ns;
	cmd.repeat_count = repeat_count;

	wasp_timer_io(timer, CMD_SET, &cmd, sizeof(cmd));

	return cmd.result;
}

static u64 wasp_timer_time_get(struct wasp_timer *timer)
{
	struct wasp_timer_time_get_cmd cmd;

	cmd.result = -1;
	cmd.timestamp_ns = 0;

	wasp_timer_io(timer, CMD_TIME_GET, &cmd, sizeof(cmd));

	return cmd.timestamp_ns;
}

static u64 notrace wasp_timer_clocksource_read(struct clocksource *cs)
{
	struct wasp_timer *timer;

	timer = container_of(cs, struct wasp_timer, cs);

	return wasp_timer_time_get(timer);
}

static int wasp_timer_set_state_periodic(struct clock_event_device *ced)
{
	struct wasp_timer *timer;
	u64 period_ns;
	int ret;

	timer = container_of(ced, struct wasp_timer, ced);

	period_ns = NSEC_PER_SEC / HZ;

	ret = wasp_timer_set(timer, period_ns, U32_MAX);
	if (ret)
		return ret;

	return wasp_timer_start(timer);
}

static int wasp_timer_set_state_shutdown(struct clock_event_device *ced)
{
	struct wasp_timer *timer;

	timer = container_of(ced, struct wasp_timer, ced);

	return wasp_timer_stop(timer);
}

static irqreturn_t wasp_timer_irq(int irq, void *dev_id)
{
	struct wasp_timer *timer = dev_id;
	struct clock_event_device *ced = &timer->ced;

	if (ced->event_handler)
		ced->event_handler(ced);

	return IRQ_HANDLED;
}

static const struct wasp_device_id wasp_timer_ids[] = {
	{
		.vendor_id = WASP_ASCII_ID('w', 'a', 's', 'p'),
		.device_id = WASP_ASCII_ID('t', 'i', 'm', 'e'),
	},
	{}
};

static int wasp_timer_probe(struct wasp_device *wdev)
{
	struct wasp_timer *timer;
	int ret;

	timer = kzalloc(sizeof(*timer), GFP_KERNEL);
	if (!timer)
		return -ENOMEM;

	timer->wdev = wdev;
	timer->irq = wdev->port;

	dev_set_drvdata(&wdev->dev, timer);

	/*
	 * Clocksource: CMD_TIME_GET liefert ns.
	 */
	timer->cs.name = "wasp_clocksource";
	timer->cs.rating = 300;
	timer->cs.read = wasp_timer_clocksource_read;
	timer->cs.mask = CLOCKSOURCE_MASK(64);
	timer->cs.flags = CLOCK_SOURCE_IS_CONTINUOUS;

	ret = clocksource_register_hz(&timer->cs, NSEC_PER_SEC);
	if (ret) {
		pr_err("WASP: clocksource register failed ret=%d\n", ret);
		goto err_free;
	}
	timer->clocksource_registered = true;

	/*
	 * IRQ zuerst registrieren, bevor clockevents den Timer startet.
	 */
	ret = request_irq(timer->irq, wasp_timer_irq, IRQF_TIMER,
			  WASP_TIMER_NAME, timer);
	if (ret) {
		pr_err("WASP: request_irq(%d) failed ret=%d\n", timer->irq,
		       ret);
		goto err_clocksource;
	}
	timer->irq_requested = true;

	/*
	 * Clockevent: periodischer Tick.
	 */
	timer->ced.name = "wasp_clockevent";
	timer->ced.rating = 300;
	timer->ced.features = CLOCK_EVT_FEAT_PERIODIC;
	timer->ced.cpumask = cpumask_of(0);
	timer->ced.set_state_periodic = wasp_timer_set_state_periodic;
	timer->ced.set_state_shutdown = wasp_timer_set_state_shutdown;
	timer->ced.set_state_oneshot_stopped = wasp_timer_set_state_shutdown;

	clockevents_config_and_register(&timer->ced, NSEC_PER_SEC, 1000,
					0xffffffff);

	WRITE_ONCE(wasp_timer_global, timer);

	pr_info("WASP: timer registered irq=%d period=%lu ns HZ=%d\n",
		timer->irq, NSEC_PER_SEC / HZ, HZ);

	return 0;

err_clocksource:
	clocksource_unregister(&timer->cs);
err_free:
	dev_set_drvdata(&wdev->dev, NULL);
	kfree(timer);
	return ret;
}

static void wasp_timer_remove(struct wasp_device *wdev)
{
	struct wasp_timer *timer = dev_get_drvdata(&wdev->dev);

	if (!timer)
		return;

	WRITE_ONCE(wasp_timer_global, NULL);

	wasp_timer_stop(timer);

	if (timer->irq_requested)
		free_irq(timer->irq, timer);

	if (timer->clocksource_registered)
		clocksource_unregister(&timer->cs);

	dev_set_drvdata(&wdev->dev, NULL);
	kfree(timer);
}

static struct wasp_driver wasp_timer_driver = {
	.driver = {
		.name = WASP_TIMER_NAME,
		.owner = THIS_MODULE,
	},
	.id_table = wasp_timer_ids,
	.probe = wasp_timer_probe,
	.remove = wasp_timer_remove,
};

static int __init wasp_timer_init(void)
{
	return wasp_driver_register(&wasp_timer_driver);
}

static void __exit wasp_timer_exit(void)
{
	wasp_driver_unregister(&wasp_timer_driver);
}

device_initcall(wasp_timer_init);
module_exit(wasp_timer_exit);
MODULE_LICENSE("GPL");