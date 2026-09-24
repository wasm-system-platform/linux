#ifndef _LINUX_WASP_BUS_H
#define _LINUX_WASP_BUS_H

#include <linux/device.h>
#include <linux/types.h>

#define WASP_ASCII_ID(a, b, c, d)                                            \
	(((u32)(u8)(a) << 24) | ((u32)(u8)(b) << 16) | ((u32)(u8)(c) << 8) | \
	 ((u32)(u8)(d)))

struct wasp_device_id {
	u32 vendor_id;
	u32 device_id;
};

struct wasp_device {
	struct device dev;

	u32 port;
	u32 vendor_id;
	u32 device_id;
	u32 revision;
	u32 flags;
};

struct wasp_driver {
	struct device_driver driver;

	const struct wasp_device_id *id_table;

	int (*probe)(struct wasp_device *wdev);
	void (*remove)(struct wasp_device *wdev);
};

#define to_wasp_device(d) container_of(d, struct wasp_device, dev)

#define to_wasp_driver(d) container_of(d, struct wasp_driver, driver)

int wasp_driver_register(struct wasp_driver *drv);
void wasp_driver_unregister(struct wasp_driver *drv);
int wasp_bus_io(struct wasp_device *wdev, u32 cmd, void *buf, size_t len);

#endif
