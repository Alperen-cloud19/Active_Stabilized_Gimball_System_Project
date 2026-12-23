#include "MPU6500.h"

uint8_t MPU6500_Init(I2C_TypeDef_t *I2Cx)
{
	uint8_t whoAmI = 0;
	uint8_t xGyroPll = 0x01;
	uint8_t configVal = 0x03;							//for nearly 42-44 Hz freauency bandwidth
														//It hardware-filters out high-frequency noise originating from servo vibrations and
														//sets the internal sampling rate to 1 kHz.
	uint8_t smplRateVal = 0x04;
	uint8_t gyroConfigVal = 0x08;
	uint8_t accelConfigVal = 0x00;

	//ID Control
	I2C_MemRead(I2Cx, MPU_ADDR, MPU_WHO_AM_I, &whoAmI, 1);
	if(whoAmI != 0x70 && whoAmI != 0x68)
	{
		return 0;
	}

	//MPU waking up Setting
	I2C_MemWrite(I2Cx, MPU_ADDR, MPU_REG_PWR_MGMT_1, &xGyroPll, 1);
	//MPU DLPF Setting
	I2C_MemWrite(I2Cx, MPU_ADDR, MPU_REG_CONFIG, &configVal, 1);
	//MPU Sampling Rate Divide Setting
	I2C_MemWrite(I2Cx, MPU_ADDR, MPU_REG_SMPLRT_DIV, &smplRateVal, 1);	//sample rate = (1kHz / (1 + 4)) = 200 Hz
	//GYRO Config(0x1B) and ACCEL Config(0x1C)
	I2C_MemWrite(I2Cx, MPU_ADDR, MPU_REG_GYRO_CONFIG, &gyroConfigVal, 1);	//(±500 °/s, scale factor: 65.5 LSB/(°/s))
	I2C_MemWrite(I2Cx, MPU_ADDR, MPU_REG_ACCEL_CONFIG, &accelConfigVal, 1);	//(±2g, scale factor: 16384.0f LSB/g)

	return 1;
}

void MPU6500_ReadAll(I2C_TypeDef_t *I2Cx, MPU6500_Data_t *data)
{
	uint8_t buf[14];
	//Sensor values Big-Endian Structure when come package
	I2C_MemRead(I2Cx, MPU_ADDR, MPU_REG_ACCEL_XOUT_H, buf, 14);

	data->Accel_X_RAW = (int16_t)((buf[0] << 8) | buf[1]);
	data->Accel_Y_RAW = (int16_t)((buf[2] << 8) | buf[3]);
	data->Accel_Z_RAW = (int16_t)((buf[4] << 8) | buf[5]);

	data->Gyro_X_RAW = (int16_t)((buf[8] << 8) | buf[9]);
	data->Gyro_Y_RAW = (int16_t)((buf[10] << 8) | buf[11]);
	data->Gyro_Z_RAW = (int16_t)((buf[12] << 8) | buf[13]);

	data->Ax = (float)(data->Accel_X_RAW) / 16384.0f;
	data->Ay = (float)(data->Accel_Y_RAW) / 16384.0f;
	data->Az = (float)(data->Accel_Z_RAW) / 16384.0f;

	data->Gx = ((float)(data->Gyro_X_RAW) / 65.5f) - data->Gyro_Offset_X;
	data->Gy = ((float)(data->Gyro_Y_RAW) / 65.5f) - data->Gyro_Offset_Y;
	data->Gz = ((float)(data->Gyro_Z_RAW) / 65.5f) - data->Gyro_Offset_Z;
}

void MPU6500_CalibrateGyro(I2C_TypeDef_t *I2Cx, MPU6500_Data_t *data, uint16_t samples)
{
	data->Gyro_Offset_X = 0;
	data->Gyro_Offset_Y = 0;
	data->Gyro_Offset_Z = 0;

	float sumX = 0;
	float sumY = 0;
	float sumZ = 0;

	if(samples == 0) return;

	for(uint16_t i = 0; i < samples; i++)
	{
		MPU6500_ReadAll(I2Cx, data);

		sumX += data->Gx;
		sumY += data->Gy;
		sumZ += data->Gz;

	}
	//Gyro_Offset_X/Y/Z average values
	data->Gyro_Offset_X = (sumX / (float)samples);
	data->Gyro_Offset_Y = (sumY / (float)samples);
	data->Gyro_Offset_Z = (sumZ / (float)samples);
}
