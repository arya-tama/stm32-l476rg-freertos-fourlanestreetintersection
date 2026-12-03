/*
 * Host-side stand-in for the STM32 HAL, just enough for the application code.
 * HAL_GPIO_WritePin is implemented by the test, so it can record pin levels.
 */
#ifndef STUB_STM32L4XX_HAL_H
#define STUB_STM32L4XX_HAL_H

#include <stdint.h>

typedef struct { uint32_t level; } GPIO_TypeDef;  /* one bit per pin */
typedef enum { GPIO_PIN_RESET = 0, GPIO_PIN_SET } GPIO_PinState;

void HAL_GPIO_WritePin(GPIO_TypeDef* port, uint16_t pin, GPIO_PinState state);

#endif
