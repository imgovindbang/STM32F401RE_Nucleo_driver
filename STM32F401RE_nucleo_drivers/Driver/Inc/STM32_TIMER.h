#ifndef INC_STM32_TIMER_H_
#define INC_STM32_TIMER_H_

#ifndef INC_STM32F401RE_TIMER_DRIVER_H_
#define INC_STM32F401RE_TIMER_DRIVER_H_

#include "STM32_driver.h"

typedef struct
{
	uint32_t Prescaler;
	uint32_t CounterMode;
	uint32_t Period;
	uint32_t ClockDivision;
}TIMx_Config;

typedef enum
{
	TIM1,
	TIM2,
	TIM3,
	TIM4,
	TIM5,
	TIM9,
	TIM10,
	TIM11
}TIMx;

//ARPE: Auto-reload preload enable
enum
{
	Not_buffered,
	buffered
};


//CMS: Center-aligned mode selection
enum
{
	Edge_aligned_mode,
	Center_aligned_mode_1,
	Center_aligned_mode_2,
	Center_aligned_mode_3
};

//TIMx_CR1 for Timer 2, 3, 4, 5
enum
{
	TIM_CR1_CEN,
	TIM_CR1_UDIS,
	TIM_CR1_URS,
	TIM_CR1_OPM,
	TIM_CR1_DIR,
	TIM_CR1_CMS,
	TIM_CR1_ARPE = 7,
	TIM_CR1_CKD,
	TIM_CR1_RESERVED = 10
};

//counter enable/disable
enum
{
	COUNTER_ENABLE,
	COUNTER_DISABLE
};


//counter mode
enum
{
	//Direction
	UPCOUNTER,					/*< Counter used as upcounter >*/
	DOWNCOUNTER					/*< Counter used as downcounter >*/
};


typedef union
{
	TIMER2_3_4_5_Register *pTIM2_3_4_5_Reg;

	TIMER9_Register *pTIM9_Reg;

	TIMER10_11_Register *pTIM10_11_Reg;

	TIMER1_Register *pTIM1_Reg;
}TIMx_reg;

typedef struct
{
	TIMx Instance;
	TIMx_reg TIMx_Reg;
	TIMx_Config TIM_Config;
}TIMx_Handle;


/*******************************************************************************************************************************************************
 * 																API for Timer drivers
 *******************************************************************************************************************************************************/


/* TIMER peripheral clock enable */

void TIM_PClkEnable(TIMx Instance_select);
void TIM_PClkDisable(TIMx Instance_select);

/* TIMER Initialization and De-initialization*/

void TIM_Basic_Init(TIMx_Handle *pHandle);
void TIM_DeInit(TIMx Instance_select);







#endif /* INC_STM32F401RE_TIMER_DRIVER_H_ */


#endif /* INC_STM32_TIMER_H_ */
