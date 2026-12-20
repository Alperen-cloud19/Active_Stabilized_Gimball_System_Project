#include "I2C.h"

void I2C_Init(I2C_HandleTypeDef_t *I2C_Handle)
{
	I2C_Handle->Instance->CR1 |= I2C_CR1_SWRST;
	I2C_Handle->Instance->CR1 &= ~I2C_CR1_SWRST;

	uint32_t pclk1 = RCC_GetPClock1();
	uint32_t frq_mhz = pclk1 / 1000000U;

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
	while(I2Cx->SR2 & I2C_SR2_BUSY);

	I2Cx->CR1 |= (I2C_CR1_START);

	while(!(I2Cx->SR1 & I2C_SR1_SB));

	I2Cx->DR = (uint8_t)(devAddr << 1U);			//I2C device has 7 Bits address Bits

	while(!(I2Cx->SR1 & I2C_SR1_ADDR));
	uint32_t dummyRead = I2Cx->SR1;					//reading SR1 to clear ADDR register
	dummyRead = I2Cx->SR2;							//reading SR2 to clear ADDR register
	(void)dummyRead;

	while(!(I2Cx->SR1 & I2C_SR1_TxE));
	I2Cx->DR = memAddr;

	for(uint16_t i = 0; i < len; i++)
	{
		while(!(I2Cx->SR1 & I2C_SR1_TxE));
		I2Cx->DR = data[i];
	}

	while(!(I2Cx->SR1 & I2C_SR1_BTF));
	I2Cx->CR1 |= (I2C_CR1_STOP);
}

void I2C_MemRead(I2C_TypeDef_t *I2Cx, uint8_t devAddr, uint8_t memAddr, uint8_t *data, uint16_t len)
{
	while(I2Cx->SR2 & I2C_SR2_BUSY);

	I2Cx->CR1 |= (I2C_CR1_START);

	while(!(I2Cx->SR1 & I2C_SR1_SB));

	I2Cx->DR = (devAddr << 1U);

	while(!(I2Cx->SR1 & I2C_SR1_ADDR));

	uint32_t dummyRead = I2Cx->SR1;				//reading SR1 to clear ADDR register
	dummyRead = I2Cx->SR2;						//reading SR2 to clear ADDR register
	(void)dummyRead;

	while(!(I2Cx->SR1 & I2C_SR1_TxE));			//wait TxE Bit
	I2Cx->DR = memAddr;
	while(!(I2Cx->SR1 & I2C_SR1_BTF));			//wait BTF Bit

	I2Cx->CR1 |= (I2C_CR1_START);
	while(!(I2Cx->SR1 & I2C_SR1_SB));
	I2Cx->DR = ((devAddr << 1U) | 0x01U);
	while(!(I2Cx->SR1 & I2C_SR1_ADDR));

	//1 Byte Reading Rule
	if(len == 1)
	{
		I2Cx->CR1 &= ~(I2C_CR1_ACK);			//Clean ACK Bit

		dummyRead = I2Cx->SR1;					//Reading SR1 to clear ADDR register
		dummyRead = I2Cx->SR2;					//Reading SR2 to clear ADDR register
		(void)dummyRead;

		I2Cx->CR1 |= (I2C_CR1_STOP);			//CR1 Register STOP Bit is SET

		while(!(I2Cx->SR1 & I2C_SR1_RxNE));		//Wait RxNE Bit
		data[0] = (uint8_t)I2Cx->DR;
	}
	//More Byte Reading Rule	(len > 1)
	else
	{
		I2Cx->CR1 |= (I2C_CR1_ACK);				//CR1 Register ACK Bit is SET

		dummyRead = I2Cx->SR1;					//Reading SR1 to clear ADDR register
		dummyRead = I2Cx->SR2;					//Reading SR2 to clear ADDR register
		(void)dummyRead;

		for(uint16_t i = 0; i < len; i++)
		{
			if(i == (len-1))
			{
				I2Cx->CR1 &= ~(I2C_CR1_ACK);	//CR1 Register ACK Bit is CLEAR
				I2Cx->CR1 |= (I2C_CR1_STOP);	//CR1 Regsiter STOP Bit is SET
			}
			while(!(I2Cx->SR1 & I2C_SR1_RxNE));
			data[i] = (uint8_t)I2Cx->DR;
		}
	}

	//for Next Reading Proccess
	I2Cx->CR1 |= (I2C_CR1_ACK);					////CR1 Register ACK Bit is SET
}
