/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f3xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define ENCODER_TIMER htim2
#define TRIG_1_TIMER htim1
#define TRIG_2_TIMER htim16

#define SFT_SW_Pin GPIO_PIN_14
#define SFT_SW_GPIO_Port GPIOC
#define RET_SW_Pin GPIO_PIN_15
#define RET_SW_GPIO_Port GPIOC
#define ENC_A_Pin GPIO_PIN_0
#define ENC_A_GPIO_Port GPIOA
#define ENC_B_Pin GPIO_PIN_1
#define ENC_B_GPIO_Port GPIOA
#define BLOCK_1_Pin GPIO_PIN_2
#define BLOCK_1_GPIO_Port GPIOA
#define BLOCK_2_Pin GPIO_PIN_3
#define BLOCK_2_GPIO_Port GPIOA
#define CUTTER_Pin GPIO_PIN_4
#define CUTTER_GPIO_Port GPIOA
#define CUTTER_EXTI_IRQn EXTI4_IRQn
#define ENT_SW_Pin GPIO_PIN_5
#define ENT_SW_GPIO_Port GPIOA
#define TRIGGER_2_Pin GPIO_PIN_6
#define TRIGGER_2_GPIO_Port GPIOA
#define INC_SW_Pin GPIO_PIN_7
#define INC_SW_GPIO_Port GPIOA
#define SS_A2_Pin GPIO_PIN_0
#define SS_A2_GPIO_Port GPIOB
#define SS_A3_Pin GPIO_PIN_1
#define SS_A3_GPIO_Port GPIOB
#define SS_A0_Pin GPIO_PIN_10
#define SS_A0_GPIO_Port GPIOB
#define SS_A1_Pin GPIO_PIN_11
#define SS_A1_GPIO_Port GPIOB
#define TRIGGER_1_Pin GPIO_PIN_8
#define TRIGGER_1_GPIO_Port GPIOA
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
