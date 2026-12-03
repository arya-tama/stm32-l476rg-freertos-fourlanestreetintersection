/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, TL_SN_G_Pin|TL_SN_Y_Pin|SEG_G_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, DIG_3_Pin|DIG_4_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, TL_WE_R_Pin|TL_WE_Y_Pin|TL_WE_G_Pin|TL_NS_G_Pin
                          |TL_NS_Y_Pin|TL_NS_R_Pin|SEG_E_Pin|SEG_F_Pin
                          |SEG_A_Pin|CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, TL_SN_R_Pin|SEG_D_Pin|TL_EW_R_Pin|TL_EW_Y_Pin
                          |TL_EW_G_Pin|SEG_C_Pin|SEG_B_Pin|SEG_DP_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, DIG_2_Pin|DIG_1_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : TL_SN_G_Pin TL_SN_Y_Pin DIG_3_Pin SEG_G_Pin
                           DIG_4_Pin */
  GPIO_InitStruct.Pin = TL_SN_G_Pin|TL_SN_Y_Pin|DIG_3_Pin|SEG_G_Pin
                          |DIG_4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : TL_WE_R_Pin TL_WE_Y_Pin TL_WE_G_Pin TL_NS_G_Pin
                           TL_NS_Y_Pin TL_NS_R_Pin SEG_E_Pin SEG_F_Pin
                           SEG_A_Pin CS_Pin */
  GPIO_InitStruct.Pin = TL_WE_R_Pin|TL_WE_Y_Pin|TL_WE_G_Pin|TL_NS_G_Pin
                          |TL_NS_Y_Pin|TL_NS_R_Pin|SEG_E_Pin|SEG_F_Pin
                          |SEG_A_Pin|CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : TL_SN_R_Pin SEG_D_Pin TL_EW_R_Pin TL_EW_Y_Pin
                           TL_EW_G_Pin SEG_C_Pin SEG_B_Pin SEG_DP_Pin
                           DIG_2_Pin DIG_1_Pin */
  GPIO_InitStruct.Pin = TL_SN_R_Pin|SEG_D_Pin|TL_EW_R_Pin|TL_EW_Y_Pin
                          |TL_EW_G_Pin|SEG_C_Pin|SEG_B_Pin|SEG_DP_Pin
                          |DIG_2_Pin|DIG_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
