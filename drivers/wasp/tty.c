#include <linux/console.h>
#include <linux/tty.h>
#include <linux/tty_flip.h>
#include <linux/wasp_bus.h>
#include <linux/interrupt.h>
#include <linux/workqueue.h>

#define WASP_TTY_MINORS 1

enum wasp_terminal_command {
	CMD_IN = 256,
	CMD_OUT = 257,
};

struct wasp_out_cmd {
	int result;
	size_t nwritten;
	size_t buflen;
	char c;
} __packed;

struct wasp_in_cmd {
	int result;
	size_t nread;
	size_t buflen;
	char buf[256];
} __packed;

struct wasp_tty_state {
	struct tty_port port;
	struct tty_driver *driver;
	struct wasp_device *wdev;
	size_t bus_port;
	bool registered;

	struct work_struct rx_work;
	int irq;
	bool irq_requested;
};

static struct wasp_tty_state wasp_tty;

static int wasp_terminal_io(unsigned int cmd, void *buf, size_t len)
{
	struct wasp_tty_state *state = &wasp_tty;

	if (!state->wdev)
		return -ENODEV;

	return wasp_bus_io(state->wdev, cmd, buf, len);
}

static int wasp_terminal_putc(char c)
{
	struct wasp_out_cmd cmd;

	memset(&cmd, 0, sizeof(cmd));
	cmd.result = -1;
	cmd.buflen = 1;
	cmd.c = c;

	wasp_terminal_io(CMD_OUT, &cmd, sizeof(cmd));

	if (cmd.result != 0)
		return -EIO;

	return 0;
}

static ssize_t wasp_tty_write(struct tty_struct *tty, const u8 *buf,
			      size_t count)
{
	size_t i;

	for (i = 0; i < count; i++) {
		if (wasp_terminal_putc(buf[i]))
			break;
	}

	return i;
}

static unsigned int wasp_tty_write_room(struct tty_struct *tty)
{
	return 4096;
}

static unsigned int wasp_tty_chars_in_buffer(struct tty_struct *tty)
{
	return 0;
}

static void wasp_tty_receive_chars(const u8 *buf, size_t len)
{
	struct wasp_tty_state *state = &wasp_tty;
	size_t n;

	if (!state->registered)
		return;

	n = tty_insert_flip_string_fixed_flag(&state->port, buf, TTY_NORMAL,
					      len);

	if (n)
		tty_flip_buffer_push(&state->port);
}

static void wasp_terminal_poll_input(void)
{
	struct wasp_in_cmd cmd;

	memset(&cmd, 0, sizeof(cmd));
	cmd.result = -1;
	cmd.buflen = sizeof(cmd.buf);

	wasp_terminal_io(CMD_IN, &cmd, sizeof(cmd));

	if (cmd.result != 0)
		return;

	if (cmd.nread > sizeof(cmd.buf))
		cmd.nread = sizeof(cmd.buf);

	if (cmd.nread) {
		wasp_tty_receive_chars(cmd.buf, cmd.nread);
	}
}

static void wasp_terminal_rx_work(struct work_struct *work)
{
	struct wasp_tty_state *state =
		container_of(work, struct wasp_tty_state, rx_work);

	if (!READ_ONCE(state->registered))
		return;

	wasp_terminal_poll_input();
}

static irqreturn_t wasp_terminal_irq(int irq, void *dev_id)
{
	struct wasp_tty_state *state = dev_id;

	if (!state || !READ_ONCE(state->registered))
		return IRQ_HANDLED;

	schedule_work(&state->rx_work);

	return IRQ_HANDLED;
}

static int wasp_tty_install(struct tty_driver *driver, struct tty_struct *tty)
{
	int ret;

	ret = tty_port_install(&wasp_tty.port, driver, tty);

	return ret;
}

static int wasp_tty_open(struct tty_struct *tty, struct file *filp)
{
	int ret;

	ret = tty_port_open(&wasp_tty.port, tty, filp);

	return ret;
}

static void wasp_tty_close(struct tty_struct *tty, struct file *filp)
{
	tty_port_close(&wasp_tty.port, tty, filp);
}

static void wasp_tty_hangup(struct tty_struct *tty)
{
	tty_port_hangup(&wasp_tty.port);
}

static int wasp_tty_ioctl(struct tty_struct *tty, unsigned int cmd,
			  unsigned long arg)
{
	return -ENOIOCTLCMD;
}

static const struct tty_operations wasp_tty_ops = {
	.install = wasp_tty_install,
	.open = wasp_tty_open,
	.close = wasp_tty_close,
	.hangup = wasp_tty_hangup,
	.write = wasp_tty_write,
	.write_room = wasp_tty_write_room,
	.chars_in_buffer = wasp_tty_chars_in_buffer,
	.ioctl = wasp_tty_ioctl,
};

static bool wasp_tty_carrier_raised(struct tty_port *port)
{
	return true;
}

static void wasp_tty_dtr_rts(struct tty_port *port, bool on)
{
	/* no modem control */
}

static int wasp_tty_activate(struct tty_port *port, struct tty_struct *tty)
{
	return 0;
}

static void wasp_tty_shutdown(struct tty_port *port)
{
}

static const struct tty_port_operations wasp_tty_port_ops = {
	.carrier_raised = wasp_tty_carrier_raised,
	.dtr_rts = wasp_tty_dtr_rts,
	.activate = wasp_tty_activate,
	.shutdown = wasp_tty_shutdown,
};

static void wasp_console_write(struct console *con, const char *s,
			       unsigned int count)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		if (s[i] == '\n')
			wasp_terminal_putc('\r');

		wasp_terminal_putc(s[i]);
	}
}

static struct tty_driver *wasp_console_device(struct console *con, int *index)
{
	pr_info("WASP: console_device con.index=%d driver=%px registered=%d\n",
		con->index, wasp_tty.driver, wasp_tty.registered);

	*index = con->index;
	return wasp_tty.driver;
}

static int wasp_console_setup(struct console *con, char *options)
{
	if (con->index < 0 || con->index >= WASP_TTY_MINORS)
		con->index = 0;

	return 0;
}

static struct console wasp_console = {
	.name = "ttyWASP",
	.write = wasp_console_write,
	.device = wasp_console_device,
	.setup = wasp_console_setup,
	.flags = CON_PRINTBUFFER,
	.index = 0,
};

static int wasp_terminal_probe(struct wasp_device *wdev)
{
	struct tty_driver *driver;
	struct device *dev;
	int ret;
	int irq = wdev->port;

	if (wasp_tty.wdev)
		return -EBUSY;

	memset(&wasp_tty, 0, sizeof(wasp_tty));

	wasp_tty.wdev = wdev;
	wasp_tty.irq = irq;

	tty_port_init(&wasp_tty.port);
	wasp_tty.port.ops = &wasp_tty_port_ops;
	tty_port_set_initialized(&wasp_tty.port, true);

	INIT_WORK(&wasp_tty.rx_work, wasp_terminal_rx_work);

	driver = tty_alloc_driver(WASP_TTY_MINORS, TTY_DRIVER_DYNAMIC_DEV);
	if (IS_ERR(driver)) {
		ret = PTR_ERR(driver);
		goto err_port;
	}

	wasp_tty.driver = driver;

	driver->driver_name = "wasp_terminal";
	driver->name = "ttyWASP";
	driver->type = TTY_DRIVER_TYPE_SYSTEM;
	driver->subtype = SYSTEM_TYPE_TTY;
	driver->init_termios = tty_std_termios;
	driver->init_termios.c_cflag |= CLOCAL | CREAD;
	driver->minor_start = 0;

	tty_set_operations(driver, &wasp_tty_ops);

	ret = tty_register_driver(driver);
	if (ret)
		goto err_driver;

	dev = tty_port_register_device(&wasp_tty.port, driver, 0, &wdev->dev);
	if (IS_ERR(dev)) {
		ret = PTR_ERR(dev);
		goto err_unregister_driver;
	}

	dev_set_drvdata(&wdev->dev, &wasp_tty);

	pr_info("WASP: terminal probe port/irq=%d\n", irq);

	ret = request_irq(irq, wasp_terminal_irq, 0, "wasp-terminal",
			  &wasp_tty);
	if (ret) {
		pr_err("WASP: request_irq(%d) failed ret=%d\n", irq, ret);
		goto err_unregister_device;
	}

	wasp_tty.irq_requested = true;
	wasp_tty.registered = true;

	register_console(&wasp_console);

	pr_info("WASP: registered ttyWASP0 irq=%d\n", irq);

	return 0;

err_unregister_device:
	tty_port_unregister_device(&wasp_tty.port, driver, 0);

err_unregister_driver:
	tty_unregister_driver(driver);

err_driver:
	tty_driver_kref_put(driver);
	wasp_tty.driver = NULL;

err_port:
	cancel_work_sync(&wasp_tty.rx_work);
	tty_port_destroy(&wasp_tty.port);
	memset(&wasp_tty, 0, sizeof(wasp_tty));
	return ret;
}

static void wasp_terminal_remove(struct wasp_device *wdev)
{
	struct tty_driver *driver = wasp_tty.driver;

	if (wasp_tty.wdev != wdev)
		return;

	wasp_tty.registered = false;

	if (wasp_tty.irq_requested) {
		free_irq(wasp_tty.irq, &wasp_tty);
		wasp_tty.irq_requested = false;
	}

	cancel_work_sync(&wasp_tty.rx_work);

	unregister_console(&wasp_console);

	if (driver) {
		tty_port_hangup(&wasp_tty.port);
		tty_port_unregister_device(&wasp_tty.port, driver, 0);
		tty_unregister_driver(driver);
		tty_driver_kref_put(driver);
	}

	tty_port_destroy(&wasp_tty.port);
	memset(&wasp_tty, 0, sizeof(wasp_tty));

	pr_info("WASP: removed ttyWASP0\n");
}

static const struct wasp_device_id wasp_terminal_ids[] = {
	{
		.vendor_id = WASP_ASCII_ID('w', 'a', 's', 'p'),
		.device_id = WASP_ASCII_ID('t', 'e', 'r', 'm'),
	},
	{}
};

static struct wasp_driver wasp_terminal_driver = {
	.driver = {
		.name = "wasp_terminal",
		.owner = THIS_MODULE,
	},
	.id_table = wasp_terminal_ids,
	.probe = wasp_terminal_probe,
	.remove = wasp_terminal_remove,
};

static int __init wasp_terminal_tty_init(void)
{
	return wasp_driver_register(&wasp_terminal_driver);
}

static void __exit wasp_terminal_tty_exit(void)
{
	wasp_driver_unregister(&wasp_terminal_driver);
}

module_init(wasp_terminal_tty_init);
module_exit(wasp_terminal_tty_exit);
