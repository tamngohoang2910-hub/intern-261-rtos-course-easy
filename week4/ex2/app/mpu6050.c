/* Week 4 / Ex2 -- MPU6050 over I2C1.
 * Native FreeRTOS API only.
 */
#include "main.h"
#include "mpu6050.h"

#define MPU6050_ADDR        (0x68 << 1)
#define REG_PWR_MGMT_1       0x6B
#define REG_ACCEL_XOUT_H     0x3B
extern I2C_HandleTypeDef hi2c1;
volatile uint32_t i2c_err;
volatile uint8_t  mpu_who;      /* kỳ vọng 0x68 (module nhái có thể trả 0x70 hoặc 0x72) */
volatile uint32_t mpu_status;
void mpu6050_init(void)
{
    uint8_t v;

    HAL_Delay(100);                              /* thời gian khởi động của MPU6050 */

    v = 0x80;                                    /* DEVICE_RESET */
    if (HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, REG_PWR_MGMT_1,
                          I2C_MEMADD_SIZE_8BIT, &v, 1, 100) != HAL_OK) {
        i2c_err++;
    }
    HAL_Delay(100);

    v = 0x01;                                    /* thoát sleep, clock = PLL gyro X */
    if (HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, REG_PWR_MGMT_1,
                          I2C_MEMADD_SIZE_8BIT, &v, 1, 100) != HAL_OK) {
        i2c_err++;
    }
    HAL_Delay(50);

    uint8_t who = 0;
    mpu_status = HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, 0x75,   /* WHO_AM_I */
                                  I2C_MEMADD_SIZE_8BIT, &who, 1, 100);
    mpu_who = who;
}

void mpu6050_read_sample(sensor_sample_t *out)
{
    /* TODO 2: HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, REG_ACCEL_XOUT_H, 1,
     *         buf, 14, 100) -- 14 bytes: accel x/y/z, temp, gyro x/y/z,
     *         big-endian. Fill out->timestamp with the DWT cycle counter
     *         (reuse runtime_stats_timer_value() style from week3/ex4) and
     *         the fields you added to sensor_sample_t in week4/ex1. */
    uint8_t buf[14];
    if (HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, REG_ACCEL_XOUT_H,
                         I2C_MEMADD_SIZE_8BIT, buf, 14,
                         100) != HAL_OK) {
        i2c_err++;
        out->accel_x = out->accel_y = out->accel_z = 0;
        out->gyro_x  = out->gyro_y  = out->gyro_z  = 0;
        out->timestamp = DWT->CYCCNT;
        return;
    }
    out->accel_x = (int16_t)((buf[0]  << 8) | buf[1]);
    out->accel_y = (int16_t)((buf[2]  << 8) | buf[3]);
    out->accel_z = (int16_t)((buf[4]  << 8) | buf[5]);

    out->gyro_x  = (int16_t)((buf[8]  << 8) | buf[9]);
    out->gyro_y  = (int16_t)((buf[10] << 8) | buf[11]);
    out->gyro_z  = (int16_t)((buf[12] << 8) | buf[13]);

    out->timestamp = DWT->CYCCNT; 
    (void)out;
}
