#include "stm32f401re.h"

// static void upcounting(void)
// {

// }

/* TIMER peripheral clock enable */

void TIM_PClkEnable(TIMx Instance_select)
{
	switch(Instance_select)
	{
	case TIM1:
		TIM1_PCLK_EN();
	break;

	case TIM2:
		TIM2_PCLK_EN();
	break;

	case TIM3:
		TIM3_PCLK_EN();
	break;

	case TIM4:
		TIM4_PCLK_EN();
	break;

	case TIM5:
		TIM5_PCLK_EN();
	break;

	case TIM9:
		TIM9_PCLK_EN();
	break;

	case TIM10:
		TIM10_PCLK_EN();
	break;

	case TIM11:
		TIM11_PCLK_EN();
	break;

	default :
		return;
	}
}

void TIM_PClkDisable(TIMx Instance_select)
{
	switch(Instance_select)
	{
	case TIM1:
		TIM1_PCLK_DI();
	break;

	case TIM2:
		TIM2_PCLK_DI();
	break;

	case TIM3:
		TIM3_PCLK_DI();
	break;

	case TIM4:
		TIM4_PCLK_DI();
	break;

	case TIM5:
		TIM5_PCLK_DI();
	break;

	case TIM9:
		TIM9_PCLK_DI();
	break;

	case TIM10:
		TIM10_PCLK_DI();
	break;

	case TIM11:
		TIM11_PCLK_DI();
	break;

	default :
		return;
	}
}



/* TIMER Initialization and De-initialization*/

void TIM_Basic_Init(TIMx_Handle *pHandle)
{
//	1. Enable peripheral clock for the selected timer
	TIM_PClkEnable(pHandle->Instance);

//	2. Check for the instance to know which timer

	if((pHandle -> Instance == TIM2) || (pHandle -> Instance == TIM3) || (pHandle -> Instance == TIM4) || (pHandle -> Instance == TIM5))
	{
		//configure Prescaler PSC
		pHandle -> TIMx_Reg.pTIM2_3_4_5_Reg->PSC = pHandle -> TIM_Config.Prescaler;

		//configure ARR
		pHandle -> TIMx_Reg.pTIM2_3_4_5_Reg->ARR = pHandle -> TIM_Config.Period;

		//Choose the counting mode (Upcounting or Downcounting)
		if(pHandle->TIM_Config.CounterMode == UPCOUNTER)
		{
			pHandle -> TIMx_Reg.pTIM2_3_4_5_Reg -> CR1 &= ~(1 << TIM_CR1_DIR);
		}else
		{
			pHandle -> TIMx_Reg.pTIM2_3_4_5_Reg -> CR1 |= (1 << TIM_CR1_DIR);
		}

		//
	}

}


void TIM_DeInit(TIMx Instance_select)
{
	switch(Instance_select)
	{
	case TIM1:
		TIM1_RCC_RESET();
	break;

	case TIM2:
		TIM2_RCC_RESET();
	break;

	case TIM3:
		TIM3_RCC_RESET();
	break;

	case TIM4:
		TIM4_RCC_RESET();
	break;

	case TIM5:
		TIM5_RCC_RESET();
	break;

	case TIM9:
		TIM9_RCC_RESET();
	break;

	case TIM10:
		TIM10_RCC_RESET();
	break;

	case TIM11:
		TIM11_RCC_RESET();
	break;

	default :
		return;
	}
}

