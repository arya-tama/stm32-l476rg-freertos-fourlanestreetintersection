/*
 * alt_main.h
 *
 *  Created on: Feb 25, 2026
 *      Author: aryat
 */

#ifndef ALT_MAIN_H_
#define ALT_MAIN_H_

#ifdef __cplusplus
extern "C"
{
#endif

/* C++ initialisation, called from main() before the RTOS is initialised.
 * Returns; the CubeMX-generated code then initialises and starts the
 * scheduler. Create RTOS objects in freertos.c (USER CODE RTOS_THREADS),
 * not here. */
void alt_init(void);

#ifdef __cplusplus
}
#endif

#endif
