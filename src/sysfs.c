
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "../inc/kernel_stack.h"
#include "../lib/inc/stack_ops.h"

static struct kobject *kernel_stack_kobj;

//-----------------------------------PUSH----------------------------------------

static ssize_t push_store(struct kobject *kobj, struct kobj_attribute *attr,
                          const char *buf, size_t count) {
  int ret;
  int val;
  ret = kstrtoint(buf, 0, &val);

  if (ret)
    return ret;

  stack_push(val);

  pr_info("push: %d\n", val);
  return count;
}

static struct kobj_attribute push_attr = __ATTR(push, 0200, NULL, push_store);

//-----------------------------------POP----------------------------------------

static ssize_t pop_show(struct kobject *kobj, struct kobj_attribute *attr,
                        char *buf) {

  int value = stack_pop();
  pr_info("pop: %d\n", value);

  return scnprintf(buf, PAGE_SIZE, "%d\n", value);
}

static struct kobj_attribute pop_attr = __ATTR(pop, 0444, pop_show, NULL);

//-----------------------------------PEEK---------------------------------------

static ssize_t peek_show(struct kobject *kobj, struct kobj_attribute *attr,
                         char *buf) {

  int value = stack_peek();
  pr_info("peek: %d\n", value);

  return scnprintf(buf, PAGE_SIZE, "%d\n", value);
}

static struct kobj_attribute peek_attr = __ATTR(peek, 0444, peek_show, NULL);

//-----------------------------------SIZE---------------------------------------

static ssize_t size_show(struct kobject *kobj, struct kobj_attribute *attr,
                         char *buf) {

  int value = stack_size();
  pr_info("size: %d\n", value);

  return scnprintf(buf, PAGE_SIZE, "%d\n", value);
}

static struct kobj_attribute size_attr = __ATTR(size, 0444, size_show, NULL);

//-----------------------------------IS_EMPTY-----------------------------------

static ssize_t empty_show(struct kobject *kobj, struct kobj_attribute *attr,
                          char *buf) {

  int value = stack_is_empty();
  pr_info("is_empty: %d\n", value);

  return scnprintf(buf, PAGE_SIZE, "%d\n", value);
}

static struct kobj_attribute empty_attr =
    __ATTR(is_empty, 0444, empty_show, NULL);

//-----------------------------------CLEAR----------------------------------------

static ssize_t clear_store(struct kobject *kobj, struct kobj_attribute *attr,
                           const char *buf, size_t count) {
  int ret;
  int val;
  ret = kstrtoint(buf, 0, &val);

  if (ret)
    return ret;

  stack_clear();

  pr_info("clear: %d\n", val);
  return count;
}

static struct kobj_attribute clear_attr =
    __ATTR(clear, 0200, NULL, clear_store);

//------------------------------------------------------------------------------

int stack_sysfs_init(void) {
  int ret;

  stack_init();

  kernel_stack_kobj = kobject_create_and_add("kernel_stack", kernel_kobj);
  if (!kernel_stack_kobj)
    return -ENOMEM;

  ret = sysfs_create_file(kernel_stack_kobj, &pop_attr.attr);
  if (ret) {
    sysfs_remove_file(kernel_stack_kobj, &pop_attr.attr);
    goto err;
  }

  ret = sysfs_create_file(kernel_stack_kobj, &push_attr.attr);
  if (ret) {
    sysfs_remove_file(kernel_stack_kobj, &push_attr.attr);
    goto err;
  }

  ret = sysfs_create_file(kernel_stack_kobj, &peek_attr.attr);
  if (ret) {
    sysfs_remove_file(kernel_stack_kobj, &peek_attr.attr);
    goto err;
  }

  ret = sysfs_create_file(kernel_stack_kobj, &size_attr.attr);
  if (ret) {
    sysfs_remove_file(kernel_stack_kobj, &size_attr.attr);
    goto err;
  }

  ret = sysfs_create_file(kernel_stack_kobj, &empty_attr.attr);
  if (ret) {
    sysfs_remove_file(kernel_stack_kobj, &empty_attr.attr);
    goto err;
  }

  ret = sysfs_create_file(kernel_stack_kobj, &clear_attr.attr);
  if (ret) {
    sysfs_remove_file(kernel_stack_kobj, &clear_attr.attr);
    goto err;
  }

  return 0;

err:
  kobject_put(kernel_stack_kobj);
  return ret;
}

void stack_sysfs_exit(void) {
  freeHead();
  sysfs_remove_file(kernel_stack_kobj, &pop_attr.attr);
  sysfs_remove_file(kernel_stack_kobj, &push_attr.attr);
  sysfs_remove_file(kernel_stack_kobj, &peek_attr.attr);
  sysfs_remove_file(kernel_stack_kobj, &size_attr.attr);
  sysfs_remove_file(kernel_stack_kobj, &empty_attr.attr);
  sysfs_remove_file(kernel_stack_kobj, &clear_attr.attr);
  kobject_put(kernel_stack_kobj);
}
