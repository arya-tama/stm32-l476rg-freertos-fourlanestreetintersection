/*
 * Host-side stand-in for the STM32 HAL, just enough for traffic_light.cpp.
 */
#ifndef STUB_STM32L4XX_HAL_H
#define STUB_STM32L4XX_HAL_H

#include <stdint.h>

typedef struct { uint32_t unused; } GPIO_TypeDef;
typedef enum { GPIO_PIN_RESET = 0, GPIO_PIN_SET } GPIO_PinState;

static inline void HAL_GPIO_WritePin(GPIO_TypeDef* port, uint16_t pin, GPIO_PinState state)
{
	(void)port; (void)pin; (void)state;
}

#endif
