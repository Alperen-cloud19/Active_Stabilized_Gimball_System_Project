#include "I2C.h"

void I2C_Init(I2C_HandleTypeDef_t *I2C_Handle)
{
	uint32_t pclk1 = RCC_GetPClock1();
	uint32_t frq_mhz = pclk1 / I2C_SPEED_SM;

	I2C_Handle->Instance->CR1 &= ~(I2C_CR1_PE);

	I2C_Handle->Instance->CR2 &= ~(I2C_CR2_FREQ);
	I2C_Handle->Instance->CR2 |= (frq_mhz & I2C_CR2_FREQ);

	uint32_t ccr_val = pclk1 / (2 * I2C_SPEED_SM);
	I2C_Handle->Instance->CCR &= ~(I2C_CCR_FS | I2C_CCR_CCR11);	//FS=0 --> SM Mode is active
	I2C_Handle->Instance->CCR |= (ccr_val & I2C_CCR_CCR11);

	I2C_Handle->Instance->TRISE &= ~(I2C_TRISE);
	I2C_Handle->Instance->TRISE |= (((I2C_Handle->Instance->CR2 & I2C_CR2_FREQ) + 1) & I2C_TRISE);

	I2C_Handle->Instance->CR1 |= (I2C_CR1_PE);
	I2C_Handle->Instance->CR1 |= (I2C_CR1_ACK);
}

void I2C_PeriphCmd(I2C_TypeDef_t *I2Cx, Functional_State_t state)
{
	if(state == ENABLE)
	{
		I2Cx->CR1 |= (I2C_CR1_PE);
	}
	else
	{
		I2Cx->CR1 &= ~(I2C_CR1_PE);
	}
}

void I2C_MemWrite(I2C_TypeDef_t *I2Cx, uint8_t devAddr, uint8_t memAddr, uint8_t *data, uint16_t len)
{

}
