#include "ADC.h"

void ADC_Init(ADC_HandleTypeDef_t *ADC_Handle)
{
	ADC_COMMON->CCR &= ~(0x3U << ADC_COMMON_CCR_ADCPRE_POS);
	ADC_COMMON->CCR |= (ADC_Handle->Init.Prescaler << ADC_COMMON_CCR_ADCPRE_POS);

	ADC_Handle->Instance->CR1 &= ~(0x3U << ADC_CR1_RES_POS);
	ADC_Handle->Instance->CR1 |= (ADC_Handle->Init.Resolution << ADC_CR1_RES_POS);

	ADC_Handle->Instance->CR2 &= ~(0x1U << ADC_CR2_ALIGN_POS);
	ADC_Handle->Instance->CR2 |= (ADC_Handle->Init.DataAlign << ADC_CR2_ALIGN_POS);

	ADC_Handle->Instance->CR2 &= ~(0x1U << ADC_CR2_CONT_POS);

	ADC_Handle->Instance->SMPR2 &= ~(0x7U << ADC_SMPR_CHANNEL_0);
	ADC_Handle->Instance->SMPR2 |= (ADC_Handle->Init.SampleTime << ADC_SMPR_CHANNEL_0);

	ADC_Handle->Instance->SMPR2 &= ~(0x7U << ADC_SMPR_CHANNEL_1);
	ADC_Handle->Instance->SMPR2 |= (ADC_Handle->Init.SampleTime << ADC_SMPR_CHANNEL_1);

}

void ADC_PeriphCmd(ADC_TypeDef_t *ADCx, Functional_State_t state)
{
	if (state == ENABLE)
	{
		ADCx->CR2 |= ADC_CR2_ADON;
	}
	else
	{
		ADCx->CR2 &= ~ADC_CR2_ADON;
	}
}

uint16_t ADC_ReadChannel(ADC_TypeDef_t *ADCx, uint8_t channel)
{
	ADCx->SQR1 &= ~(0xFU << ADC_SQR1_L3_POS);		//L[3:0] register value must be 0000 for 1 convension

	ADCx->SQR3 &= ~(0x1FU << ADC_SQR3_SQ1_POS);		//SQ1[4:0] register clean for 1st convension in regular sequence
	ADCx->SQR3 |= (channel << ADC_SQR3_SQ1_POS);

	ADCx->CR2 |= ADC_CR2_SWSTART;					//Start conversion of regular channels

	while(!(ADCx->SR & ADC_SR_EOC));				//Wait convension complete

	return (uint16_t)(ADCx->DR);					//Read DR register, EOC register clean automatically
}

uint16_t ADC_ReadAverage(ADC_TypeDef_t *ADCx, uint8_t channel, uint8_t samples)
{
	if(samples == 0)
	{
		return 0U;
	}

	uint32_t sum = 0;
	for(uint8_t i = 0; i < samples; i++)
	{
		sum += ADC_ReadChannel(ADCx, channel);
	}
	return (uint16_t)(sum /= samples);
}
