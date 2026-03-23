
#include "timer.h"

static struct timer_list my_timer;
static size_t max_time_ms = 0;
static size_t timeout_s = 30;

static void timer_callback(struct timer_list *time) {

  pr_info("ms = %lu Hello timer\n", msecs_to_jiffies(jiffies));
  if (time_before(jiffies, max_time_ms))
    mod_timer(time, jiffies + msecs_to_jiffies(1000 * timeout_s));
}

int start(void) {

  max_time_ms = jiffies + msecs_to_jiffies(1000 * 60 * 5);
  timer_setup(&my_timer, timer_callback, 0);

  if (mod_timer(&my_timer, jiffies + msecs_to_jiffies(1000 * timeout_s)))
    return -1;

  return 0;
}

void set_time_out(size_t time_out) { timeout_s = time_out; }

int stop(void) {
  if (del_timer_sync(&my_timer))
    return -1;

  return 0;
}
