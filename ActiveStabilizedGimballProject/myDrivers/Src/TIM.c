#include "TIM.h"

void TIM_BaseInit(TIM_HandleTypeDef_t *TIM_Handle)
{
	TIM_Handle->Instance->PSC = TIM_Handle->Init.Prescaler;
	TIM_Handle->Instance->ARR = TIM_Handle->Init.Period;

	if(TIM_Handle->Init.AutoReloadPreload == TIM_ARPE_ENABLE)
	{
		TIM_Handle->Instance->CR1 |= TIM_CR1_ARPE;
	}
	else
	{
		TIM_Handle->Instance->CR1 &= ~TIM_CR1_ARPE;
	}

	TIM_Handle->Instance->EGR = TIM_EGR_UG;
	TIM_Handle->Instance->SR &= ~TIM_SR_UIF;			//Avoid fake trigging
}

void TIM_PWM_ChannelConfig(TIM_TypeDef_t *TIMx, uint8_t channel)
{

	switch(channel)
	{
	// For Channel-1
	case TIM_CHANNEL_1:
		// First channel is OFF (CC1S is writeable)
		TIMx->CCER &= ~TIM_CCER_CC1E;

		// CC1S[1:0] = 00 (Output modu)
		TIMx->CCMR1 &= ~(0x3U << TIM_CCMR1_CC1S_POS);

		// OC1M[2:0] = 110 (PWM Mode 1) -> First clean, after write
		TIMx->CCMR1 &= ~(0x7U << TIM_CCMR1_OC1M_POS);
		TIMx->CCMR1 |= (TIM_OCMODE_PWM1 << TIM_CCMR1_OC1M_POS);

		// OC1PE = 1 (CCR1 preload active)
		TIMx->CCMR1 |= TIM_CCMR1_OC1PE;

		// CC1P = 0 (Active High), CC1E = 1 (Output Active)
		TIMx->CCER &= ~(0x1U << TIM_CCER_CC1P_POS);

		TIMx->CCER |= TIM_CCER_CC1E;
		break;

	// For Channel-2
	case TIM_CHANNEL_2:
		// First channel is OFF (CC2S is writeable)
		TIMx->CCER &= ~TIM_CCER_CC2E;

		// CC2S[1:0] = 00 (Output modu)
		TIMx->CCMR1 &= ~(0x3U << TIM_CCMR1_CC2S_POS);

		// OC2M[2:0] = 110 (PWM Mode 1) -> First clean, after write
		TIMx->CCMR1 &= ~(0x7U << TIM_CCMR1_OC2M_POS);
		TIMx->CCMR1 |= (TIM_OCMODE_PWM1 << TIM_CCMR1_OC2M_POS);

		// OC2PE = 1 (CCR2 preload active)
		TIMx->CCMR1 |= TIM_CCMR1_OC2PE;

		// CC2P = 0 (Active High), CC2E = 2 (Output Active)
		TIMx->CCER &= ~TIM_CCER_CC2P;

		TIMx->CCER |= TIM_CCER_CC2E;
		break;

	default:
		break;
	}
}

void TIM_SetCompare(TIM_TypeDef_t *TIMx, uint8_t channel, uint32_t pulse)
{
	switch(channel)
	{
	case TIM_CHANNEL_1:
		TIMx->CCR1 = pulse;
		break;
	case TIM_CHANNEL_2:
		TIMx->CCR2 = pulse;
		break;
	default:
		break;
	}
}

void TIM_PeriphCmd(TIM_TypeDef_t *TIMx, Functional_State_t state)
{
	if(state == ENABLE)
	{
		TIMx->CR1 |= TIM_CR1_CEN;
	}
	else
	{
		TIMx->CR1 &= ~TIM_CR1_CEN;
	}
}

Flag_Status_t TIM_GetFlagStatus(TIM_TypeDef_t *TIMx, uint32_t flag)
{
	if(TIMx->SR & flag)
	{
		return FLAG_SET;
	}
	else
	{
		return FLAG_RESET;
	}
}

void TIM_ClearFlag(TIM_TypeDef_t *TIMx, uint32_t flag)
{
	TIMx->SR &= ~flag;
}

