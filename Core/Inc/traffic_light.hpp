/*
 * traffic_light.hpp
 *
 * Light states and one physical traffic light (three LEDs on GPIO pins).
 */

#ifndef TRAFFIC_LIGHT_HPP_
#define TRAFFIC_LIGHT_HPP_

#include <cstdint>
#include "main.h"

// The light cycle is Red -> RedYellow -> Green -> Yellow -> Red.
// RedYellow (red and yellow both on) means "about to turn green".
enum class LightState : uint8_t
{
	Red,
	RedYellow,
	Green,
	Yellow
};

LightState nextState(LightState state);
const char* toString(LightState state);

class TrafficLight
{
public:
	struct Pin
	{
		GPIO_TypeDef* port;
		uint16_t pin;
	};

	TrafficLight(Pin red, Pin yellow, Pin green);

	// Drive the three LEDs to show the given state.
	void show(LightState state) const;

private:
	static void write(Pin led, bool on);

	Pin red_;
	Pin yellow_;
	Pin green_;
};

#endif /* TRAFFIC_LIGHT_HPP_ */
