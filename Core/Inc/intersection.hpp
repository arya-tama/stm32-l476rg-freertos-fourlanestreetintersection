/*
 * intersection.hpp
 *
 * State of the whole intersection: the light phase of each axis and the cars
 * in the four lanes. Shared between tasks; every public method takes the
 * mutex itself, so callers never have to.
 */

#ifndef INTERSECTION_HPP_
#define INTERSECTION_HPP_

#include <cstdint>
#include "cmsis_os.h"
#include "traffic_light.hpp"

class Intersection
{
public:
	// Phase timings in ms. There is no red time: an axis stays red while the
	// crossing axis is green or yellow.
	static constexpr uint32_t greenMs = 10000;
	static constexpr uint32_t yellowMs = 2000;

	struct Lights
	{
		LightState northSouth; // N->S and S->N lights
		LightState eastWest;   // E->W and W->E lights
	};

	// Seconds left on the countdown timer of each direction:
	// green and yellow count down to the next change, red counts down to green.
	struct Countdown
	{
		uint32_t northSouthSeconds;
		uint32_t eastWestSeconds;
	};

	// 8x8 LED matrix image, one byte per row
	struct Frame
	{
		uint8_t rows[8];
	};

	// Must be called before the scheduler starts.
	void setMutex(osMutexId_t mutex);

	Lights lights() const;

	// How long the current light phase lasts.
	uint32_t phaseDurationMs() const;

	// Start timing the first light phase at the given time (kernel tick in ms).
	// Must be called before the scheduler starts; it doesn't lock.
	void startCycle(uint32_t nowMs);

	// When the current light phase ends (kernel tick in ms).
	uint32_t phaseEnd() const;

	// Countdown timers at the given time (kernel tick in ms), rounded up to
	// whole seconds.
	Countdown countdown(uint32_t nowMs) const;

	// Step both axes to their next state and return the new lights. The next
	// phase end is set in the same step, so the countdown never sees new
	// lights with an old end time.
	// The axes start in opposite phases, so they can never both be green.
	Lights advanceLights();

	// Move every car one cell. When its light isn't green, a car waits at the
	// stop line, but a car already in the crossing always drives on straight.
	void moveCars();

	// Add a car at the entry of each chosen lane, if the entry is free.
	void addCars(bool north, bool south, bool west, bool east);

	// Image of all lanes for the LED matrix.
	Frame frame() const;

private:
	class Lock
	{
	public:
		explicit Lock(osMutexId_t mutex) : mutex_(mutex) { osMutexAcquire(mutex_, osWaitForever); }
		~Lock() { osMutexRelease(mutex_); }
		Lock(const Lock&) = delete;
		Lock& operator=(const Lock&) = delete;
	private:
		osMutexId_t mutex_;
	};

	uint32_t phaseDurationLocked() const;
	static uint32_t secondsUntilChange(LightState light, int32_t phaseLeftMs);

	// Lane movement. A lane is 8 cells, one bit each; bits 3 and 4 are the
	// cells inside the crossing.
	static void moveLaneTowardsBit0(uint8_t& lane, LightState light);
	static void moveLaneTowardsBit7(uint8_t& lane, LightState light);
	static void queueLaneTowardsBit0(uint8_t& lane);
	static void queueLaneTowardsBit7(uint8_t& lane);

	osMutexId_t mutex_ = nullptr;
	Lights lights_ = {LightState::Green, LightState::Red};
	uint32_t phaseEndMs_ = 0;

	// Matrix layout: the N-S axis is the 0x08 (N->S) and 0x10 (S->N) columns,
	// the E-W axis is rows 3 (W->E) and 4 (E->W).
	uint8_t northToSouth_ = 0; // enters at bit 7 (row 0), moves towards bit 0
	uint8_t southToNorth_ = 0; // enters at bit 0 (row 7), moves towards bit 7
	uint8_t westToEast_ = 0;   // enters at bit 7, moves towards bit 0
	uint8_t eastToWest_ = 0;   // enters at bit 0, moves towards bit 7
};

#endif /* INTERSECTION_HPP_ */
