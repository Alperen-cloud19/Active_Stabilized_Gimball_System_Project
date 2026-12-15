#include "stm32f407xx.h"
#include <stdint.h>

#define SERVO_MIN_PULSE					(700)
#define SERVO_MAX_PULSE					(2400)
#define SERVO_CENTER_PULSE				(1500)

#define JOY_CENTER_X					(2070)
#define JOY_CENTER_Y					(2100)
#define JOY_DEADZONE					(200)

#define CRANE_SPEED_DIV					(50)

__IO uint32_t pclk1 = 0;
__IO uint32_t pclk2 = 0;
__IO uint16_t joyX = 0, joyY = 0 ;
int32_t pulseX = SERVO_CENTER_PULSE;
int32_t pulseY = SERVO_CENTER_PULSE;


TIM_HandleTypeDef_t TIM_Handle = { 0 };
ADC_HandleTypeDef_t ADC_Handle = { 0 };
TIM_HandleTypeDef_t TIM6_Handle = { 0 };		//Every 20ms reading thanks to TIM6

static void GPIO_LedConfig();
static void TIM_TestConfig();
static void ADC_TestConfig();
static void TIM6_TestConfig();
static void GPIO_CenterMod();
//static void delay(int ms);

int main(void)
{
	RCC_GPIOA_CLOCK_ENABLE();
	RCC_GPIOD_CLOCK_ENABLE();
	RCC_TIM3_CLOCK_ENABLE();
	RCC_TIM6_CLOCK_ENABLE();
	RCC_ADC1_CLOCK_ENABLE();

	pclk1 = RCC_GetPClock2();
	pclk2 = RCC_GetPClock2();
    /* Loop forever */
	//for(;;);
	GPIO_LedConfig();
	TIM_TestConfig();
	ADC_TestConfig();
	TIM6_TestConfig();
	GPIO_CenterMod();

	while(1)
	{
		if(TIM_GetFlagStatus(TIM6, TIM_SR_UIF) == FLAG_SET)
		{
			TIM_ClearFlag(TIM6, TIM_SR_UIF);
					/*for(int i = 700; i < 2400; i++)
					{
						TIM_SetCompare(TIM3, TIM_CHANNEL_1, i);
						delay(1);
						TIM_SetCompare(TIM3, TIM_CHANNEL_2, i);
						delay(1);
					}*/
			joyX = ADC_ReadChannel(ADC1, ADC_CHANNEL_0);
			joyY = ADC_ReadChannel(ADC1, ADC_CHANNEL_1);

			int32_t errX = (int32_t)joyX - JOY_CENTER_X;
			int32_t errY = (int32_t)joyY - JOY_CENTER_Y;

			int32_t absX = (errX < 0) ? -errX : errX;
			int32_t absY = (errY < 0) ? -errY : errY;

			//If you push the joystick slightly, the crane rotates slowly;
			//if you push it all the way, it rotates quickly.
			//As soon as you release it, the input falls within the "errX" deadzone,
			//and the crane remains fixed in its current position.
			/* Only move if one axis is at least twice as dominant as the other (4-way "+" control) */
			if((absX > JOY_DEADZONE) && (absX > (absY*2)))
			{
				pulseX += (errX / CRANE_SPEED_DIV);
			}

			if((absY > JOY_DEADZONE) && (absY > (absX*2)))
			{
				pulseY -= (errY / CRANE_SPEED_DIV);
			}

			if(pulseX > SERVO_MAX_PULSE)
			{
				pulseX = SERVO_MAX_PULSE;
			}
			if(pulseX < SERVO_MIN_PULSE)
			{
				pulseX = SERVO_MIN_PULSE;
			}
			if(pulseY > SERVO_MAX_PULSE)
			{
				pulseY = SERVO_MAX_PULSE;
			}
			if(pulseY < SERVO_MIN_PULSE)
			{
				pulseY = SERVO_MIN_PULSE;
			}

			//Center mod checking
			if(GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_Pin_Reset)
			{
				pulseX = SERVO_CENTER_PULSE;
				pulseY = SERVO_CENTER_PULSE;
			}

			TIM_SetCompare(TIM3, TIM_CHANNEL_1, (int32_t)pulseX);
			TIM_SetCompare(TIM3, TIM_CHANNEL_2, (int32_t)pulseY);

			static uint16_t ledCounter = 0;

			ledCounter++;

			while(ledCounter >= 25U)
			{
				GPIO_TogglePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
				ledCounter = 0;
			}
		}

	}
}

static void GPIO_LedConfig()
{
	GPIO_InitTypeDef_t GPIO_InitStruct = { 0 };
	GPIO_InitStruct.pinNumber = (GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
	GPIO_InitStruct.Mode = GPIO_OUTPUT_MODE;
	GPIO_InitStruct.OType = GPIO_OTYPE_PP;
	GPIO_InitStruct.PuPd = GPIO_PUPDR_NOPULL;
	GPIO_InitStruct.Speed = GPIO_OSPEED_LOW;

	GPIO_Init(GPIOD, &GPIO_InitStruct);
}
static void GPIO_CenterMod()
{
	GPIO_InitTypeDef_t GPIO_CenterMod_InitStruct = { 0 };
	GPIO_CenterMod_InitStruct.pinNumber = GPIO_PIN_2;
	GPIO_CenterMod_InitStruct.Mode = GPIO_INPUT_MODE;
	GPIO_CenterMod_InitStruct.Speed = GPIO_OSPEED_HIGH;
	GPIO_CenterMod_InitStruct.PuPd = GPIO_PUPDR_PULLUP;

	GPIO_Init(GPIOA, &GPIO_CenterMod_InitStruct);
}

static void TIM_TestConfig()
{
	GPIO_InitTypeDef_t GPIO_TIM_InitStruct = { 0 };
	GPIO_TIM_InitStruct.pinNumber = (GPIO_PIN_6 | GPIO_PIN_7);
	GPIO_TIM_InitStruct.Mode = GPIO_AF_MODE;
	GPIO_TIM_InitStruct.OType = GPIO_OTYPE_PP;
	GPIO_TIM_InitStruct.PuPd = GPIO_PUPDR_NOPULL;
	GPIO_TIM_InitStruct.Speed = GPIO_OSPEED_HIGH;
	GPIO_TIM_InitStruct.Alternate = GPIO_AF2;

	GPIO_Init(GPIOA, &GPIO_TIM_InitStruct);

	TIM_Handle.Instance = TIM3;
	TIM_Handle.Init.Prescaler = 15;
	TIM_Handle.Init.Period = 19999;
	TIM_Handle.Init.AutoReloadPreload = TIM_ARPE_ENABLE;

	TIM_BaseInit(&TIM_Handle);

	TIM_PWM_ChannelConfig(TIM3, TIM_CHANNEL_1);
	TIM_PWM_ChannelConfig(TIM3, TIM_CHANNEL_2);

	TIM_SetCompare(TIM3, TIM_CHANNEL_1, 1500);
	TIM_SetCompare(TIM3, TIM_CHANNEL_2, 1000);

	TIM_PeriphCmd(TIM3, ENABLE);
}

static void ADC_TestConfig()
{
	GPIO_InitTypeDef_t GPIO_ADC_InitStruct = { 0 };
	GPIO_ADC_InitStruct.pinNumber = (GPIO_PIN_0 | GPIO_PIN_1);
	GPIO_ADC_InitStruct.Mode = GPIO_ANALOG_MODE;
	GPIO_ADC_InitStruct.PuPd = GPIO_PUPDR_NOPULL;
	GPIO_ADC_InitStruct.Speed = GPIO_OSPEED_HIGH;

	GPIO_Init(GPIOA, &GPIO_ADC_InitStruct);

	ADC_Handle.Instance = ADC1;

	ADC_Handle.Init.Resolution = ADC_RES_12BIT;
	ADC_Handle.Init.DataAlign = ADC_ALIGN_RIGHT;
	ADC_Handle.Init.Prescaler = ADC_ADCPRE_DIV4;
	ADC_Handle.Init.SampleTime = ADC_SMP_480CYCLES;

	ADC_Init(&ADC_Handle);

	ADC_PeriphCmd(ADC1, ENABLE);

}

static void TIM6_TestConfig()
{
	TIM6_Handle.Instance = TIM6;

	TIM6_Handle.Init.Prescaler = 15999;
	TIM6_Handle.Init.Period = 19;
	TIM6_Handle.Init.AutoReloadPreload = TIM_ARPE_ENABLE;

	TIM_BaseInit(&TIM6_Handle);

	TIM_PeriphCmd(TIM6, ENABLE);
}


/*
static void delay(int ms)
{
	for(int i = 0; i < ms; i++)
	{
		__IO int y = 0;
		while(y < 4000){y++;}
	}
}
*/
