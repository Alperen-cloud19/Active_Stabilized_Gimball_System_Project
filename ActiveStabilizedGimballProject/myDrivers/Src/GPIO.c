#include "GPIO.h"

void GPIO_Init(GPIO_TypeDef_t *GPIOx, GPIO_InitTypeDef_t *GPIO_ConfigStruct)
{
	uint32_t position;
	uint32_t fakeValue = 0;
	uint32_t lastValue = 0;
	for(position = 0; position < GPIO_PIN_ALL; position++)
	{
		fakeValue = (0x1 << position);
		lastValue = (uint32_t)(GPIO_ConfigStruct->pinNumber)&fakeValue;

		if(fakeValue == lastValue)
		{
			//MODER Configuration
			uint32_t tempValue = GPIOx->MODER;
			tempValue &= ~(0x3U << (position*2));
			tempValue |= (GPIO_ConfigStruct->Mode << (position*2));
			GPIOx->MODER = tempValue;

			//OTYPRER - OSPEEDR Configuration
			if(GPIO_ConfigStruct->Mode == GPIO_OUTPUT_MODE || GPIO_ConfigStruct->Mode == GPIO_AF_MODE)
			{
				//OTYPER Configuration
				tempValue = GPIOx->OTYPER;
				tempValue &= ~(0x1U << position);
				tempValue |= (GPIO_ConfigStruct->OType << position);
				GPIOx->OTYPER = tempValue;

				//OSPEEDR Configuration
				tempValue = GPIOx->OSPEEDR;
				tempValue &= ~(0x3U << (position*2));
				tempValue |= (GPIO_ConfigStruct->Speed << (position*2));
				GPIOx->OSPEEDR = tempValue;
			}

			//PUPDR Configuration
			tempValue = GPIOx->PUPDR;
			tempValue &= ~(0x3U << (position*2));
			tempValue |= (GPIO_ConfigStruct->PuPd << (position*2));
			GPIOx->PUPDR = tempValue;

			//AF Configuration
			if(GPIO_ConfigStruct->Mode == GPIO_AF_MODE)
			{
				tempValue = GPIOx->AFR[position >> 3U];	//position >> 3U = position / 8
				tempValue &= ~(0xFU << ((position&0x7U)*4U)); //position % 8 --> position&0x7U 0x7U--> 0X111=2^3
				tempValue |= (GPIO_ConfigStruct->Alternate << ((position&0x7U)*4U));
				GPIOx->AFR[position >> 3U] = tempValue;
			}
		}
	}
}

void GPIO_WritePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber, GPIO_Pin_State_t pinState)
{
	if (pinState == GPIO_Pin_Set)
	{
		GPIOx->BSRR = pinNumber;
	}
	else
	{
		GPIOx->BSRR = ((uint32_t)pinNumber << 16U);
	}
}

GPIO_Pin_State_t GPIO_ReadPin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
	if(GPIOx->IDR&pinNumber)
	{
		return GPIO_Pin_Set;
	}
	else
	{
		return GPIO_Pin_Reset;
	}
}

void GPIO_TogglePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
	uint32_t tempODRReg = GPIOx->ODR;

	GPIOx->BSRR = ((tempODRReg&pinNumber) << 16U) | (~(tempODRReg)&pinNumber);
}
