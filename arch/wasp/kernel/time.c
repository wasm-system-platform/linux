#include <linux/init.h>
#include <linux/delay.h>

void time_init(void)
{
}

void calibrate_delay(void)
{
	loops_per_jiffy = 1000000000 / HZ;
}
