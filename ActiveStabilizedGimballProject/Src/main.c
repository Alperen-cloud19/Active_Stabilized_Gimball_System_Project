#include "stm32f407xx.h"
#include <stdint.h>

//FPU ACTIVATING
#define CPACR_ADDR	(*(__IO uint32_t *)0xE000ED88UL)

static void GPIOB_Config();

int main(void)
{
	//FPU activate
	CPACR_ADDR |= (0xFU << 20U);	//FPU'da tam erisim bitlerini acma --> CP10-CP11 set etme 1111 --> 0xFU

	RCC_I2C_CLOCK_ENABLE();
	RCC_GPIOB_CLOCK_ENABLE();

	__asm volatile ("dsb");
	__asm volatile ("isb");
	while(1)
	{

	}
}

static void GPIOB_Config()
{
	GPIO_InitTypeDef_t GPIOB_InitStruct = { 0 };

	GPIOB_InitStruct.pinNumber = (GPIO_PIN_6 | GPIO_PIN_7);		//PB6 : I2C1_SCL, PB7 : I2C1_SDA  --> AF4
	GPIOB_InitStruct.Mode = GPIO_AF_MODE;
	GPIOB_InitStruct.Alternate = GPIO_OTYPE_OD;
	GPIOB_InitStruct.PuPd = GPIO_PUPDR_PULLUP;
	GPIOB_InitStruct.Speed = GPIO_OSPEED_HIGH;
	GPIOB_InitStruct.Alternate = GPIO_AF4;

	GPIO_Init(GPIOB, &GPIOB_InitStruct);
}
