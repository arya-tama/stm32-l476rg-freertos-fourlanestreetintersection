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

Intersection::Lights Intersection::advanceLights()
{
	Lock lock(mutex_);
	lights_.northSouth = nextState(lights_.northSouth);
	lights_.eastWest = nextState(lights_.eastWest);
	return lights_;
}

void Intersection::moveCars()
{
	Lock lock(mutex_);
	shareCrossingCells();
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

// The 4 cells in the middle of the matrix belong to two lanes each: a car in
// one of them is seen by both lanes that cross there. This matches the
// original version, where the matrix image itself was the state. A side
// effect is that a car still in the crossing when the lights change can
// continue in the crossing lane, i.e. it looks like it turned.
void Intersection::shareCrossingCells()
{
	//               matrix cell     N->S bit  S->N bit  W->E bit  E->W bit
	//   row 3, column 0x08              4         -         3         -
	//   row 3, column 0x10              -         4         4         -
	//   row 4, column 0x08              3         -         -         3
	//   row 4, column 0x10              -         3         -         4
	const uint8_t ns = northToSouth_, sn = southToNorth_, we = westToEast_, ew = eastToWest_;
	northToSouth_ = ns | (((we >> 3) & 1) << 4) | (((ew >> 3) & 1) << 3);
	southToNorth_ = sn | (((we >> 4) & 1) << 4) | (((ew >> 4) & 1) << 3);
	westToEast_   = we | (((ns >> 4) & 1) << 3) | (((sn >> 4) & 1) << 4);
	eastToWest_   = ew | (((ns >> 3) & 1) << 3) | (((sn >> 3) & 1) << 4);
}

void Intersection::moveLaneTowardsBit0(uint8_t& lane, LightState light)
{
	switch (light)
	{
	case LightState::Green:
		lane >>= 1;
		break;
	case LightState::Yellow:
		queueLaneTowardsBit0(lane);
		break;
	default: // Red, RedYellow: clear the crossing, then queue
		lane &= 0xE7;
		queueLaneTowardsBit0(lane);
		break;
	}
}

void Intersection::moveLaneTowardsBit7(uint8_t& lane, LightState light)
{
	switch (light)
	{
	case LightState::Green:
		lane <<= 1;
		break;
	case LightState::Yellow:
		queueLaneTowardsBit7(lane);
		break;
	default: // Red, RedYellow: clear the crossing, then queue
		lane &= 0xE7;
		queueLaneTowardsBit7(lane);
		break;
	}
}

// Cars past the crossing keep driving; cars before it stop at the stop line
// and queue up behind each other.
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
