
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include "common.h"
#include "reg_map.h"
#include <linux/spi/spi.h>

void icm20608_readdata(struct icm20608_dev *dev);
void icm20608_reginit(struct icm20608_dev *dev);
