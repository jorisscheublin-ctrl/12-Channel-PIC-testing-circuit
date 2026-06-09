/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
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
#include "stm32f4xx_hal.h"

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);
void USB_CDC_RxHandler(uint8_t*, uint32_t);
/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define CS_12_Pin GPIO_PIN_0
#define CS_12_GPIO_Port GPIOC
#define CS_11_Pin GPIO_PIN_1
#define CS_11_GPIO_Port GPIOC
#define CS_10_Pin GPIO_PIN_2
#define CS_10_GPIO_Port GPIOC
#define CS_9_Pin GPIO_PIN_3
#define CS_9_GPIO_Port GPIOC
#define SW_9_Pin GPIO_PIN_0
#define SW_9_GPIO_Port GPIOA
#define SW_10_Pin GPIO_PIN_1
#define SW_10_GPIO_Port GPIOA
#define SW_11_Pin GPIO_PIN_2
#define SW_11_GPIO_Port GPIOA
#define SW_12_Pin GPIO_PIN_3
#define SW_12_GPIO_Port GPIOA
#define CS_8_Pin GPIO_PIN_4
#define CS_8_GPIO_Port GPIOC
#define CS_7_Pin GPIO_PIN_5
#define CS_7_GPIO_Port GPIOC
#define CS_6_Pin GPIO_PIN_0
#define CS_6_GPIO_Port GPIOB
#define CS_5_Pin GPIO_PIN_1
#define CS_5_GPIO_Port GPIOB
#define SW_5_Pin GPIO_PIN_10
#define SW_5_GPIO_Port GPIOB
#define SW_6_Pin GPIO_PIN_12
#define SW_6_GPIO_Port GPIOB
#define SW_7_Pin GPIO_PIN_13
#define SW_7_GPIO_Port GPIOB
#define SW_8_Pin GPIO_PIN_14
#define SW_8_GPIO_Port GPIOB
#define SW_1_Pin GPIO_PIN_15
#define SW_1_GPIO_Port GPIOB
#define SW_2_Pin GPIO_PIN_6
#define SW_2_GPIO_Port GPIOC
#define SW_3_Pin GPIO_PIN_7
#define SW_3_GPIO_Port GPIOC
#define SW_4_Pin GPIO_PIN_8
#define SW_4_GPIO_Port GPIOC
#define CS_4_Pin GPIO_PIN_9
#define CS_4_GPIO_Port GPIOC
#define CS_3_Pin GPIO_PIN_8
#define CS_3_GPIO_Port GPIOA
#define CS_2_Pin GPIO_PIN_9
#define CS_2_GPIO_Port GPIOA
#define CS_1_Pin GPIO_PIN_10
#define CS_1_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
