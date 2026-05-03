#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include "spi_icm20608.h"

static int __init kernel_icm20608_init(void) {

  pr_info("init\n");
	return spi_register_driver(&icm20608_driver);
}

static void __exit kernel_icm20608_exit(void) {

  pr_info("exit\n");
	spi_unregister_driver(&icm20608_driver);
}

module_init(kernel_icm20608_init);
module_exit(kernel_icm20608_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vlad Koteiko");
MODULE_DESCRIPTION("A modules struck icm20608_driver");
