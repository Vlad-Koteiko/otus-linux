
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/param.h>
#include <linux/timer.h>

int start(void);
void set_time_out(size_t time_out);
int stop(void);

