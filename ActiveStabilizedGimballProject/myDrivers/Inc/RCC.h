#ifndef INC_RCC_H_
#define INC_RCC_H_

#include "stm32f407xx.h"


/*
 * Enable Macros for RCC
 */
#define RCC_GPIOA_CLOCK_ENABLE()			do{	uint32_t tempValue = 0;	\
												SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN);		\
												tempValue = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN);	\
												UNUSED(tempValue);		\
											}while(0)
#define RCC_GPIOB_CLOCK_ENABLE()			do{	uint32_t tempValue = 0;	\
												SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOBEN);		\
												tempValue = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOBEN);	\
												UNUSED(tempValue);		\
											}while(0)
#define RCC_GPIOD_CLOCK_ENABLE()			do{	uint32_t tempValue = 0;	\
												SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIODEN);		\
												tempValue = READ_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIODEN);	\
												UNUSED(tempValue);		\
											}while(0)
#define RCC_TIM3_CLOCK_ENABLE()				do{	uint32_t tempValue = 0;	\
												SET_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM3EN);		\
												tempValue = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM3EN);	\
												UNUSED(tempValue);		\
											}while(0)
#define RCC_TIM6_CLOCK_ENABLE()				do{	uint32_t tempValue = 0;	\
												SET_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM6EN);		\
												tempValue = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM6EN);	\
												UNUSED(tempValue);		\
											}while(0)
#define RCC_I2C_CLOCK_ENABLE()				do{ uint32_t tempValue = 0;	\
												SET_BIT(RCC->APB1ENR, RCC_APB1ENR_I2C1EN);		\
												tempValue = READ_BIT(RCC->APB1ENR, RCC_APB1ENR_I2C1EN);	\
												UNUSED(tempValue);		\
											}while(0)
#define RCC_ADC1_CLOCK_ENABLE()				do{	uint32_t tempValue = 0;	\
												SET_BIT(RCC->APB2ENR, RCC_APB2ENR_ADC1EN);		\
												tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_ADC1EN);	\
												UNUSED(tempValue);		\
											}while(0)



/*
 * Disable Macros for RCC
 */
#define RCC_GPIOA_CLOCK_DISABLE()			CLEAR_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIOAEN);
#define RCC_GPIOD_CLOCK_DISABLE()			CLEAR_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIODEN);
#define RCC_TIM3_CLOCK_DISABLE()			CLEAR_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM3EN);
#define RCC_TIM6_CLOCK_DISABLE()			CLEAR_BIT(RCC->APB1ENR, RCC_APB1ENR_TIM6EN);
#define RCC_ADC1_CLOCK_DISABLE()			CLEAR_BIT(RCC->APB2ENR, RCC_APB2ENR_ADC1EN);

uint32_t RCC_GetSystemClock	(void);
uint32_t RCC_GetHClock(void);
uint32_t RCC_GetPClock1(void);
uint32_t RCC_GetPClock2(void);


#endif /* INC_RCC_H_ */
