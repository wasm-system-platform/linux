// SPDX-License-Identifier: GPL-2.0-only
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/device.h>
#include <linux/wasp_bus.h>

enum wasp_bus_command {
	BUS_GET_DEVICE_INFO = 0,
};

struct wasp_raw_device_info {
	u32 vendor_id;
	u32 device_id;
	u32 revision;
	u32 flags;
} __packed;

static_assert(sizeof(struct wasp_raw_device_info) == 16);

int __wasp_bus_io(u32 port, u32 cmd, void *buf, size_t len)
	__attribute__((import_module("device"), import_name("io")));

static int wasp_bus_match(struct device *dev,
			  const struct device_driver *driver)
{
	struct wasp_device *wdev = to_wasp_device(dev);
	struct wasp_driver *wdrv = to_wasp_driver(driver);
	const struct wasp_device_id *id;

	if (!wdrv->id_table)
		return 0;

	for (id = wdrv->id_table; id->vendor_id || id->device_id; id++) {
		if (id->vendor_id == wdev->vendor_id &&
		    id->device_id == wdev->device_id)
			return 1;
	}

	return 0;
}

static int wasp_bus_probe(struct device *dev)
{
	struct wasp_device *wdev = to_wasp_device(dev);
	struct wasp_driver *wdrv = to_wasp_driver(dev->driver);

	if (!wdrv->probe)
		return 0;

	return wdrv->probe(wdev);
}

static void wasp_bus_remove(struct device *dev)
{
	struct wasp_device *wdev = to_wasp_device(dev);
	struct wasp_driver *wdrv = to_wasp_driver(dev->driver);

	if (wdrv->remove)
		wdrv->remove(wdev);
}

static const struct bus_type wasp_bus_type = {
	.name = "wasp",
	.match = wasp_bus_match,
	.probe = wasp_bus_probe,
	.remove = wasp_bus_remove,
};

static void wasp_device_release(struct device *dev)
{
	struct wasp_device *wdev = to_wasp_device(dev);

	kfree(wdev);
}

int wasp_bus_io(struct wasp_device *wdev, u32 cmd, void *buf, size_t len)
{
	return __wasp_bus_io(wdev->port, cmd, buf, len);
}

int wasp_driver_register(struct wasp_driver *drv)
{
	drv->driver.bus = &wasp_bus_type;
	return driver_register(&drv->driver);
}

void wasp_driver_unregister(struct wasp_driver *drv)
{
	driver_unregister(&drv->driver);
}

static int wasp_bus_add_device(u32 port,
			       const struct wasp_raw_device_info *info)
{
	struct wasp_device *wdev;
	int ret;

	wdev = kzalloc(sizeof(*wdev), GFP_KERNEL);
	if (!wdev)
		return -ENOMEM;

	wdev->port = port;
	wdev->vendor_id = info->vendor_id;
	wdev->device_id = info->device_id;
	wdev->revision = info->revision;
	wdev->flags = info->flags;

	wdev->dev.bus = &wasp_bus_type;
	wdev->dev.release = wasp_device_release;

	dev_set_name(&wdev->dev, "wasp%u", port);

	ret = device_register(&wdev->dev);
	if (ret) {
		put_device(&wdev->dev);
		return ret;
	}

	pr_info("wasp: device port=%u vendor=%08x device=%08x rev=%u flags=%08x\n",
		port, info->vendor_id, info->device_id, info->revision,
		info->flags);

	return 0;
}

static int wasp_bus_scan(void)
{
	struct wasp_raw_device_info info;
	u32 port = 0;
	int ret;

	for (;;) {
		ret = __wasp_bus_io(port, BUS_GET_DEVICE_INFO, &info,
				    sizeof(info));
		if (ret)
			break;

		ret = wasp_bus_add_device(port, &info);
		if (ret)
			pr_err("wasp: failed to add device on port %u: %d\n",
			       port, ret);

		port++;
	}

	return 0;
}

static int wasp_bus_init(void)
{
	int ret;

	ret = bus_register(&wasp_bus_type);
	if (ret)
		return ret;

	ret = wasp_bus_scan();
	if (ret) {
		bus_unregister(&wasp_bus_type);
		return ret;
	}

	return 0;
}

subsys_initcall(wasp_bus_init);
