// SPDX-License-Identifier: GPL-2.0-only
/*
 * WASP runtime block device driver
 */

#include "linux/crc32.h"
#include <linux/blk-mq.h>
#include <linux/blkdev.h>
#include <linux/errno.h>
#include <linux/highmem.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/types.h>
#include <linux/wasp_bus.h>

#define WASP_DISK_NAME "waspblk"
#define WASP_DISK_MINORS 16

enum wasp_disk_command {
	CMD_IN = 256,
	CMD_TELLG = 257,
	CMD_SEEKG = 258,
	CMD_OUT = 259,
	CMD_TELLP = 260,
	CMD_SEEKP = 261,
	CMD_FLUSH = 262,
};

enum wasp_whence {
	WHENCE_SET = 0,
	WHENCE_CUR = 1,
	WHENCE_END = 2,
};

struct wasp_disk_seek_cmd {
	int result;
	s64 pos;
	int whence;
	u64 new_pos;
} __packed;

struct wasp_disk_read_cmd {
	int result;
	void *dest;
	size_t count;
} __packed;

struct wasp_disk_out_cmd {
	int result;
	const void *src;
	size_t count;
} __packed;

struct wasp_disk {
	struct wasp_device *wdev;

	struct blk_mq_tag_set tag_set;
	struct gendisk *disk;

	u64 size_bytes;
	u64 gptr;
	u64 pptr;

	struct mutex lock;
};

static int wasp_disk_major;

static int wasp_disk_seekg(struct wasp_disk *wdisk, u64 pos, int whence)
{
	struct wasp_disk_seek_cmd cmd = {
		.result = -1,
		.pos = pos,
		.whence = whence,
		.new_pos = 0,
	};
	int ret;

	ret = wasp_bus_io(wdisk->wdev, CMD_SEEKG, &cmd, sizeof(cmd));
	if (ret)
		BUG();

	if (cmd.result)
		return -EIO;

	wdisk->gptr = cmd.new_pos;
	return 0;
}

static int wasp_disk_seekp(struct wasp_disk *wdisk, u64 pos, int whence)
{
	struct wasp_disk_seek_cmd cmd = {
		.result = -1,
		.pos = pos,
		.whence = whence,
		.new_pos = 0,
	};
	int ret;

	ret = wasp_bus_io(wdisk->wdev, CMD_SEEKP, &cmd, sizeof(cmd));
	if (ret)
		BUG();

	if (cmd.result)
		return -EIO;

	wdisk->pptr = cmd.new_pos;
	return 0;
}

static int wasp_disk_read(struct wasp_disk *wdisk, void *buf, size_t len,
			  u64 pos)
{
	struct wasp_disk_read_cmd cmd = {
		.result = -1,
		.dest = buf,
		.count = len,
	};
	int ret;

	if (wdisk->gptr != pos) {
		ret = wasp_disk_seekg(wdisk, pos, WHENCE_SET);
		if (ret)
			return ret;
	}

	ret = wasp_bus_io(wdisk->wdev, CMD_IN, &cmd, sizeof(cmd));
	if (ret)
		BUG();

	if (cmd.result)
		return -EIO;

	wdisk->gptr += len;
	return 0;
}

static int wasp_disk_write(struct wasp_disk *wdisk, const void *buf, size_t len,
			   u64 pos)
{
	struct wasp_disk_out_cmd cmd = {
		.result = -1,
		.src = buf,
		.count = len,
	};
	int ret;

	if (wdisk->pptr != pos) {
		ret = wasp_disk_seekp(wdisk, pos, WHENCE_SET);
		if (ret)
			return ret;
	}

	pr_info("WASP: disk write pos=0x%llx len=%u buf=%px crc=0x%08x\n", pos,
		len, buf, crc32_le(~0U, buf, len));
	ret = wasp_bus_io(wdisk->wdev, CMD_OUT, &cmd, sizeof(cmd));
	if (ret)
		BUG();

	if (cmd.result)
		return -EIO;

	wdisk->pptr += len;
	return 0;
}

static int wasp_disk_flush(struct wasp_disk *wdisk)
{
	int result = -1;
	int ret;

	ret = wasp_bus_io(wdisk->wdev, CMD_FLUSH, &result, sizeof(result));
	if (ret)
		BUG();

	return result ? -EIO : 0;
}

static blk_status_t wasp_disk_queue_rq(struct blk_mq_hw_ctx *hctx,
				       const struct blk_mq_queue_data *bd)
{
	struct request *rq = bd->rq;
	struct wasp_disk *wdisk = rq->q->queuedata;
	struct req_iterator iter;
	struct bio_vec bvec;
	blk_status_t status = BLK_STS_OK;
	u64 pos = blk_rq_pos(rq) << SECTOR_SHIFT;
	int ret = 0;

	blk_mq_start_request(rq);

	switch (req_op(rq)) {
	case REQ_OP_READ:
	case REQ_OP_WRITE:
		break;

	case REQ_OP_FLUSH:
		mutex_lock(&wdisk->lock);
		ret = wasp_disk_flush(wdisk);
		mutex_unlock(&wdisk->lock);
		blk_mq_end_request(rq, ret ? BLK_STS_IOERR : BLK_STS_OK);
		return ret ? BLK_STS_IOERR : BLK_STS_OK;

	default:
		pr_info("ignoring request!\n");
		blk_mq_end_request(rq, BLK_STS_IOERR);
		return BLK_STS_IOERR;
	}

	mutex_lock(&wdisk->lock);

	rq_for_each_segment(bvec, rq, iter) {
		void *kaddr = kmap_local_page(bvec.bv_page);
		char *buf = (char *)kaddr + bvec.bv_offset;
		size_t len = bvec.bv_len;

		if (req_op(rq) == REQ_OP_READ)
			ret = wasp_disk_read(wdisk, buf, len, pos);
		else
			ret = wasp_disk_write(wdisk, buf, len, pos);

		kunmap_local(kaddr);

		if (ret) {
			status = BLK_STS_IOERR;
			break;
		}

		pos += len;
	}

	mutex_unlock(&wdisk->lock);

	blk_mq_end_request(rq, status);
	return status;
}

static const struct blk_mq_ops wasp_disk_mq_ops = {
	.queue_rq = wasp_disk_queue_rq,
};

static int wasp_disk_open(struct gendisk *disk, blk_mode_t mode)
{
	return 0;
}

static void wasp_disk_release(struct gendisk *disk)
{
}

static const struct block_device_operations wasp_disk_fops = {
	.owner = THIS_MODULE,
	.open = wasp_disk_open,
	.release = wasp_disk_release,
};

static int wasp_disk_probe(struct wasp_device *wdev)
{
	struct wasp_disk *wdisk;
	u64 sectors;
	int ret;

	wdisk = kzalloc(sizeof(*wdisk), GFP_KERNEL);
	if (!wdisk)
		return -ENOMEM;

	wdisk->wdev = wdev;
	mutex_init(&wdisk->lock);

	/*
	 * Query disk size.
	 *
	 * This expects the runtime to return the new position in
	 * wasp_disk_seek_cmd.new_pos after SEEK_END.
	 */
	ret = wasp_disk_seekg(wdisk, 0, WHENCE_END);
	if (ret)
		goto err_free;

	wdisk->size_bytes = wdisk->gptr;

	ret = wasp_disk_seekg(wdisk, 0, WHENCE_SET);
	if (ret)
		goto err_free;

	wdisk->gptr = 0;
	wdisk->pptr = 0;

	if (!wdisk->size_bytes) {
		dev_err(&wdev->dev, "disk has zero size\n");
		ret = -ENODEV;
		goto err_free;
	}

	sectors = wdisk->size_bytes >> SECTOR_SHIFT;

	wdisk->tag_set.ops = &wasp_disk_mq_ops;
	wdisk->tag_set.nr_hw_queues = 1;
	wdisk->tag_set.queue_depth = 1;
	wdisk->tag_set.numa_node = NUMA_NO_NODE;
	wdisk->tag_set.cmd_size = 0;
	wdisk->tag_set.driver_data = wdisk;
	wdisk->tag_set.flags = 0;

	ret = blk_mq_alloc_tag_set(&wdisk->tag_set);
	if (ret)
		goto err_free;

	struct queue_limits lim = {
		.logical_block_size = 512,
		.physical_block_size = 512,
	};

	wdisk->disk = blk_mq_alloc_disk(&wdisk->tag_set, &lim, wdisk);
	if (IS_ERR(wdisk->disk)) {
		ret = PTR_ERR(wdisk->disk);
		wdisk->disk = NULL;
		goto err_tag_set;
	}

	wdisk->disk->major = wasp_disk_major;
	wdisk->disk->first_minor = wdev->port * WASP_DISK_MINORS;
	wdisk->disk->minors = WASP_DISK_MINORS;
	wdisk->disk->fops = &wasp_disk_fops;
	wdisk->disk->private_data = wdisk;

	snprintf(wdisk->disk->disk_name, sizeof(wdisk->disk->disk_name),
		 "waspblk%u", wdev->port);

	wdisk->disk->queue->queuedata = wdisk;

	set_capacity(wdisk->disk, sectors);

	dev_set_drvdata(&wdev->dev, wdisk);

	ret = add_disk(wdisk->disk);
	if (ret)
		goto err_put_disk;

	dev_info(&wdev->dev,
		 "registered /dev/%s size=%llu bytes sectors=%llu\n",
		 wdisk->disk->disk_name, wdisk->size_bytes, sectors);

	return 0;

err_put_disk:
	put_disk(wdisk->disk);
err_tag_set:
	blk_mq_free_tag_set(&wdisk->tag_set);
err_free:
	kfree(wdisk);
	return ret;
}

static void wasp_disk_remove(struct wasp_device *wdev)
{
	struct wasp_disk *wdisk = dev_get_drvdata(&wdev->dev);

	if (!wdisk)
		return;

	del_gendisk(wdisk->disk);
	put_disk(wdisk->disk);
	blk_mq_free_tag_set(&wdisk->tag_set);
	kfree(wdisk);

	dev_set_drvdata(&wdev->dev, NULL);
}

static const struct wasp_device_id wasp_disk_ids[] = {
	{
		.vendor_id = WASP_ASCII_ID('w', 'a', 's', 'p'),
		.device_id = WASP_ASCII_ID('d', 'i', 's', 'k'),
	},
	{}
};

static struct wasp_driver wasp_disk_driver = {
	.driver = {
		.name = "wasp_disk",
		.owner = THIS_MODULE,
	},
	.id_table = wasp_disk_ids,
	.probe = wasp_disk_probe,
	.remove = wasp_disk_remove,
};

static int wasp_disk_init(void)
{
	int ret;

	wasp_disk_major = register_blkdev(0, WASP_DISK_NAME);
	if (wasp_disk_major < 0)
		return wasp_disk_major;

	ret = wasp_driver_register(&wasp_disk_driver);
	if (ret) {
		unregister_blkdev(wasp_disk_major, WASP_DISK_NAME);
		wasp_disk_major = 0;
		return ret;
	}

	return 0;
}

static void wasp_disk_exit(void)
{
	wasp_driver_unregister(&wasp_disk_driver);

	if (wasp_disk_major > 0)
		unregister_blkdev(wasp_disk_major, WASP_DISK_NAME);
}

device_initcall(wasp_disk_init);
module_exit(wasp_disk_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("WASP runtime block device driver");
MODULE_AUTHOR("Johannes Czekay");
