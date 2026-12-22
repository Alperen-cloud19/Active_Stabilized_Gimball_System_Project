#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#include <stdint.h>
#include <string.h>
#include <stddef.h>

/*
 * Microprocessor Defines
 */

#define __IO volatile
#define SET_BIT(REG,BIT)			((REG) |= (BIT))
#define CLEAR_BIT(REG,BIT)			((REG) &= ~(BIT))
#define READ_BIT(REG,BIT)			((REG) &  (BIT))
#define UNUSED(x)					(void)(x)


typedef enum
{
	DISABLE = 0x0U,
	ENABLE = !DISABLE
}Functional_State_t;
typedef enum
{
	FLAG_RESET = 0x0U,
	FLAG_SET = !FLAG_RESET
}Flag_Status_t;


/*
 * Memory Base Addresses
 */
//UL -> 'UNSIGNED LONG' demektir.
//SRAM2'yi bulmak icin SRAM1'in baslangicindan 112KB(112*1024 Bayt) ilerleyince SRAM2'nin baslangic adresi bulunur.
#define FLASH_BASE_ADDR				(0x08000000UL)						/* Flash Base Address (up to 1MB)   	*/
#define SRAM2_BASE_ADDR				(0x2001C000UL)						/* SRAM2 Base Address (up to 16KB)  	*/
#define SRAM1_BASE_ADDR				(0x20000000UL)						/* SRAM1 Base Address (up to 112KB) 	*/

/*
 * Memory and Bus Addresses
 */
#define PERIPH_BASE_ADDR			(0x40000000UL)						/* All peripherals start this address 	*/

#define APB1_BASE_ADDR				(PERIPH_BASE_ADDR + 0x00000UL)		/* APB1 Base Address -- 0x4000 0000		*/
#define APB2_BASE_ADDR				(PERIPH_BASE_ADDR + 0x10000UL)		/* APB2 Base Address -- 0x4001 0000		*/
#define AHB1_BASE_ADDR				(PERIPH_BASE_ADDR + 0x20000UL)		/* AHB1 Base Address -- 0x4002 0000     */

/*
 * Peripherals Addresses
 */
//AHB1 BUS
#define GPIOA_BASE_ADDR				(AHB1_BASE_ADDR + 0x0000UL)			/* GPIO A Base Address 					*/
#define GPIOB_BASE_ADDR				(AHB1_BASE_ADDR + 0x0400UL)			/* GPIO B Base Address 					*/
#define GPIOD_BASE_ADDR				(AHB1_BASE_ADDR + 0x0C00UL)			/* GPIO D Base Address 					*/
#define RCC_BASE_ADDR				(AHB1_BASE_ADDR + 0x3800UL)			/* RCC    Base Address 					*/

//APB1 BUS
#define TIM3_BASE_ADDR				(APB1_BASE_ADDR + 0x0400UL)			/* TIM 3  Base Address 					*/
#define TIM6_BASE_ADDR				(APB1_BASE_ADDR + 0x1000UL)			/* TIM 6  Base Address 					*/
#define I2C1_BASE_ADDR				(APB1_BASE_ADDR + 0x5400UL)			/* I2C 1  Base Address				    */

//APB2 BUS
#define ADC1_BASE_ADDR				(APB2_BASE_ADDR + 0x2000UL)			/* ADC 1  Base Address					*/
#define ADC_COMMON_BASE_ADDR		(APB2_BASE_ADDR + 0x2300UL)			/* ADC Common Base Address 				*/



/*
 *	Peripheral Structure Definitions
 */
//RCC_TypeDef_t defination and configuration
typedef struct
{
	__IO uint32_t CR;						/* RCC clock control register        		 				   Address offset : 0x00 	  */
	__IO uint32_t PLLCFGR;					/* RCC PLL configuration register    		 				   Address offset : 0x04 	  */
	__IO uint32_t CFGR;						/* RCC clock configuration register   		 				   Address offset : 0x08 	  */
	__IO uint32_t CIR;						/* RCC clock interrupt register       		 				   Address offset : 0x0C 	  */
	__IO uint32_t AHB1RSTR;					/* RCC AHB1 peripheral reset register 		 				   Address offset : 0x10 	  */
	__IO uint32_t AHB2RSTR;					/* RCC AHB2 peripheral reset register 		 				   Address offset : 0x14 	  */
	__IO uint32_t AHB3RSTR;					/* RCC AHB2 peripheral reset register 		 				   Address offset : 0x18	  */
	__IO uint32_t RESERVED;					/* Reserved register 				  		 				   Address offset : 0x1C 	  */
	__IO uint32_t APB1RSTR;					/* RCC APB1 peripheral reset register 		 				   Address offset : 0x20 	  */
	__IO uint32_t APB2RSTR;					/* RCC APB2 peripheral reset register 		 				   Address offset : 0x24 	  */
	__IO uint32_t RESERVED2[2];				/* Reserved register 				  		 				   Address offset : 0x28-0x2C */
	__IO uint32_t AHB1ENR;					/* RCC AHB1 peripheral clock register 		 				   Address offset : 0x30      */
	__IO uint32_t AHB2ENR;					/* RCC AHB2 peripheral clock register 		 				   Address offset : 0x34	  */
	__IO uint32_t AHB3ENR;					/* RCC AHB3 peripheral clock register 		 				   Address offset : 0x38	  */
	__IO uint32_t RESERVED3;				/* Reserved register 				  		 				   Address offset : 0x3C      */
	__IO uint32_t APB1ENR;					/* RCC APB1 peripheral clock enable register 				   Address offset : 0x40 	  */
	__IO uint32_t APB2ENR;					/* RCC APB2 peripheral clock enable register 				   Address offset : 0x44 	  */
	__IO uint32_t RESERVED4[2];				/* Reserved register 				  		 				   Address offset : 0x48-0x4C */
	__IO uint32_t AHB1LPENR;				/* RCC AHB1 peripheral clock enable in low power mode register Address offset : 0x50	  */
	__IO uint32_t AHB2LPENR;				/* RCC AHB2 peripheral clock enable in low power mode register Address offset : 0x54	  */
	__IO uint32_t AHB3LPENR;				/* RCC AHB3 peripheral clock enable in low power mode register Address offset : 0x58	  */
	__IO uint32_t RESERVED5;				/* Reserved register 				  		 				   Address offset : 0x5C	  */
	__IO uint32_t APB1LPENR;				/* RCC APB1 peripheral clock enable in low power mode register Address offset : 0x60	  */
	__IO uint32_t APB2LPENR;				/* RCC APB2 peripheral clock enable in low power mode register Address offset : 0x64	  */
	__IO uint32_t RESERVED6[2];				/* Reserved register 				  		 				   Address offset : 0x68-0x6C */
	__IO uint32_t BDCR;						/* RCC Backup domain control register 						   Address offset : 0x70	  */
	__IO uint32_t CSR;						/* RCC clock control & status register						   Address offset : 0x74	  */
	__IO uint32_t RESERVED7[2];				/* Reserved register 				  		 				   Address offset : 0x78-0x7C */
	__IO uint32_t SSCGR;					/* RCC spread spectrum clock generation register			   Address offset : 0x80	  */
	__IO uint32_t PLLI2SCFGR;				/* RCC PLLI2S configuration register						   Address offset : 0x84	  */
	__IO uint32_t PLLSAICFGR;				/* RCC PLL configuration register							   Address offset : 0x88	  */
	__IO uint32_t DCKCFGR;					/* RCC Dedicated Clock Configuration Register				   Address offset : 0x8C	  */

}RCC_TypeDef_t;

//GPIO_TypeDef_t defination and configuration
typedef struct
{
	__IO uint32_t MODER;					/* GPIO port mode register  	         	  Address offset : 0x00 	   */
	__IO uint32_t OTYPER;					/* GPIO port output type register        	  Address offset : 0x04	 	   */
	__IO uint32_t OSPEEDR;					/* GPIO port output speed register       	  Address offset : 0x08 	   */
	__IO uint32_t PUPDR;					/* GPIO port pull-up/pull-down register  	  Address offset : 0x0C 	   */
	__IO uint32_t IDR;						/* GPIO port input data register         	  Address offset : 0x10 	   */
	__IO uint32_t ODR;						/* GPIO port output data register        	  Address offset : 0x14 	   */
	__IO uint32_t BSRR;						/* GPIO port bit set/reset register      	  Address offset : 0x18 	   */
	__IO uint32_t LCKR;						/* GPIO port configuration lock register 	  Address offset : 0x1C 	   */
	__IO uint32_t AFR[2];					/* GPIO alternate function low-high registers Address offset : 0x20 - 0x24 */

}GPIO_TypeDef_t;

//TIM_TypeDef_t defination and configuration
typedef struct
{
	__IO uint32_t CR1;						/* TIMx control register 1  		 	 Address offset : 0x00	 */
	__IO uint32_t CR2;						/* TIMx control register 2  		 	 Address offset : 0x04	 */
	__IO uint32_t SMCR;						/* TIMx slave mode control register  	 Address offset : 0x08	 */
	__IO uint32_t DIER;						/* TIMx DMA/Interrupt enable register    Address offset : 0x0C	 */
	__IO uint32_t SR;						/* TIMx status register  				 Address offset : 0x10	 */
	__IO uint32_t EGR;						/* TIMx event generation register  		 Address offset : 0x14	 */
	__IO uint32_t CCMR1;					/* TIMx capture/compare mode register 1  Address offset : 0x18	 */
	__IO uint32_t CCMR2;					/* TIMx capture/compare mode register 2  Address offset : 0x1C	 */
	__IO uint32_t CCER;						/* TIMx capture/compare enable register  Address offset : 0x20	 */
	__IO uint32_t CNT;						/* TIMx counter 						 Address offset : 0x24	 */
	__IO uint32_t PSC;						/* TIMx prescaler		 	 			 Address offset : 0x28	 */
	__IO uint32_t ARR;						/* TIMx auto-reload register  			 Address offset : 0x2C	 */
	__IO uint32_t RESERVED1;				/* TIM RESERVED REGISTER                 Address offset : 0x30   */
	__IO uint32_t CCR1;						/* TIMx capture/compare register 1  	 Address offset : 0x34	 */
	__IO uint32_t CCR2;						/* TIMx capture/compare register 2  	 Address offset : 0x38	 */
	__IO uint32_t CCR3;						/* TIMx capture/compare register 3 		 Address offset : 0x3C 	 */
	__IO uint32_t CCR4;						/* TIMx capture/compare register 4  	 Address offset : 0x40	 */
	__IO uint32_t RESERVED2;				/* TIM RESERVED REGISTER                 Address offset : 0x44   */
	__IO uint32_t DCR;						/* TIMx DMA control register	 	  	 Address offset : 0x48	 */
	__IO uint32_t DMAR;						/* TIMx DMA address for full transfer  	 Address offset : 0x4C	 */
	__IO uint32_t OR;						/* TIMx option register  	 			 Address offset : 0x50	 */
}TIM_TypeDef_t;

//ADC_TypeDef_t defination and configuration
typedef struct
{
	__IO uint32_t SR;						/* ADC status register             				Address offset : 0x00 	   */
	__IO uint32_t CR1;						/* ADC control register 1     	   				Address offset : 0x04 	   */
	__IO uint32_t CR2;						/* ADC control register 2     	   				Address offset : 0x08 	   */
	__IO uint32_t SMPR1;					/* ADC sample time register 1      				Address offset : 0x0C 	   */
	__IO uint32_t SMPR2;					/* ADC sample time register 2      				Address offset : 0x10 	   */
	__IO uint32_t JOFR[4];					/* ADC injected channel data offset register x  Address offset : 0x14-0x20 */
	__IO uint32_t HTR;						/* ADC watchdog higher threshold register     	Address offset : 0x24 	   */
	__IO uint32_t LTR;						/* ADC watchdog lower threshold register     	Address offset : 0x28 	   */
	__IO uint32_t SQR1;						/* ADC regular sequence register 1		  	    Address offset : 0x2C      */
	__IO uint32_t SQR2;						/* ADC regular sequence register 2     			Address offset : 0x30      */
	__IO uint32_t SQR3;						/* ADC regular sequence register 3     			Address offset : 0x34 	   */
	__IO uint32_t JSQR;						/* ADC injected sequence register    		  	Address offset : 0x38 	   */
	__IO uint32_t JDR[4];					/* ADC injected data register x=1-4     		Address offset : 0x3C-0x48 */
	__IO uint32_t DR;						/* ADC regular data register    			 	Address offset : 0x4C 	   */
}ADC_TypeDef_t;

//ADC_Common_TypeDef_t defination and configuration
typedef struct
{
	__IO uint32_t CSR;						/* ADC Common status register									Address offset : 0x00 */
	__IO uint32_t CCR;						/* ADC common control register									Address offset : 0x04 */
	__IO uint32_t CDR;						/* ADC common regular data register for dual and triple modes	Address offset : 0x08 */
}ADC_Common_TypeDef_t;

//I2C_TypeDef_t defination and configuration
typedef struct
{
	__IO uint32_t CR1;						/* I2C Control register 1 			Address offset : 0x00 	*/
	__IO uint32_t CR2;						/* I2C Control register 2 			Address offset : 0x04 	*/
	__IO uint32_t OAR1;						/* I2C Own address register 1 		Address offset : 0x08 	*/
	__IO uint32_t OAR2;						/* I2C Own address register 2 		Address offset : 0x0C 	*/
	__IO uint32_t DR;						/* I2C Data register		 		Address offset : 0x10 	*/
	__IO uint32_t SR1;						/* I2C Status register 1	 		Address offset : 0x14 	*/
	__IO uint32_t SR2;						/* I2C Status register 2	 		Address offset : 0x18 	*/
	__IO uint32_t CCR;						/* I2C Clock control register 		Address offset : 0x1C 	*/
	__IO uint32_t TRISE;					/* I2C TRISE register		 		Address offset : 0x20 	*/
	__IO uint32_t FLTR;						/* I2C FLTR register		 		Address offset : 0x24 	*/
}I2C_TypeDef_t;

/*
 * Macro Defines
 */
//RCC Macro Define
#define RCC							((RCC_TypeDef_t *)(RCC_BASE_ADDR)			   )
//GPIOA-GPIOB-GPIOD Macro Define
#define GPIOA						((GPIO_TypeDef_t *)(GPIOA_BASE_ADDR) 		   )
#define GPIOB						((GPIO_TypeDef_t *)(GPIOB_BASE_ADDR)		   )
#define GPIOD						((GPIO_TypeDef_t *)(GPIOD_BASE_ADDR)	 	   )
//TIM3 - TIM6 Macro Define
#define TIM3						((TIM_TypeDef_t *)(TIM3_BASE_ADDR)  		   )
#define TIM6						((TIM_TypeDef_t *)(TIM6_BASE_ADDR)  		   )
//ADC1 - ADC_COMMON Macro Define
#define ADC1						((ADC_TypeDef_t *)(ADC1_BASE_ADDR)			   )
#define ADC_COMMON					((ADC_Common_TypeDef_t *)(ADC_COMMON_BASE_ADDR))
//I2C1 Macro Define
#define I2C1						((I2C_TypeDef_t *)(I2C1_BASE_ADDR)			   )


/*
 * RCC _Pos, _Msk and Macros
 */
//AHB1 BUS
#define RCC_AHB1ENR_GPIOAEN_POS			(0U)								/* RCC AHB1ENR register GPIOAEN Bit Position */
#define RCC_AHB1ENR_GPIOAEN_MSK			(0x1U << RCC_AHB1ENR_GPIOAEN_POS)	/* RCC AHB1ENR register GPIOAEN Bit Mask     */
#define RCC_AHB1ENR_GPIOAEN				(RCC_AHB1ENR_GPIOAEN_MSK)			/* RCC AHB1ENR register GPIOAEN Bit Macro    */

#define RCC_AHB1ENR_GPIOBEN_POS			(1U)								/* RCC AHB1ENR register GPIOBEN Bit Position */
#define RCC_AHB1ENR_GPIOBEN_MSK			(0x1U << RCC_AHB1ENR_GPIOBEN_POS)	/* RCC AHB1ENR register GPIOBEN Bit Mask	 */
#define RCC_AHB1ENR_GPIOBEN				(RCC_AHB1ENR_GPIOBEN_MSK)			/* RCC AHB1ENR register GPIOBEN Bit Macro	 */

#define RCC_AHB1ENR_GPIODEN_POS			(3U)								/* RCC AHB1ENR register GPIODEN Bit Position */
#define RCC_AHB1ENR_GPIODEN_MSK			(0x1U << RCC_AHB1ENR_GPIODEN_POS)	/* RCC AHB1ENR register GPIODEN Bit Mask     */
#define RCC_AHB1ENR_GPIODEN				(RCC_AHB1ENR_GPIODEN_MSK)			/* RCC AHB1ENR register GPIODEN Macro		 */

//APB1 BUS
#define RCC_APB1ENR_TIM3EN_POS			(1U)								/* RCC APB1ENR register TIM3EN Bit Position	 */
#define RCC_APB1ENR_TIM3EN_MSK			(0x1U << RCC_APB1ENR_TIM3EN_POS)	/* RCC APB1ENR register TIM3EN Bit Msk		 */
#define RCC_APB1ENR_TIM3EN				(RCC_APB1ENR_TIM3EN_MSK)			/* RCC APB1ENR register TIM3EN Bit Macro	 */

#define RCC_APB1ENR_TIM6EN_POS			(4U)								/* RCC APB1ENR register TIM6EN Bit Position	 */
#define RCC_APB1ENR_TIM6EN_MSK			(0x1U << RCC_APB1ENR_TIM6EN_POS)	/* RCC APB1ENR register TIM6EN Bit Msk	 	 */
#define RCC_APB1ENR_TIM6EN				(RCC_APB1ENR_TIM6EN_MSK)			/* RCC APB1ENR register TIM6EN Bit Macro	 */

#define RCC_APB1ENR_I2C1EN_POS			(21U)								/* RCC APB1ENR register I2C1EN Bit Position	 */
#define RCC_APB1ENR_I2C1EN_MSK			(0x1U << RCC_APB1ENR_I2C1EN_POS)	/* RCC APB1ENR register I2C1EN Bit Msk		 */
#define RCC_APB1ENR_I2C1EN				(RCC_APB1ENR_I2C1EN_MSK)			/* RCC APB1ENR register I2C1EN Bit Macro	 */

//APB2 BUS
#define RCC_APB2ENR_ADC1EN_POS			(8U)								/* RCC APB2ENR register ADC1EN Bit Position  */
#define RCC_APB2ENR_ADC1EN_MSK			(0x1U << RCC_APB2ENR_ADC1EN_POS)	/* RCC APB2ENR register ADC1EN Bit Mask	     */
#define RCC_APB2ENR_ADC1EN				(RCC_APB2ENR_ADC1EN_MSK)			/* RCC APB2ENR register ADC1EN Bit Macro     */

/*
 * TIM _Pos, _Msk and Macros
 */
//CR1 Register	(CEN: Counter enable --- ARPE: Auto-reload preload enable)
#define TIM_CR1_CEN_POS					(0U)								/* TIM CR1 register CEN Bit Position 		 */
#define TIM_CR1_CEN_MSK					(0x1U << TIM_CR1_CEN_POS)			/* TIM CR1 register CEN Bit Mask	 		 */
#define TIM_CR1_CEN						(TIM_CR1_CEN_MSK)					/* TIM CR1 register CEN Bit Macro	 		 */

#define TIM_CR1_ARPE_POS				(7U)								/* TIM CR1 register ARPE Bit Position 		 */
#define TIM_CR1_ARPE_MSK				(0x1U << TIM_CR1_ARPE_POS)			/* TIM CR1 register ARPE Bit Mask 			 */
#define TIM_CR1_ARPE					(TIM_CR1_ARPE_MSK)					/* TIM CR1 register ARPE Bit Maxro	 		 */

//EGR Register	(UG: Update generation)
#define TIM_EGR_UG_POS					(0U)								/* TIM EGR register UG Bit Position 		 */
#define TIM_EGR_UG_MSK					(0x1U << TIM_EGR_UG_POS)			/* TIM EGR register UG Bit Mask 			 */
#define TIM_EGR_UG						(TIM_EGR_UG_MSK)					/* TIM EGR register UG Bit Macro	 		 */

//SR Register (UIF: Update interrupt flag)
#define TIM_SR_UIF_POS					(0U)								/* TIM SR register UIF Bit Position 		 */
#define TIM_SR_UIF_MSK					(0x1U << TIM_SR_UIF_POS)			/* TIM SR register UIF Bit Mask		 		 */
#define TIM_SR_UIF						(TIM_SR_UIF_MSK)					/* TIM SR register UIF Bit Macro 	 		 */

//CCER Register	(CC1E: Capture/Compare 1 output enable ---  CC2E: Capture/Compare 2 output enable)
//CCER Register (CC1P: Capture/Compare 1 output Polarity ---  CC2P: Capture/Compare 2 output Polarity)
#define TIM_CCER_CC1E_POS				(0U)								/* TIM CCER register CC1E Bit Position 		 */
#define TIM_CCER_CC1E_MSK				(0x1U << TIM_CCER_CC1E_POS)			/* TIM CCER register CC1E Bit Mask	 		 */
#define TIM_CCER_CC1E					(TIM_CCER_CC1E_MSK)					/* TIM CCER register CC1E Bit Macro	 		 */

#define TIM_CCER_CC1P_POS				(1U)								/* TIM CCER register CC1P Bit Position 		 */
#define TIM_CCER_CC1P_MSK				(0x1U << TIM_CCER_CC1P_POS)			/* TIM CCER register CC1P Bit Position 		 */
#define TIM_CCER_CC1P					(TIM_CCER_CC1P_MSK)					/* TIM CCER register CC1P Bit Position 		 */

#define TIM_CCER_CC2E_POS				(4U)								/* TIM CCER register CC2E Bit Position 		 */
#define TIM_CCER_CC2E_MSK				(0x1U << TIM_CCER_CC2E_POS)			/* TIM CCER register CC2E Bit Mask	 		 */
#define TIM_CCER_CC2E					(TIM_CCER_CC2E_MSK)					/* TIM CCER register CC2E Bit Macro 		 */

#define TIM_CCER_CC2P_POS				(5U)								/* TIM CCER register CC2P Bit Position 		 */
#define TIM_CCER_CC2P_MSK				(0x1U << TIM_CCER_CC2P_POS)			/* TIM CCER register CC2P Bit Mask 			 */
#define TIM_CCER_CC2P					(TIM_CCER_CC2P_MSK)					/* TIM CCER register CC2P Bit Macro 		 */

//CCMR1 Registers(CC1S: Capture/Compare 1 selection --- CC2S: Capture/Compare 2 selection)
//CCMR1 Registers(OC1M: Output compare 1 mode  ---  OC2M: Output compare 2 mode)
//CCMR1 Registers(OC1PE: Output compare 1 preload enable  ---  OC2PE: Output compare 2 preload enable)
#define TIM_CCMR1_CC1S_POS				(0U)								/* TIM CCMR1 register CC1S Bit Position 	 */
#define TIM_CCMR1_CC1S_MSK				(0x3U << TIM_CCMR1_CC1S_POS)		/* TIM CCMR1 register CC1S Bit Mask		 	 */
#define TIM_CCMR1_CC1S					(TIM_CCMR1_CC1S_MSK)				/* TIM CCMR1 register CC1S Bit Macro	 	 */

#define TIM_CCMR1_OC1M_POS				(4U)								/* TIM CCMR1 register OC1M Bit Position 	 */
#define TIM_CCMR1_OC1M_MSK				(0x7U << TIM_CCMR1_OC1M_POS)		/* TIM CCMR1 register OC1M Bit Mask		 	 */
#define TIM_CCMR1_OC1M					(TIM_CCMR1_OC1M_MSK)				/* TIM CCMR1 register OC1M Bit Macro	 	 */

#define TIM_CCMR1_OC1PE_POS				(3U)								/* TIM CCMR1 register OC1PE Bit Position 	 */
#define TIM_CCMR1_OC1PE_MSK				(0x1U << TIM_CCMR1_OC1PE_POS)		/* TIM CCMR1 register OC1PE Bit Mask 		 */
#define TIM_CCMR1_OC1PE					(TIM_CCMR1_OC1PE_MSK)				/* TIM CCMR1 register OC1PE Bit Macro 		 */

#define TIM_CCMR1_CC2S_POS				(8U)								/* TIM CCMR1 register CC2S Bit Position 	 */
#define TIM_CCMR1_CC2S_MSK				(0x3U << TIM_CCMR1_CC2S_POS)		/* TIM CCMR1 register CC2S Bit Mask		 	 */
#define TIM_CCMR1_CC2S					(TIM_CCMR1_CC2S_MSK)				/* TIM CCMR1 register CC2S Bit Macro	 	 */

#define TIM_CCMR1_OC2M_POS				(12U)								/* TIM CCMR1 register OC2M Bit Position 	 */
#define TIM_CCMR1_OC2M_MSK				(0x7U << TIM_CCMR1_OC2M_POS)		/* TIM CCMR1 register OC2M Bit Mask		 	 */
#define TIM_CCMR1_OC2M					(TIM_CCMR1_OC2M_MSK)				/* TIM CCMR1 register OC2M Bit Macro	 	 */

#define TIM_CCMR1_OC2PE_POS				(11U)								/* TIM CCMR1 register OC2PE Bit Position 	 */
#define TIM_CCMR1_OC2PE_MSK				(0x1U << TIM_CCMR1_OC2PE_POS)		/* TIM CCMR1 register OC2PE Bit Mask 		 */
#define TIM_CCMR1_OC2PE					(TIM_CCMR1_OC2PE_MSK)				/* TIM CCMR1 register OC2PE Bit Macro 		 */



/*
 * ADC _Pos, _Msk and Macros
 */
#define ADC_SR_EOC_POS					(1U)								/* ADC SR register EOC Bit Position			 	*/
#define ADC_SR_EOC_MSK					(0x1U << ADC_SR_EOC_POS)			/* ADC SR register EOC Bit Mask				 	*/
#define ADC_SR_EOC						(ADC_SR_EOC_MSK)					/* ADC SR register EOC Bit Macro 			 	*/

#define ADC_CR1_RES_POS					(24U)								/* ADC CR1 register RES Bit Position 		 	*/
#define ADC_CR1_RES_MSK					(0x3U << ADC_CR1_RES_POS)			/* ADC CR1 register RES Bit Mask 	 		 	*/
#define ADC_CR1_RES						(ADC_CR1_RES_MSK)					/* ADC CR1 register RES Bit Macro 	 		 	*/

#define ADC_CR2_ADON_POS				(0U)								/* ADC CR2 register ADON Bit Position 	 	 	*/
#define ADC_CR2_ADON_MSK				(0x1U << ADC_CR2_ADON_POS)			/* ADC CR2 register ADON Bit Mask 	 	 	 	*/
#define ADC_CR2_ADON					(ADC_CR2_ADON_MSK)					/* ADC CR2 register ADON Bit Macro	 	 		*/

#define ADC_CR2_CONT_POS				(1U)								/* ADC CR2 register CONT Bit Position 	 	 	*/
#define ADC_CR2_CONT_MSK				(0x1U << ADC_CR2_CONT_POS)			/* ADC CR2 register CONT Bit Mask	 	 	 	*/
#define ADC_CR2_CONT					(ADC_CR2_CONT_MSK)					/* ADC CR2 register CONT Bit Macro	 	 	 	*/

#define ADC_CR2_ALIGN_POS				(11U)								/* ADC CR2 register ALIGN Bit Position 	 	 	*/
#define ADC_CR2_ALIGN_MSK				(0x1U << ADC_CR2_ALIGN_POS)			/* ADC CR2 register ALIGN Bit Mask	 	 	 	*/
#define ADC_CR2_ALIGN					(ADC_CR2_ALIGN_MSK)					/* ADC CR2 register ALIGN Bit Macro 	 	 	*/

#define ADC_CR2_SWSTART_POS				(30U)								/* ADC CR2 register SWSTART Bit Position 	 	*/
#define ADC_CR2_SWSTART_MSK				(0x1U << ADC_CR2_SWSTART_POS)		/* ADC CR2 register SWSTART Bit Mask	 	 	*/
#define ADC_CR2_SWSTART					(ADC_CR2_SWSTART_MSK)				/* ADC CR2 register SWSTART Bit Macro		 	*/

#define ADC_SQR1_L3_POS					(20U)								/* ADC SQR1 register L3 Bit Position 		 	*/
#define ADC_SQR1_L3_MSK					(0xFU << ADC_SQR1_L3_POS)			/* ADC SQR1 register L3 Bit Mask		 	 	*/
#define ADC_SQR1_L3						(ADC_SQR1_L3_MSK)					/* ADC SQR1 register L3 Bit Macro 		 		*/

#define ADC_SQR3_SQ1_POS				(0U)								/* ADC SQR3 register SQ1 Bit Position 		 	*/
#define ADC_SQR3_SQ1_MSK				(0x1FU << ADC_SQR3_SQ1_POS)			/* ADC SQR3 register SQ1 Bit Mask		 	 	*/
#define ADC_SQR3_SQ1					(ADC_SQR3_SQ1_MSK)					/* ADC SQR3 register SQ1 Bit Macro 		 		*/

#define ADC_COMMON_CCR_ADCPRE_POS		(16U)								 /* ADC_COMMON CCR register ADCPRE Bit Position */
#define ADC_COMMON_CCR_ADCPRE_MSK		(0x3U << ADC_COMMON_CCR_ADCPRE_POS)	 /* ADC_COMMON CCR register ADCPRE Bit Mask 	*/
#define ADC_COMMON_CCR_ADCPRE			(ADC_COMMON_CCR_ADCPRE_MSK)			 /* ADC_COMMON CCR register ADCPRE Bit Macro    */

/*
 * I2C _Pos, _Msk and Macros
 */
//CR1 Registers:
//(PE: Peripheral enable)
//(START: Start generation)
//(STOP: Stop generation)
//(ACK: Acknowledge enable)
//(SWRST: Software reset)
#define I2C_CR1_PE_POS					(0U)								/* I2C CR1 register PE Bit Position    		*/
#define I2C_CR1_PE_MSK					(0x1U << I2C_CR1_PE_POS)			/* I2C CR1 register PE Bit Mask 	   		*/
#define I2C_CR1_PE						(I2C_CR1_PE_MSK)					/* I2C CR1 register PE Bit Macro 	   		*/

#define I2C_CR1_START_POS				(8U)								/* I2C CR1 register START Bit Position 		*/
#define I2C_CR1_START_MSK				(0x1U << I2C_CR1_START_POS)			/* I2C CR1 register START Bit Mask	   		*/
#define I2C_CR1_START					(I2C_CR1_START_MSK)					/* I2C CR1 register START Bit Macro    		*/

#define I2C_CR1_STOP_POS				(9U)								/* I2C CR1 register STOP Bit Position  		*/
#define I2C_CR1_STOP_MSK				(0x1U << I2C_CR1_STOP_POS)			/* I2C CR1 register STOP Bit Mask	   		*/
#define I2C_CR1_STOP					(I2C_CR1_STOP_MSK)						/* I2C CR1 register STOP Bit Macro     		*/

#define I2C_CR1_ACK_POS					(10U)								/* I2C CR1 register ACK Bit Position   		*/
#define I2C_CR1_ACK_MSK					(0x1U << I2C_CR1_ACK_POS)			/* I2C CR1 register ACK Bit Mask	   		*/
#define I2C_CR1_ACK						(I2C_CR1_ACK_MSK)					/* I2C CR1 register ACK Bit Macro	   		*/

#define I2C_CR1_SWRST_POS				(15U)								/* I2C CR1 register SWRST Bit Position 		*/
#define I2C_CR1_SWRST_MSK				(0x1U << I2C_CR1_SWRST_POS)			/* I2C CR1 register SWRST Bit Mask 	   		*/
#define I2C_CR1_SWRST					(I2C_CR1_SWRST_MSK)					/* I2C CR1 register SWRST Bit Macro    		*/

//CR2 Register
//( FREQ[5:0]: Peripheral clock frequency)
#define I2C_CR2_FREQ_POS				(0U)
#define I2C_CR2_FREQ_MSK				(0x3FU << I2C_CR2_FREQ_POS)
#define I2C_CR2_FREQ					(I2C_CR2_FREQ_MSK)


//SR1 Register:
//(SB: Start bit (Controller mode))
//(ADDR: Address sent (controller mode)/matched (target mode))
//(BTF: Byte transfer finished)
//(RxNE: Data register not empty (receivers))
//(TxE: Data register empty (transmitters))
//(AF: Acknowledge failure)
#define I2C_SR1_SB_POS					(0U)								/* I2C SR1 register SB Bit Position    		*/
#define I2C_SR1_SB_MSK					(0x1U << I2C_SR1_SB_POS)			/* I2C SR1 register SB Bit Mask	       		*/
#define I2C_SR1_SB						(I2C_SR1_SB_MSK)					/* I2C SR1 register SB Bit Macro       		*/

#define I2C_SR1_ADDR_POS				(1U)								/* I2C SR1 register ADDR Bit Position  		*/
#define I2C_SR1_ADDR_MSK				(0x1U << I2C_SR1_ADDR_POS)			/* I2C SR1 register ADDR Bit Mask 	   		*/
#define I2C_SR1_ADDR					(I2C_SR1_ADDR_MSK)					/* I2C SR1 register ADDR Bit Macro	   		*/

#define I2C_SR1_BTF_POS					(2U)								/* I2C SR1 register BTF Bit Position   		*/
#define I2C_SR1_BTF_MSK					(0x1U << I2C_SR1_BTF_POS)			/* I2C SR1 register BTF Bit Mask	   		*/
#define I2C_SR1_BTF						(I2C_SR1_BTF_MSK)					/* I2C SR1 register BTF Bit Macro      		*/

#define I2C_SR1_RxNE_POS				(6U)								/* I2C SR1 register RxNE Bit Position  		*/
#define I2C_SR1_RxNE_MSK				(0x1U << I2C_SR1_RxNE_POS)			/* I2C SR1 register RxNE Bit Mask	   		*/
#define I2C_SR1_RxNE					(I2C_SR1_RxNE_MSK)					/* I2C SR1 register RxNE Bit Macro	   		*/

#define I2C_SR1_TxE_POS					(7U)								/* I2C SR1 register TxE Bit Position   		*/
#define I2C_SR1_TxE_MSK					(0x1U << I2C_SR1_TxE_POS)			/* I2C SR1 register TxE Bit Mask  	  		*/
#define I2C_SR1_TxE						(I2C_SR1_TxE_MSK)					/* I2C SR1 register TxE Bit Macro      		*/

#define I2C_SR1_AF_POS					(1OU)								/* I2C SR1 register AF Bit Position    		*/
#define I2C_SR1_AF_MSK					(0x1U << I2C_SR1_AF_POS)			/* I2C SR1 register AF Bit Mask       		*/
#define I2C_SR1_AF						(I2C_SR1_AF_MSK)					/* I2C SR1 register AF Bit Macro       		*/

//SR2 Register
//(BUSY: Bus busy)
#define I2C_SR2_BUSY_POS				(1U)								/* I2C SR2 register BUSY Bit Position  		*/
#define I2C_SR2_BUSY_MSK				(0x1U << I2C_SR2_BUSY_POS)			/* I2C SR2 register BUSY Bit Mask     		*/
#define I2C_SR2_BUSY					(I2C_SR2_BUSY_MSK)					/* I2C SR2 register BUSY Bit Macro     		*/

//CCR Registers
//(CCR[11:0]: Clock control register in Fm/Sm mode (Controller mode))
//(F/S: I2C controller mode selection)
#define I2C_CCR_CCR11_POS				(0U)								/* I2C CCR register CCR[11:0] Bit Position  */
#define I2C_CCR_CCR11_MSK				(0xFFFU << I2C_CCR_CCR11_POS)		/* I2C CCR register CCR[11:0] Bit Mask	    */
#define I2C_CCR_CCR11					(I2C_CCR_CCR11_MSK)					/* I2C CCR register CCR[11:0] Bit Macro	    */

#define I2C_CCR_FS_POS					(15U)								/* I2C CCR register FS Bit Position  		*/
#define I2C_CCR_FS_MSK					(0x1U << I2C_CCR_FS_POS)			/* I2C CCR register FS Bit Mask		  		*/
#define I2C_CCR_FS						(I2C_CCR_FS_MSK)					/* I2C CCR register FS Bit Macro	  		*/

//TRISE Register
//( TRISE[5:0]: Maximum rise time in Fm/Sm mode (Controller mode))
#define I2C_TRISE_POS				(0U)									/* I2C TRISE register TRISE[5:0] Bit Position */
#define I2C_TRISE_MSK				(0x3FU << I2C_TRISE_POS)				/* I2C TRISE register TRISE[5:0] Bit Mask	  */
#define I2C_TRISE					(I2C_TRISE_MSK)							/* I2C TRISE register TRISE[5:0] Bit Macro	  */

#include "RCC.h"
#include "GPIO.h"
#include "TIM.h"
#include "ADC.h"
#include "I2C.h"
#include "MPU6500.h"

#endif /* INC_STM32F407XX_H_*/
