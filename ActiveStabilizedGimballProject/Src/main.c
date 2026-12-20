#include "stm32f407xx.h"
#include <stdint.h>

//FPU ACTIVATING
#define CPACR_ADDR	(*(__IO uint32_t *)0xE000ED88UL)

__IO uint8_t whoAmI = 0;
static void GPIOB_Config();
static void I2C1_Config();
I2C_HandleTypeDef_t I2C1_Handle = { 0 };

int main(void)
{
	//FPU activate
	CPACR_ADDR |= (0xFU << 20U);	//FPU'da tam erisim bitlerini acma --> CP10-CP11 set etme 1111 --> 0xFU
	__asm volatile ("dsb");
	__asm volatile ("isb");

	RCC_I2C_CLOCK_ENABLE();
	RCC_GPIOB_CLOCK_ENABLE();
	GPIOB_Config();
	I2C1_Config();

	I2C_MemRead(I2C1, 0x68, 0x75, &whoAmI, 1);

	while(1)
	{

	}
}

static void GPIOB_Config()
{
	GPIO_InitTypeDef_t GPIOB_InitStruct = { 0 };

	GPIOB_InitStruct.pinNumber = (GPIO_PIN_6 | GPIO_PIN_7);		//PB6 : I2C1_SCL, PB7 : I2C1_SDA  --> AF4
	GPIOB_InitStruct.Mode = GPIO_AF_MODE;
	GPIOB_InitStruct.OType = GPIO_OTYPE_OD;
	GPIOB_InitStruct.PuPd = GPIO_PUPDR_PULLUP;
	GPIOB_InitStruct.Speed = GPIO_OSPEED_HIGH;
	GPIOB_InitStruct.Alternate = GPIO_AF4;

	GPIO_Init(GPIOB, &GPIOB_InitStruct);
}

static void I2C1_Config()
{
	I2C1_Handle.Instance = I2C1;
	I2C1_Handle.Init.ClockSpeed = I2C_SPEED_SM;
	I2C1_Handle.Init.ACK_State = I2C_ACK_ENABLE;

	I2C_Init(&I2C1_Handle);
}
