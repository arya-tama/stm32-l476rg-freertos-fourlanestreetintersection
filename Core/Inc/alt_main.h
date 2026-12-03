/*
 * alt_main.h
 *
 *  Created on: Feb 25, 2026
 *      Author: aryat
 *
 * C interface to the C++ application, called from the CubeMX-generated
 * main.c and freertos.c.
 */

#ifndef ALT_MAIN_H_
#define ALT_MAIN_H_

#include "cmsis_os.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* Hardware setup, called from main() after the CubeMX peripheral init and
 * before the RTOS is initialised. Don't call osXxx() functions here. */
void alt_init(void);

/* Called from MX_FREERTOS_Init() once the RTOS objects exist, before the
 * scheduler starts. */
void alt_rtos_init(osMutexId_t intersectionMutex);

/* Task bodies. Each is called from its CubeMX task function and never returns. */
void alt_light_controller_task(void);
void alt_light_display_task(void);
void alt_traffic_flow_task(void);
void alt_traffic_display_task(void);
void alt_car_generator_task(void);
void alt_timer_display_task(void);

#ifdef __cplusplus
}
#endif

#endif
