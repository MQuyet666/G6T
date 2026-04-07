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
#include "stm32f1xx_hal.h"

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

/* USER CODE BEGIN EFP */
void Main_FameSetRgb(GPIO_PinState state);
void Main_FameSetButtonDetector(GPIO_PinState state);
void Main_FameSetPowerDetector(GPIO_PinState state);
void Main_FameSetSetCalib(GPIO_PinState state);
void Main_FameSetWdi(GPIO_PinState state);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Button_deteter_Pin GPIO_PIN_5
#define Button_deteter_GPIO_Port GPIOB
#define Set_Calib_Pin GPIO_PIN_10
#define Set_Calib_GPIO_Port GPIOA
#define WDI_Pin GPIO_PIN_11
#define WDI_GPIO_Port GPIOA
#define Power_detecter_Pin GPIO_PIN_9
#define Power_detecter_GPIO_Port GPIOA
#define Senser_Pin GPIO_PIN_1
#define Senser_GPIO_Port GPIOA
#define Xanh_Pin GPIO_PIN_0
#define Xanh_GPIO_Port GPIOB
#define Do_Pin GPIO_PIN_1
#define Do_GPIO_Port GPIOB
#define Vang_Pin GPIO_PIN_10
#define Vang_GPIO_Port GPIOB
#define Button_test_Pin GPIO_PIN_15
#define Button_test_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
