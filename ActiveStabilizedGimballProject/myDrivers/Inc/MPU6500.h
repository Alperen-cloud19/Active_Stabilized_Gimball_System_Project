#ifndef INC_MPU6500_H_
#define INC_MPU6500_H_

#include "stm32f407xx.h"

#define MPU_ADDR								(0x68U)
#define MPU_WHO_AM_I_6500						(0x70U)

#define MPU_REG_SMPLRT_DIV						(0x19U)
#define MPU_REG_CONFIG							(0x1AU)
#define MPU_REG_GYRO_CONFIG						(0x1BU)
#define MPU_REG_ACCEL_CONFIG					(0x1CU)
#define MPU_REG_ACCEL_XOUT_H					(0x3BU)
#define MPU_REG_PWR_MGMT_1						(0x6BU)

#define MPU_WHO_AM_I							(0x75U)

typedef struct
{
	int16_t Accel_X_RAW, Accel_Y_RAW, Accel_Z_RAW, Gyro_X_RAW, Gyro_Y_RAW, Gyro_Z_RAW;
	float Ax, Ay, Az, Gx, Gy, Gz;
	float Gyro_Offset_X, Gyro_Offset_Y, Gyro_Offset_Z;
}MPU6500_Data_t;

uint8_t MPU6500_Init(I2C_TypeDef_t *I2Cx);
void MPU6500_ReadAll(I2C_TypeDef_t *I2Cx, MPU6500_Data_t *data);
void MPU6500_CalibrateGyro(I2C_TypeDef_t *I2Cx, MPU6500_Data_t *data, uint16_t samples);

#endif /* INC_MPU6500_H_ */
