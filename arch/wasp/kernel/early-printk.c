#include <linux/console.h>

int wasp_console_out(const char *buf, size_t count, size_t *nwritten)
	__attribute__((import_module("console"), import_name("out")));

static void early_console_write(struct console *con, const char *s,
				unsigned int n)
{
	wasp_console_out(s, n, NULL);
}

static int early_console_exit(struct console *con)
{
	return 0;
}

static struct console early_console_dev = {
	.name = "earlycon",
	.write = early_console_write,
	.exit = early_console_exit,
	.flags = CON_BOOT,
	.index = -1,
};

int setup_early_printk(char *buf)
{
	early_console = &early_console_dev;
	register_console(&early_console_dev);
	return 0;
}
