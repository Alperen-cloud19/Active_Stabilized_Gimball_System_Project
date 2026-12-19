#ifndef INC_I2C_H_
#define INC_I2C_H_

#include "stm32f407xx.h"
#define I2C_SPEED_SM				(1000000U)

#define I2C_ACK_ENABLE				(1U)
#define I2C_ACK_DISABLE				(0U)

typedef struct
{
	uint32_t ClockSpeed;
	uint8_t ACK_State;
}I2C_InitTypeDef_t;

typedef struct
{
	I2C_TypeDef_t *Instance;
	I2C_InitTypeDef_t Init;
}I2C_HandleTypeDef_t;

void I2C_Init(I2C_HandleTypeDef_t *I2C_Handle);
void I2C_PeriphCmd(I2C_TypeDef_t *I2Cx, Functional_State_t state);
void I2C_MemWrite(I2C_TypeDef_t *I2Cx, uint8_t devAddr, uint8_t memAddr, uint8_t *data, uint16_t len);
void I2C_MemRead(I2C_TypeDef_t *I2Cx, uint8_t devAddr, uint8_t memAddr, uint8_t *data, uint16_t len);

#endif /* INC_I2C_H_ */
