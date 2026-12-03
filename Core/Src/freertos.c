/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "alt_main.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for UpdateTL */
osThreadId_t UpdateTLHandle;
const osThreadAttr_t UpdateTL_attributes = {
  .name = "UpdateTL",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for DisplayTL */
osThreadId_t DisplayTLHandle;
const osThreadAttr_t DisplayTL_attributes = {
  .name = "DisplayTL",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for UpdateTF */
osThreadId_t UpdateTFHandle;
const osThreadAttr_t UpdateTF_attributes = {
  .name = "UpdateTF",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for DisplayTF */
osThreadId_t DisplayTFHandle;
const osThreadAttr_t DisplayTF_attributes = {
  .name = "DisplayTF",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for GenCarsRandomly */
osThreadId_t GenCarsRandomlyHandle;
const osThreadAttr_t GenCarsRandomly_attributes = {
  .name = "GenCarsRandomly",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for DisplayTimer */
osThreadId_t DisplayTimerHandle;
const osThreadAttr_t DisplayTimer_attributes = {
  .name = "DisplayTimer",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for myMutex01 */
osMutexId_t myMutex01Handle;
const osMutexAttr_t myMutex01_attributes = {
  .name = "myMutex01"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartUpdateTL(void *argument);
void StartDisplayTL(void *argument);
void StartUpdateTF(void *argument);
void StartDisplayTF(void *argument);
void StartGenCarsRandomly(void *argument);
void StartDisplayTimer(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void vApplicationStackOverflowHook(xTaskHandle xTask, signed char *pcTaskName);

/* USER CODE BEGIN 4 */
// Name of the task that overflowed its stack, for inspection in the debugger
const char * volatile stackOverflowTaskName = NULL;

void vApplicationStackOverflowHook(xTaskHandle xTask, signed char *pcTaskName)
{
  /* Run time stack overflow checking is performed if
  configCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2. This hook function is
  called if a stack overflow is detected. */
  (void)xTask;
  stackOverflowTaskName = (const char *)pcTaskName;
  Error_Handler();
}
/* USER CODE END 4 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of myMutex01 */
  myMutex01Handle = osMutexNew(&myMutex01_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  alt_rtos_init(myMutex01Handle);
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of UpdateTL */
  UpdateTLHandle = osThreadNew(StartUpdateTL, NULL, &UpdateTL_attributes);

  /* creation of DisplayTL */
  DisplayTLHandle = osThreadNew(StartDisplayTL, NULL, &DisplayTL_attributes);

  /* creation of UpdateTF */
  UpdateTFHandle = osThreadNew(StartUpdateTF, NULL, &UpdateTF_attributes);

  /* creation of DisplayTF */
  DisplayTFHandle = osThreadNew(StartDisplayTF, NULL, &DisplayTF_attributes);

  /* creation of GenCarsRandomly */
  GenCarsRandomlyHandle = osThreadNew(StartGenCarsRandomly, NULL, &GenCarsRandomly_attributes);

  /* creation of DisplayTimer */
  DisplayTimerHandle = osThreadNew(StartDisplayTimer, NULL, &DisplayTimer_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartUpdateTL */
/**
  * @brief  Function implementing the UpdateTL thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartUpdateTL */
void StartUpdateTL(void *argument)
{
  /* USER CODE BEGIN StartUpdateTL */
  alt_light_controller_task(); // never returns
  /* USER CODE END StartUpdateTL */
}

/* USER CODE BEGIN Header_StartDisplayTL */
/**
* @brief Function implementing the DisplayTL thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDisplayTL */
void StartDisplayTL(void *argument)
{
  /* USER CODE BEGIN StartDisplayTL */
  alt_light_display_task(); // never returns
  /* USER CODE END StartDisplayTL */
}

/* USER CODE BEGIN Header_StartUpdateTF */
/**
* @brief Function implementing the UpdateTF thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUpdateTF */
void StartUpdateTF(void *argument)
{
  /* USER CODE BEGIN StartUpdateTF */
  alt_traffic_flow_task(); // never returns
  /* USER CODE END StartUpdateTF */
}

/* USER CODE BEGIN Header_StartDisplayTF */
/**
* @brief Function implementing the DisplayTF thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDisplayTF */
void StartDisplayTF(void *argument)
{
  /* USER CODE BEGIN StartDisplayTF */
  alt_traffic_display_task(); // never returns
  /* USER CODE END StartDisplayTF */
}

/* USER CODE BEGIN Header_StartGenCarsRandomly */
/**
* @brief Function implementing the GenCarsRandomly thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartGenCarsRandomly */
void StartGenCarsRandomly(void *argument)
{
  /* USER CODE BEGIN StartGenCarsRandomly */
  alt_car_generator_task(); // never returns
  /* USER CODE END StartGenCarsRandomly */
}

/* USER CODE BEGIN Header_StartDisplayTimer */
/**
* @brief Function implementing the DisplayTimer thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDisplayTimer */
void StartDisplayTimer(void *argument)
{
  /* USER CODE BEGIN StartDisplayTimer */
  alt_timer_display_task(); // never returns
  /* USER CODE END StartDisplayTimer */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
int _write(int file, char *ptr, int len)
{
  (void)file;
  int DataIdx;

  for (DataIdx = 0; DataIdx < len; DataIdx++)
  {
    //__io_putchar(*ptr++);
	  ITM_SendChar(*ptr++);
  }
  return len;
}
/* USER CODE END Application */

