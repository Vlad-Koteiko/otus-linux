#ifndef COMMON_H
#define COMMON_H

#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/uaccess.h>

struct icm20608_dev {
  struct spi_device *spi;
  dev_t devid;
  struct cdev cdev;
  struct class *class;
  struct device *device;
  struct device_node *nd;
  signed int gyro_x_adc;
  signed int gyro_y_adc;
  signed int gyro_z_adc;
  signed int accel_x_adc;
  signed int accel_y_adc;
  signed int accel_z_adc;
  signed int temp_adc;
};

#endif
