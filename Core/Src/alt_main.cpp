/*
 * alt_main.cpp
 *
 *  Created on: Feb 25, 2026
 *      Author: aryat
 *
 * The application: hardware setup and the body of every FreeRTOS task.
 */

#include "alt_main.h"

#include <cstdio>
#include "intersection.hpp"
#include "traffic_light.hpp"
#include "rng.h"
#include "spi.h"

extern "C"
{
#include "MAX7219_GPIO.h"
#include "max7219_matrix_SPI.h"
}

namespace
{

constexpr uint32_t trafficFlowPeriodMs = 400;
constexpr uint32_t displayPeriodMs = 50;
constexpr uint32_t minCarIntervalMs = 1000;
constexpr uint32_t maxCarIntervalMs = 8000;

Intersection intersection;

uint32_t randomNumber()
{
	uint32_t value = 0;
	HAL_RNG_GenerateRandomNumber(&hrng, &value);
	return value;
}

} // namespace

extern "C" void alt_init(void)
{
	// LED matrix (MAX7219)
	MAX_init();
	MAX7219_MatrixInit(&hspi3, CS_GPIO_Port, CS_Pin);
	MAX7219_MatrixUpdate();
}

extern "C" void alt_rtos_init(osMutexId_t intersectionMutex)
{
	intersection.setMutex(intersectionMutex);
}

// Steps the lights through their cycle on a fixed time base.
extern "C" void alt_light_controller_task(void)
{
	uint32_t wakeTime = osKernelGetTickCount();
	for (;;)
	{
		// Hold the current phase for its full duration, then step.
		wakeTime += intersection.phaseDurationMs();
		osDelayUntil(wakeTime);

		Intersection::Lights lights = intersection.advanceLights();
		printf("Lights N-S = %s, E-W = %s\n", toString(lights.northSouth), toString(lights.eastWest));
	}
}

// Shows the light states on the four traffic light modules.
extern "C" void alt_light_display_task(void)
{
	const TrafficLight northToSouth({TL_NS_R_GPIO_Port, TL_NS_R_Pin}, {TL_NS_Y_GPIO_Port, TL_NS_Y_Pin}, {TL_NS_G_GPIO_Port, TL_NS_G_Pin});
	const TrafficLight southToNorth({TL_SN_R_GPIO_Port, TL_SN_R_Pin}, {TL_SN_Y_GPIO_Port, TL_SN_Y_Pin}, {TL_SN_G_GPIO_Port, TL_SN_G_Pin});
	const TrafficLight eastToWest({TL_EW_R_GPIO_Port, TL_EW_R_Pin}, {TL_EW_Y_GPIO_Port, TL_EW_Y_Pin}, {TL_EW_G_GPIO_Port, TL_EW_G_Pin});
	const TrafficLight westToEast({TL_WE_R_GPIO_Port, TL_WE_R_Pin}, {TL_WE_Y_GPIO_Port, TL_WE_Y_Pin}, {TL_WE_G_GPIO_Port, TL_WE_G_Pin});

	for (;;)
	{
		Intersection::Lights lights = intersection.lights();
		northToSouth.show(lights.northSouth);
		southToNorth.show(lights.northSouth);
		eastToWest.show(lights.eastWest);
		westToEast.show(lights.eastWest);
		osDelay(displayPeriodMs);
	}
}

// Moves the cars one cell at a time.
extern "C" void alt_traffic_flow_task(void)
{
	for (;;)
	{
		intersection.moveCars();
		osDelay(trafficFlowPeriodMs);
	}
}

// Shows the cars on the LED matrix.
extern "C" void alt_traffic_display_task(void)
{
	for (;;)
	{
		Intersection::Frame frame = intersection.frame();
		MAX7219_MatrixSetRow(0, frame.rows);
		MAX7219_MatrixUpdate();
		osDelay(displayPeriodMs);
	}
}

// Adds cars at random lane entries, at random intervals.
extern "C" void alt_car_generator_task(void)
{
	for (;;)
	{
		uint32_t lanes = randomNumber();
		intersection.addCars(lanes & 0x8, lanes & 0x4, lanes & 0x2, lanes & 0x1);

		uint32_t interval = minCarIntervalMs + randomNumber() % (maxCarIntervalMs - minCarIntervalMs);
		osDelay(interval);
	}
}
