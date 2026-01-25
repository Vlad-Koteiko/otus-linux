#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "params.h"

//------------------------------enqueue--------------------------------

static int param_set_enqueue(const char *buf, const struct kernel_param *kp) {
  int value;

  if (kstrtoint(buf, 10, &value) != 0)
    return -EINVAL;

  pr_info("enqueue set value %d\n", value);

  return fifo_enqueue(value);
}

static const struct kernel_param_ops param_ops_enqueue = {
    .set = param_set_enqueue,
    .get = NULL,
};

module_param_cb(enqueue, &param_ops_enqueue, NULL, S_IWUSR);

//------------------------------dequeue----------------------------------

static int param_get_dequeue(char *buf, const struct kernel_param *kp) {

  int value = fifo_dequeue();

  if (value < 0)
    return snprintf(buf, PAGE_SIZE, "error: %d\n", value);

  pr_info("dequeue get value %d\n", value);

  return snprintf(buf, PAGE_SIZE, "%d\n", value);
}

static const struct kernel_param_ops param_ops_dequeue = {
    .set = NULL,
    .get = param_get_dequeue,
};

module_param_cb(dequeue, &param_ops_dequeue, NULL, S_IRUSR);

//------------------------------peek----------------------------------

static int param_get_peek(char *buf, const struct kernel_param *kp) {

  int value = fifo_peek();

  pr_info("peek get value %d\n", value);

  if (value < 0)
    return snprintf(buf, PAGE_SIZE, "error: %d\n", value);

  return snprintf(buf, PAGE_SIZE, "%d\n", value);
}

static const struct kernel_param_ops param_ops_peek = {
    .set = NULL,
    .get = param_get_peek,
};

module_param_cb(peek, &param_ops_peek, NULL, S_IRUSR);

//------------------------------size----------------------------------

static int param_get_size(char *buf, const struct kernel_param *kp) {

  unsigned int value = fifo_size();

  pr_info("size get %d\n", value);

  if (value < 0)
    return snprintf(buf, PAGE_SIZE, "error: %d\n", value);

  return snprintf(buf, PAGE_SIZE, "%d\n", value);
}

static const struct kernel_param_ops param_ops_size = {
    .set = NULL,
    .get = param_get_size,
};

module_param_cb(size, &param_ops_size, NULL, S_IRUSR);

//------------------------------available----------------------------------

static int param_get_available(char *buf, const struct kernel_param *kp) {

  int value = fifo_available();

  pr_info("available get %d\n", value);

  if (value < 0)
    return snprintf(buf, PAGE_SIZE, "error: %d\n", value);

  return snprintf(buf, PAGE_SIZE, "%d\n", value);
}

static const struct kernel_param_ops param_ops_available = {
    .set = NULL,
    .get = param_get_available,
};

module_param_cb(available, &param_ops_available, NULL, S_IRUSR);

//------------------------------is empty----------------------------------

static int param_get_is_empty(char *buf, const struct kernel_param *kp) {

  int value = fifo_is_empty();

  pr_info("is empty %d\n", value);

  if (value < 0)
    return snprintf(buf, PAGE_SIZE, "error: %d\n", value);

  return snprintf(buf, PAGE_SIZE, "%d\n", value);
}

static const struct kernel_param_ops param_ops_is_empty = {
    .set = NULL,
    .get = param_get_is_empty,
};

module_param_cb(is_empty, &param_ops_is_empty, NULL, S_IRUSR);

//------------------------------is full----------------------------------

static int param_get_is_full(char *buf, const struct kernel_param *kp) {

  int value = fifo_is_full();

  pr_info("is full %d\n", value);

  if (value < 0)
    return snprintf(buf, PAGE_SIZE, "error: %d\n", value);

  return snprintf(buf, PAGE_SIZE, "%d\n", value);
}

static const struct kernel_param_ops param_ops_is_full = {
    .set = NULL,
    .get = param_get_is_full,
};

module_param_cb(is_full, &param_ops_is_full, NULL, S_IRUSR);

//------------------------------clear--------------------------------

static int param_set_clear(const char *buf, const struct kernel_param *kp) {
  int value;

  if (kstrtoint(buf, 10, &value) != 0)
    return -EINVAL;

  pr_info("clear\n");

  fifo_clear();

  return 0;
}

static const struct kernel_param_ops param_ops_clear = {
    .set = param_set_clear,
    .get = NULL,
};

module_param_cb(clear, &param_ops_clear, NULL, S_IWUSR);
