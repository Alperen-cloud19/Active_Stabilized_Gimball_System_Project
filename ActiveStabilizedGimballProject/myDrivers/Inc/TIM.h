#ifndef INC_TIM_H_
#define INC_TIM_H_
#include "stm32f407xx.h"

/*
 * @def_group TIM_Channels
 */
#define TIM_CHANNEL_1			(1U)
#define TIM_CHANNEL_2			(2U)

/*
 * @def_group TIM_PWM_Modes
 */
#define TIM_OCMODE_PWM1			(0x6U)	//binary--> 110

/*
 * @def_group Auto_Reload_Preload_Modes
 */
#define TIM_ARPE_DISABLE		(0U)
#define TIM_ARPE_ENABLE			(1U)

/*
 * TIM_InitTypeDef_t configuration
 */
typedef struct
{
	uint32_t Prescaler;
	uint32_t Period;
	uint32_t AutoReloadPreload;
}TIM_InitTypeDef_t;

/*
 * TIM_HandleTypeDef_t configuration
 */
typedef struct
{
	TIM_TypeDef_t *Instance;
	TIM_InitTypeDef_t Init;
}TIM_HandleTypeDef_t;

/*
 * API Protocols
 */
void TIM_BaseInit(TIM_HandleTypeDef_t *TIM_Handle);
void TIM_PWM_ChannelConfig(TIM_TypeDef_t *TIMx, uint8_t channel);
void TIM_SetCompare(TIM_TypeDef_t *TIMx, uint8_t channel, uint32_t pulse);
void TIM_PeriphCmd(TIM_TypeDef_t *TIMx, Functional_State_t state);
Flag_Status_t TIM_GetFlagStatus(TIM_TypeDef_t *TIMx, uint32_t flag);
void TIM_ClearFlag(TIM_TypeDef_t *TIMx, uint32_t flag);

#endif	/* INC_TIM_H_ */
