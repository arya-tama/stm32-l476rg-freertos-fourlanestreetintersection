/*
 * traffic_light.cpp
 */

#include "traffic_light.hpp"

LightState nextState(LightState state)
{
	switch (state)
	{
	case LightState::Red:       return LightState::RedYellow;
	case LightState::RedYellow: return LightState::Green;
	case LightState::Green:     return LightState::Yellow;
	case LightState::Yellow:    return LightState::Red;
	}
	return LightState::Red;
}

const char* toString(LightState state)
{
	switch (state)
	{
	case LightState::Red:       return "Red";
	case LightState::RedYellow: return "RedYellow";
	case LightState::Green:     return "Green";
	case LightState::Yellow:    return "Yellow";
	}
	return "?";
}

TrafficLight::TrafficLight(Pin red, Pin yellow, Pin green)
	: red_(red), yellow_(yellow), green_(green)
{
}

void TrafficLight::show(LightState state) const
{
	write(red_,    state == LightState::Red || state == LightState::RedYellow);
	write(yellow_, state == LightState::RedYellow || state == LightState::Yellow);
	write(green_,  state == LightState::Green);
}

void TrafficLight::write(Pin led, bool on)
{
	HAL_GPIO_WritePin(led.port, led.pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
