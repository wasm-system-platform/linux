

#include "linux/wasp_bus.h"
#include <drm/drm_atomic_helper.h>
#include <drm/drm_drv.h>
#include <drm/drm_edid.h>
#include <drm/drm_fbdev_shmem.h>
#include <drm/drm_gem_atomic_helper.h>
#include <drm/drm_gem_framebuffer_helper.h>
#include <drm/drm_gem_shmem_helper.h>
#include <drm/drm_simple_kms_helper.h>

struct wasp_drm {
        struct drm_device drm;
        struct drm_simple_display_pipe pipe;
        struct drm_connector connector;

        struct wasp_device *wdev;

        unsigned width;
        unsigned height;
};

DEFINE_DRM_GEM_FOPS(wasp_drm_fops);

static const struct drm_driver wasp_drm_driver = {
    .driver_features = DRIVER_MODESET |
                       DRIVER_GEM |
                       DRIVER_ATOMIC,

    .fops = &wasp_drm_fops,

    DRM_GEM_SHMEM_DRIVER_OPS,
    DRM_FBDEV_SHMEM_DRIVER_OPS,

    .name = "wasp",
    .desc = "WASP Virtual Display",
    .major = 1,
    .minor = 0,
};

static const struct drm_mode_config_funcs wasp_mode_config_funcs = {
    .fb_create = drm_gem_fb_create_with_dirty,
    .atomic_check = drm_atomic_helper_check,
    .atomic_commit = drm_atomic_helper_commit,
};

static int wasp_connector_get_modes(struct drm_connector *connector)
{
    struct wasp_drm *wd =
        container_of(connector, struct wasp_drm, connector);

    int count = drm_add_modes_noedid(connector,
                                     wd->width, wd->height);

    drm_set_preferred_mode(connector, wd->width, wd->height);

    return count;
}

static const struct drm_connector_helper_funcs
wasp_connector_helper_funcs = {
    .get_modes = wasp_connector_get_modes,
};

static void wasp_pipe_enable(
    struct drm_simple_display_pipe *pipe,
    struct drm_crtc_state *crtc_state,
    struct drm_plane_state *plane_state)
{
    /* Scanout aktivieren und erstes Bild übertragen */
}

static void wasp_pipe_disable(struct drm_simple_display_pipe *pipe)
{
    /* Scanout deaktivieren */
}

static void wasp_pipe_update(
    struct drm_simple_display_pipe *pipe,
    struct drm_plane_state *old_state)
{
    /* Geänderten Framebuffer an Runtime übertragen */
}

static const struct drm_simple_display_pipe_funcs
wasp_pipe_funcs = {
    .enable = wasp_pipe_enable,
    .disable = wasp_pipe_disable,
    .update = wasp_pipe_update,

    DRM_GEM_SIMPLE_DISPLAY_PIPE_SHADOW_PLANE_FUNCS,
};

static const u32 wasp_formats[] = {
    DRM_FORMAT_XRGB8888,
};

static const struct wasp_device_id wasp_display_ids[] = {
	{
		.vendor_id = WASP_ASCII_ID('w', 'a', 's', 'p'),
		.device_id = WASP_ASCII_ID('d', 'i', 's', 'p'),
	},
	{}
};

static int wasp_drm_probe(struct wasp_device *wdev)
{
    struct wasp_drm *wd;
	struct drm_device *drm;
	int ret;

    wd = devm_drm_dev_alloc(&wdev->dev,
				&wasp_drm_driver,
				struct wasp_drm, drm);
    if (IS_ERR(wd))
		return PTR_ERR(wd);

    wd->wdev = wdev;
	drm = &wd->drm;

    ret = drmm_mode_config_init(drm);
	if (ret)
		return ret;

    /*
    drm->mode_config.min_width = WASP_DISPLAY_WIDTH;
	drm->mode_config.max_width = WASP_DISPLAY_WIDTH;
	drm->mode_config.min_height = WASP_DISPLAY_HEIGHT;
	drm->mode_config.max_height = WASP_DISPLAY_HEIGHT;
	drm->mode_config.funcs = &wasp_mode_config_funcs;
    */

    drm_connector_helper_add(&wd->connector,
				 &wasp_connector_helper_funcs);

    ret = drm_connector_init(drm,
				 &wd->connector,
				 &wasp_connector_funcs,
				 DRM_MODE_CONNECTOR_VIRTUAL);
	if (ret)
		return ret;

}

static void wasp_drm_remove(struct wasp_device *wdev)
{
    


}

static struct wasp_driver wasp_display_driver = {
	.driver = {
		.name = "wasp_display",
		.owner = THIS_MODULE,
	},
	.id_table = wasp_display_ids,
	.probe = wasp_drm_probe,
	.remove = wasp_drm_remove,
};

static int wasp_display_init(void)
{
    return wasp_driver_register(&wasp_display_driver);
}

static void wasp_display_exit(void)
{
    wasp_driver_unregister(&wasp_display_driver);
}

device_initcall(wasp_display_init);
module_exit(wasp_display_exit);
