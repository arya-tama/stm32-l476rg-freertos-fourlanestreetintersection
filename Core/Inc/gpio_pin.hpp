/*
 * gpio_pin.hpp
 *
 * One GPIO pin: its port and pin mask, as CubeMX names them in main.h
 * (e.g. {SEG_A_GPIO_Port, SEG_A_Pin}).
 */

#ifndef GPIO_PIN_HPP_
#define GPIO_PIN_HPP_

#include <cstdint>
#include "main.h"

struct GpioPin
{
	GPIO_TypeDef* port;
	uint16_t pin;
};

#endif /* GPIO_PIN_HPP_ */
