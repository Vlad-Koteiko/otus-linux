#ifndef REG_MAP_H
#define REG_MAP_H

#define ICM20608_CNT	1
#define ICM20608_NAME	"icm20608"


/* Device ID values for different ICM20608 variants */
#define ICM20608G_ID			0XAF	/* ICM20608G device ID value */
#define ICM20608D_ID			0XAE	/* ICM20608D device ID value */

/* ICM20608 Register Map
 * All registers reset to 0 except:
 * Register 107 (0X6B) Power Management 1 	= 0x40
 * Register 117 (0X75) WHO_AM_I 			= 0xAF or 0xAE
 */

/* ============================================================
 * SELF-TEST REGISTERS
 * Factory set values used for comparing with user self-test output
 * ============================================================ */
#define	ICM20_SELF_TEST_X_GYRO		0x00	/* X-axis gyroscope self-test register */
#define	ICM20_SELF_TEST_Y_GYRO		0x01	/* Y-axis gyroscope self-test register */
#define	ICM20_SELF_TEST_Z_GYRO		0x02	/* Z-axis gyroscope self-test register */
#define	ICM20_SELF_TEST_X_ACCEL		0x0D	/* X-axis accelerometer self-test register */
#define	ICM20_SELF_TEST_Y_ACCEL		0x0E	/* Y-axis accelerometer self-test register */
#define	ICM20_SELF_TEST_Z_ACCEL		0x0F	/* Z-axis accelerometer self-test register */

/* ============================================================
 * GYROSCOPE OFFSET REGISTERS
 * User-programmable offset calibration for gyroscope
 * ============================================================ */
#define	ICM20_XG_OFFS_USRH			0x13	/* X-axis gyro offset - high byte */
#define	ICM20_XG_OFFS_USRL			0x14	/* X-axis gyro offset - low byte */
#define	ICM20_YG_OFFS_USRH			0x15	/* Y-axis gyro offset - high byte */
#define	ICM20_YG_OFFS_USRL			0x16	/* Y-axis gyro offset - low byte */
#define	ICM20_ZG_OFFS_USRH			0x17	/* Z-axis gyro offset - high byte */
#define	ICM20_ZG_OFFS_USRL			0x18	/* Z-axis gyro offset - low byte */

/* ============================================================
 * CONFIGURATION REGISTERS
 * Sampling rate, filters, and operating modes
 * ============================================================ */
#define	ICM20_SMPLRT_DIV			0x19	/* Sample rate divider (F_s = internal_clk / (1 + divisor)) */
#define	ICM20_CONFIG				0x1A	/* Configuration - DLPF filter settings for gyro */
#define	ICM20_GYRO_CONFIG			0x1B	/* Gyroscope configuration - range (±250/±500/±1000/±2000 °/s) and self-test */
#define	ICM20_ACCEL_CONFIG			0x1C	/* Accelerometer configuration - range (±2/±4/±8/±16 g) and self-test */
#define	ICM20_ACCEL_CONFIG2			0x1D	/* Accelerometer configuration 2 - DLPF filter settings for accel */
#define	ICM20_LP_MODE_CFG			0x1E	/* Low power mode configuration - wake-up frequency */
#define	ICM20_ACCEL_WOM_THR			0x1F	/* Accelerometer wake-on-motion threshold */

/* ============================================================
 * FIFO AND INTERRUPT REGISTERS
 * ============================================================ */
#define	ICM20_FIFO_EN				0x23	/* FIFO enable register - select which data goes to FIFO */
#define	ICM20_FSYNC_INT				0x36	/* Frame sync interrupt configuration */
#define	ICM20_INT_PIN_CFG			0x37	/* Interrupt pin configuration (active level, drive type) */
#define	ICM20_INT_ENABLE			0x38	/* Interrupt enable register - enable DATA_RDY, FIFO_OFLOW, WOM */
#define	ICM20_INT_STATUS			0x3A	/* Interrupt status register - read to identify interrupt source */

/* ============================================================
 * ACCELEROMETER DATA OUTPUT REGISTERS
 * 16-bit signed values (two's complement)
 * ============================================================ */
#define	ICM20_ACCEL_XOUT_H			0x3B	/* Accelerometer X-axis data - high byte */
#define	ICM20_ACCEL_XOUT_L			0x3C	/* Accelerometer X-axis data - low byte */
#define	ICM20_ACCEL_YOUT_H			0x3D	/* Accelerometer Y-axis data - high byte */
#define	ICM20_ACCEL_YOUT_L			0x3E	/* Accelerometer Y-axis data - low byte */
#define	ICM20_ACCEL_ZOUT_H			0x3F	/* Accelerometer Z-axis data - high byte */
#define	ICM20_ACCEL_ZOUT_L			0x40	/* Accelerometer Z-axis data - low byte */

/* ============================================================
 * TEMPERATURE SENSOR DATA OUTPUT REGISTERS
 * 16-bit signed value, convert to Celsius using formula from datasheet
 * ============================================================ */
#define	ICM20_TEMP_OUT_H			0x41	/* Temperature data - high byte */
#define	ICM20_TEMP_OUT_L			0x42	/* Temperature data - low byte */

/* ============================================================
 * GYROSCOPE DATA OUTPUT REGISTERS
 * 16-bit signed values (two's complement)
 * ============================================================ */
#define	ICM20_GYRO_XOUT_H			0x43	/* Gyroscope X-axis data - high byte */
#define	ICM20_GYRO_XOUT_L			0x44	/* Gyroscope X-axis data - low byte */
#define	ICM20_GYRO_YOUT_H			0x45	/* Gyroscope Y-axis data - high byte */
#define	ICM20_GYRO_YOUT_L			0x46	/* Gyroscope Y-axis data - low byte */
#define	ICM20_GYRO_ZOUT_H			0x47	/* Gyroscope Z-axis data - high byte */
#define	ICM20_GYRO_ZOUT_L			0x48	/* Gyroscope Z-axis data - low byte */

/* ============================================================
 * POWER MANAGEMENT AND CONTROL REGISTERS
 * ============================================================ */
#define	ICM20_SIGNAL_PATH_RESET		0x68	/* Signal path reset - resets digital filters and FIFO */
#define	ICM20_ACCEL_INTEL_CTRL 		0x69	/* Accelerometer intelligent interrupt control - motion detection logic */
#define	ICM20_USER_CTRL				0x6A	/* User control - FIFO enable/disable, I2C disable, FIFO reset */
#define	ICM20_PWR_MGMT_1			0x6B	/* Power management 1 - SLEEP mode, clock source, CYCLE mode */
#define	ICM20_PWR_MGMT_2			0x6C	/* Power management 2 - individual axis power down for gyro/accel */

/* ============================================================
 * FIFO STATUS AND DATA REGISTERS
 * ============================================================ */
#define	ICM20_FIFO_COUNTH			0x72	/* FIFO byte count - high byte (0-1024 bytes total) */
#define	ICM20_FIFO_COUNTL			0x73	/* FIFO byte count - low byte */
#define	ICM20_FIFO_R_W				0x74	/* FIFO read/write register - access FIFO buffer data */

/* ============================================================
 * DEVICE ID REGISTER
 * ============================================================ */
#define	ICM20_WHO_AM_I 				0x75	/* WHO_AM_I device ID register - returns 0xAF or 0xAE */

/* ============================================================
 * ACCELEROMETER OFFSET REGISTERS
 * User-programmable offset calibration for accelerometer
 * ============================================================ */
#define	ICM20_XA_OFFSET_H			0x77	/* X-axis accelerometer offset - high byte */
#define	ICM20_XA_OFFSET_L			0x78	/* X-axis accelerometer offset - low byte */
#define	ICM20_YA_OFFSET_H			0x7A	/* Y-axis accelerometer offset - high byte */
#define	ICM20_YA_OFFSET_L			0x7B	/* Y-axis accelerometer offset - low byte */
#define	ICM20_ZA_OFFSET_H			0x7D	/* Z-axis accelerometer offset - high byte */
#define	ICM20_ZA_OFFSET_L 		0x7E	/* Z-axis accelerometer offset - low byte */

#endif
