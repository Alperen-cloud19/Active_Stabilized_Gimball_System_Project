#include "RCC.h"

static const uint8_t AHB_Prescaler[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9};
static const uint8_t APB_Prescaler[8] = {0, 0, 0, 0, 1, 2, 3, 4};

/**
  * @brief  Aktif sistem saat frekansini (SYSCLK) dondurur.
  * @retval SYSCLK frekansi (Hz)
*/
uint32_t RCC_GetSystemClock	(void)
{
	uint32_t sysClock = 0U;
	uint32_t clkSource = (uint8_t)((RCC->CFGR >> 2U) & 0x3U);	/* SWS [3:2] */

	switch(clkSource)
	{
	case 0:
		sysClock = 16000000;	/* system clock = 16 MHz --> HSI */
		break;
	case 1:
		sysClock = 8000000;		/* system clock = 8 MHz  --> HSE */
		break;
	/*case 2:
		sysClock -> PLL;
		break;*/
	default:
		sysClock = 16000000;
		break;
	}
	return sysClock;
}

/**
  * @brief  AHB veri yolu saat frekansini (HCLK) dondurur.
  * @retval HCLK frekansi (Hz)
*/
uint32_t RCC_GetHClock(void)
{
	uint32_t sysClock = RCC_GetSystemClock();
	uint32_t hpre = (uint8_t)((RCC->CFGR >> 4U) & 0xFU);	/* HPRE [7:4] --> AHB_Prescaler */
	uint32_t shift = AHB_Prescaler[hpre];					/* Shifting by hpre value */

	return (sysClock >> shift);
}

/**
  * @brief  APB1 veri yolu saat frekansini (PCLK1) dondurur.
  * @retval PCLK1 frekansi (Hz)
*/
uint32_t RCC_GetPClock1(void)
{
	uint32_t hClock = RCC_GetSystemClock();
	uint32_t ppre1 = ((RCC->CFGR >> 10U) & 0x7U);			/* PPRE1 [12:10] */
	uint32_t shift = APB_Prescaler[ppre1];

	return (hClock >> shift);
}

/**
  * @brief  APB2 veri yolu saat frekansini (PCLK2) dondurur.
  * @retval PCLK2 frekansi (Hz)
*/
uint32_t RCC_GetPClock2(void)
{
	uint32_t hClock = RCC_GetSystemClock();
	uint32_t ppre2 = ((RCC->CFGR >> 13U) & 0x7U);			/* PPRE2 [15:13] */
	uint32_t shift = APB_Prescaler[ppre2];

	return (hClock >> shift);
}
