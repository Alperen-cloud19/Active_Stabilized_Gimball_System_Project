#ifndef INC_GPIO_H_
#define INC_GPIO_H_

#include "stm32f407xx.h"

/*
 * @def_group GPIO_Pins
 */

#define GPIO_PIN_0		(0x0001U)		/* 0000 0000 0000 0001 */
#define GPIO_PIN_1		(0x0002U)		/* 0000 0000 0000 0010 */
#define GPIO_PIN_2		(0x0004U)		/* 0000 0000 0000 0100 */
#define GPIO_PIN_3		(0x0008U)		/* 0000 0000 0000 1000 */
#define GPIO_PIN_4		(0x0010U)		/* 0000 0000 0001 0000 */
#define GPIO_PIN_5		(0x0020U)		/* 0000 0000 0010 0000 */
#define GPIO_PIN_6		(0x0040U)		/* 0000 0000 0100 0000 */
#define GPIO_PIN_7		(0x0080U)		/* 0000 0000 1000 0000 */
#define GPIO_PIN_8		(0x0100U)		/* 0000 0001 0000 0000 */
#define GPIO_PIN_9		(0x0200U)		/* 0000 0010 0000 0000 */
#define GPIO_PIN_10		(0x0400U)		/* 0000 0100 0000 0000 */
#define GPIO_PIN_11		(0x0800U)		/* 0000 1000 0000 0000 */
#define GPIO_PIN_12		(0x1000U)		/* 0001 0000 0000 0000 */
#define GPIO_PIN_13		(0x2000U)		/* 0010 0000 0000 0000 */
#define GPIO_PIN_14		(0x4000U)		/* 0100 0000 0000 0000 */
#define GPIO_PIN_15		(0x8000U)		/* 1000 0000 0000 0000 */
#define GPIO_PIN_ALL	(16U)			/* 1111 1111 1111 1111 */


/*
 * @def_group GPIO_Pin_Modes
 */
#define GPIO_INPUT_MODE			(0x0U)
#define GPIO_OUTPUT_MODE		(0x1U)
#define GPIO_AF_MODE			(0x2U)
#define GPIO_ANALOG_MODE		(0x3U)

//OTYPER
#define GPIO_OTYPE_PP			(0x0U)
#define GPIO_OTYPE_OD			(0x1U)

//PUPDR
#define GPIO_PUPDR_NOPULL		(0x0U)
#define GPIO_PUPDR_PULLUP		(0x1U)
#define GPIO_PUPDR_PULLDOWN		(0x2U)

//OSPEEDR
#define GPIO_OSPEED_LOW			(0x0U)
#define GPIO_OSPEED_MEDIUM		(0x1U)
#define GPIO_OSPEED_HIGH		(0x2U)
#define GPIO_OSPEED_VHIGH		(0x3U)

//AFR
#define GPIO_AF0				(0x0U)
#define GPIO_AF1				(0x1U)
#define GPIO_AF2				(0x2U)
#define GPIO_AF3				(0x3U)
#define GPIO_AF4				(0x4U)
#define GPIO_AF5				(0x5U)
#define GPIO_AF6				(0x6U)
#define GPIO_AF7				(0x7U)
#define GPIO_AF8				(0x8U)
#define GPIO_AF9				(0x9U)
#define GPIO_AF10				(0xAU)
#define GPIO_AF11				(0xBU)
#define GPIO_AF12				(0xCU)
#define GPIO_AF13				(0xDU)
#define GPIO_AF14				(0xEU)
#define GPIO_AF15				(0xFU)

/*
 * GPIO Pin State enum structure
 */
typedef enum
{
	GPIO_Pin_Reset = 0x0U,
	GPIO_Pin_Set = (!GPIO_Pin_Reset)
}GPIO_Pin_State_t;

/*
 * GPIO_Init_TypeDef_t structure
 */
typedef struct
{
	uint32_t pinNumber;				/*!> GPIO Pin Numbers 			   	@def_group GPIO_Pins 		 */
	uint32_t Mode;					/*!> GPIO Pin Modes   			   	@def_group GPIO_Pin_Modes 	 */
	uint32_t OType;					/*!> GPIO Output Modes   		   	@def_group GPIO_OType_Modes  */
	uint32_t PuPd;					/*!> GPIO Pull-up/Pull-down Modes  	@def_group GPIO_PuPd_Modes 	 */
	uint32_t Speed;					/*!> GPIO Output Speed Modes       	@def_group GPIO_OSpeed_Modes */
	uint32_t Alternate;				/*!> GPIO Alternate Function Modes  @def_group GPIO_AF_Modes 	 */
}GPIO_InitTypeDef_t;

/*
 * GPIO API Prototipes
 */
void GPIO_Init(GPIO_TypeDef_t *GPIOx, GPIO_InitTypeDef_t *GPIO_ConfigStruct);
void GPIO_WritePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber, GPIO_Pin_State_t pinState);
GPIO_Pin_State_t GPIO_ReadPin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber);
void GPIO_TogglePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber);



#endif /* INC_GPIO_H_ */
