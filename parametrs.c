#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/string.h>

#define MAX_SIZE_BUFER 64

static char strint_val[MAX_SIZE_BUFER] = "Defold ";

//-----------------------------idx_val------------------------------------------
static int idx_val = 0;

static int idx_val_set(const char *buf, const struct kernel_param *kp) {
  int ret;
  ret = kstrtoint(buf, 10, &idx_val);
  if (ret)
    return ret;

  pr_info("idx_val value %d\n", idx_val);
  return 0;
}

static int idx_val_get(char *buf, const struct kernel_param *kp) {
  return sprintf(buf, "%d", idx_val);
}

static const struct kernel_param_ops idx_val_params = {
    .set = idx_val_set,
    .get = idx_val_get,
};

module_param_cb(idx, &idx_val_params, &idx_val, 0664);
MODULE_PARM_DESC(idx_val, "Index arrya");

//----------------------------ch_val-------------------------------------------

static int ch_val = 0;

static int ch_val_set(const char *buf, const struct kernel_param *kp) {
  int ret;
  ret = kstrtoint(buf, 10, &ch_val);
  if (ret)
    return ret;

  strint_val[idx_val] = (char)ch_val;

  pr_info("ch_val value %c\n", ch_val);
  return 0;
}

static int ch_val_get(char *buf, const struct kernel_param *kp) {
  return sprintf(buf, "%c", ch_val);
}

static const struct kernel_param_ops ch_val_params = {
    .set = ch_val_set,
    .get = ch_val_get,
};

module_param_cb(ch_val, &ch_val_params, &ch_val, 0664);
MODULE_PARM_DESC(ch_val, "symbol");

//------------------------------my_str-----------------------------------------

static int string_val_set(const char *buf, const struct kernel_param *kp) {
  /* size_t len = strlen(buf); */
  /**/
  /* if(len >= MAX_SIZE_BUFER){ */
  /*   pr_err("string input too long\n"); */
  return -EINVAL;
  /* } */

  /* strncpy(strint_val,buf,len + 1); */
  /* strint_val[len + 1] = '\0'; */

  /* pr_info("string value %s\n", strint_val); */
  /* return 0; */
}

static int string_val_get(char *buf, const struct kernel_param *kp) {
  return sprintf(buf, "%s", strint_val);
}

static const struct kernel_param_ops string_val_params = {
    .set = string_val_set,
    .get = string_val_get,
};

module_param_cb(my_str, &string_val_params, &strint_val, 0664);
MODULE_PARM_DESC(my_str, "String to value");

//-----------------------------------------------------------------------

static int __init m_init(void) {
  pr_info("Hello world from the kernel\n");
  return 0;
}

static void __exit m_exit(void) { pr_info("Goodbye from the kernel\n"); }

module_init(m_init);
module_exit(m_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A simple modules");
