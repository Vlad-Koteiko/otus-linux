
#include "icm20608.h"

static int icm20608_read_regs(struct icm20608_dev *dev, u8 reg, void *buf,
                              int len) {

  int ret = -1;
  unsigned char txdata[1];
  unsigned char *rxdata;
  struct spi_message m;
  struct spi_transfer *t;
  struct spi_device *spi = (struct spi_device *)dev->spi;

  t = kzalloc(sizeof(struct spi_transfer), GFP_KERNEL);
  if (!t) {
    return -ENOMEM;
  }
  rxdata = kzalloc(sizeof(char) * len, GFP_KERNEL);
  if (!rxdata) {
    goto out1;
  }

  txdata[0] = reg | 0x80;
  t->tx_buf = txdata;
  t->rx_buf = rxdata;
  t->len = len + 1;
  spi_message_init(&m);
  spi_message_add_tail(t, &m);
  ret = spi_sync(spi, &m);

  if (ret) {
    goto out2;
  }

  memcpy(buf, rxdata + 1, len);

out2:
  kfree(rxdata);
out1:
  kfree(t);

  return ret;
}

static s32 icm20608_write_regs(struct icm20608_dev *dev, u8 reg, u8 *buf,
                               u8 len) {

  int ret = -1;
  unsigned char *txdata;
  struct spi_message m;
  struct spi_transfer *t;
  struct spi_device *spi = (struct spi_device *)dev->spi;

  t = kzalloc(sizeof(struct spi_transfer), GFP_KERNEL);
  if (!t) {
    return -ENOMEM;
  }

  txdata = kzalloc(sizeof(char) + len, GFP_KERNEL);
  if (!txdata) {
    goto out1;
  }

  *txdata = reg & ~0x80;
  memcpy(txdata + 1, buf, len);
  t->tx_buf = txdata;
  t->len = len + 1;
  spi_message_init(&m);
  spi_message_add_tail(t, &m);
  ret = spi_sync(spi, &m);

  if (ret) {
    goto out2;
  }

out2:
  kfree(txdata);
out1:
  kfree(t);
  return ret;
}

static unsigned char icm20608_read_onereg(struct icm20608_dev *dev, u8 reg) {
  u8 data = 0;
  icm20608_read_regs(dev, reg, &data, 1);
  return data;
}

static void icm20608_write_onereg(struct icm20608_dev *dev, u8 reg, u8 value) {
  u8 buf = value;
  icm20608_write_regs(dev, reg, &buf, 1);
}

void icm20608_readdata(struct icm20608_dev *dev) {
  unsigned char data[14];
  
  icm20608_read_regs(dev, ICM20_ACCEL_XOUT_H, data, 14);

  dev->accel_x_adc = (signed short)((data[0] << 8) | data[1]);
  dev->accel_y_adc = (signed short)((data[2] << 8) | data[3]);
  dev->accel_z_adc = (signed short)((data[4] << 8) | data[5]);
  dev->temp_adc = (signed short)((data[6] << 8) | data[7]);
  dev->gyro_x_adc = (signed short)((data[8] << 8) | data[9]);
  dev->gyro_y_adc = (signed short)((data[10] << 8) | data[11]);
  dev->gyro_z_adc = (signed short)((data[12] << 8) | data[13]);
}

void icm20608_reginit(struct icm20608_dev *dev) {
  u8 value = 0;

  icm20608_write_onereg(dev, ICM20_PWR_MGMT_1, 0x80);
  mdelay(50);
  icm20608_write_onereg(dev, ICM20_PWR_MGMT_1, 0x01);
  mdelay(50);

  value = icm20608_read_onereg(dev, ICM20_WHO_AM_I);

  icm20608_write_onereg(dev, ICM20_SMPLRT_DIV, 0x00);
  icm20608_write_onereg(dev, ICM20_GYRO_CONFIG, 0x18);
  icm20608_write_onereg(dev, ICM20_ACCEL_CONFIG, 0x18);
  icm20608_write_onereg(dev, ICM20_CONFIG, 0x04);
  icm20608_write_onereg(dev, ICM20_ACCEL_CONFIG2, 0x04);
  icm20608_write_onereg(dev, ICM20_PWR_MGMT_2, 0x00);
  icm20608_write_onereg(dev, ICM20_LP_MODE_CFG, 0x00);
  icm20608_write_onereg(dev, ICM20_FIFO_EN, 0x00);
}
