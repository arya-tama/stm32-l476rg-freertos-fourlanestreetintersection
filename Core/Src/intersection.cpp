/*
 * intersection.cpp
 */

#include "intersection.hpp"

void Intersection::setMutex(osMutexId_t mutex)
{
	mutex_ = mutex;
}

Intersection::Lights Intersection::lights() const
{
	Lock lock(mutex_);
	return lights_;
}

uint32_t Intersection::phaseDurationMs() const
{
	Lock lock(mutex_);
	return phaseDurationLocked();
}

uint32_t Intersection::phaseDurationLocked() const
{
	// While N-S is red, E-W is green, so red also lasts greenMs.
	switch (lights_.northSouth)
	{
	case LightState::Yellow:
	case LightState::RedYellow:
		return yellowMs;
	default:
		return greenMs;
	}
}

void Intersection::startCycle(uint32_t nowMs)
{
	phaseEndMs_ = nowMs + phaseDurationLocked();
}

uint32_t Intersection::phaseEnd() const
{
	Lock lock(mutex_);
	return phaseEndMs_;
}

Intersection::Countdown Intersection::countdown(uint32_t nowMs) const
{
	Lock lock(mutex_);
	// Signed difference, so it stays correct when the tick counter wraps
	int32_t phaseLeftMs = static_cast<int32_t>(phaseEndMs_ - nowMs);
	return {secondsUntilChange(lights_.northSouth, phaseLeftMs),
	        secondsUntilChange(lights_.eastWest, phaseLeftMs)};
}

uint32_t Intersection::secondsUntilChange(LightState light, int32_t phaseLeftMs)
{
	if (phaseLeftMs < 0)
	{
		phaseLeftMs = 0;
	}
	uint32_t ms = static_cast<uint32_t>(phaseLeftMs);
	// A red light first waits for the crossing green to end, then shows
	// red+yellow for yellowMs before it turns green.
	if (light == LightState::Red)
	{
		ms += yellowMs;
	}
	return (ms + 999) / 1000; // round up: 10 at the start, 1 in the last second
}

Intersection::Lights Intersection::advanceLights()
{
	Lock lock(mutex_);
	lights_.northSouth = nextState(lights_.northSouth);
	lights_.eastWest = nextState(lights_.eastWest);
	// Counted from the previous end, not from "now", so the cycle never drifts
	phaseEndMs_ += phaseDurationLocked();
	return lights_;
}

void Intersection::moveCars()
{
	Lock lock(mutex_);
	moveLaneTowardsBit0(northToSouth_, lights_.northSouth);
	moveLaneTowardsBit7(southToNorth_, lights_.northSouth);
	moveLaneTowardsBit0(westToEast_, lights_.eastWest);
	moveLaneTowardsBit7(eastToWest_, lights_.eastWest);
}

void Intersection::addCars(bool north, bool south, bool west, bool east)
{
	Lock lock(mutex_);
	if (north) northToSouth_ |= 0x80;
	if (south) southToNorth_ |= 0x01;
	if (west)  westToEast_ |= 0x80;
	if (east)  eastToWest_ |= 0x01;
}

Intersection::Frame Intersection::frame() const
{
	Lock lock(mutex_);
	Frame frame;
	for (int row = 0; row < 8; row++)
	{
		uint8_t bit = 7 - row;
		frame.rows[row] = (((northToSouth_ >> bit) & 1) << 3)
		                | (((southToNorth_ >> bit) & 1) << 4);
	}
	frame.rows[3] |= westToEast_;
	frame.rows[4] |= eastToWest_;
	return frame;
}

void Intersection::moveLaneTowardsBit0(uint8_t& lane, LightState light)
{
	if (light == LightState::Green)
	{
		lane >>= 1;
	}
	else
	{
		queueLaneTowardsBit0(lane);
	}
}

void Intersection::moveLaneTowardsBit7(uint8_t& lane, LightState light)
{
	if (light == LightState::Green)
	{
		lane <<= 1;
	}
	else
	{
		queueLaneTowardsBit7(lane);
	}
}

// Used when the light is not green. Cars that are already in the crossing or
// past it keep driving straight; cars before it stop at the stop line and
// queue up behind each other.
void Intersection::queueLaneTowardsBit0(uint8_t& lane)
{
	lane >>= 1;
	uint8_t halfRear = (lane & 0xF0) >> 4;
	uint8_t halfFront = lane & 0x0F;
	if ((halfRear & 1) != 0)
	{
		if ((halfRear & 0x0E) == 0x04)
		{
			halfRear = 0x04 | 0x02;
		}
		else
		{
			halfRear = ((halfRear & 0x0E) << 1) | 0x02;
		}
	}
	lane = (halfRear << 4) | halfFront;
}

void Intersection::queueLaneTowardsBit7(uint8_t& lane)
{
	lane <<= 1;
	uint8_t halfRear = (lane & 0xF0) >> 4;
	uint8_t halfFront = lane & 0x0F;
	if ((halfFront & 8) != 0)
	{
		if ((halfFront & 0x07) == 0x02)
		{
			halfFront = 0x04 | 0x02;
		}
		else
		{
			halfFront = 0x04 | ((halfFront & 0x07) >> 1);
		}
	}
	lane = (halfRear << 4) | halfFront;
}
