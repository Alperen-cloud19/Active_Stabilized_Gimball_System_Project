#ifndef INC_ADC_H_
#define INC_ADC_H_
#include "stm32f407xx.h"

/*
 * Configuration Macros
 */
//Resolution (CR1->RES)
#define ADC_RES_12BIT			(0x0U)
#define ADC_RES_10BIT			(0x1U)
#define ADC_RES_8BIT			(0x2U)
#define ADC_RES_6BIT			(0x3U)

//Data Align (CR2->ALIGN)
#define ADC_ALIGN_RIGHT			(0x0U)
#define ADC_ALIGN_LEFT			(0x1U)

//Prescaler (CCR->ADCPRE)
#define ADC_ADCPRE_DIV2			(0x0U)
#define ADC_ADCPRE_DIV4			(0x1U)
#define ADC_ADCPRE_DIV6			(0x2U)
#define ADC_ADCPRE_DIV8			(0x3U)

//Sample Time (SMPR2)
#define ADC_SMP_84CYCLES		(0x4U)
#define ADC_SMP_112CYCLES		(0x5U)
#define ADC_SMP_144CYCLES		(0x6U)
#define ADC_SMP_480CYCLES		(0x7U)

//Channels
#define ADC_CHANNEL_0			(0U)
#define ADC_CHANNEL_1			(1U)
//Channels for sample time
#define ADC_SMPR_CHANNEL_0			(0U)
#define ADC_SMPR_CHANNEL_1			(3U)


/*
 * ADC_InitTypeDef_t configuration
 */
typedef struct
{
	uint32_t Resolution;
	uint32_t DataAlign;
	uint32_t Prescaler;
	uint32_t SampleTime;
}ADC_InitTypeDef_t;

/*
 * ADC_HandleTypeDef_t configuration
 */
typedef struct
{
	ADC_TypeDef_t *Instance;
	ADC_InitTypeDef_t Init;
}ADC_HandleTypeDef_t;

/*
 * ADC API Protocols
 */
void ADC_Init(ADC_HandleTypeDef_t *ADC_Handle);
void ADC_PeriphCmd(ADC_TypeDef_t *ADCx, Functional_State_t state);
uint16_t ADC_ReadChannel(ADC_TypeDef_t *ADCx, uint8_t channel);
uint16_t ADC_ReadAverage(ADC_TypeDef_t *ADCx, uint8_t channel, uint8_t samples);

#endif /* INC_ADC_H_ */
