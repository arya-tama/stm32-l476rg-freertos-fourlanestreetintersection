/*
 * Host-side tests for Intersection and SevenSegment. Build and run with: make -C Tests
 *
 * Matrix pictures: '#' is a car, north is at the top, west on the left
 * (bit 7 of each row is the left-most cell).
 */

#include <cstdio>
#include <string>
#include "intersection.hpp"
#include "seven_segment.hpp"

// Stub HAL: remember the level of every pin written
extern "C" void HAL_GPIO_WritePin(GPIO_TypeDef* port, uint16_t pin, GPIO_PinState state)
{
	if (state == GPIO_PIN_SET)
	{
		port->level |= pin;
	}
	else
	{
		port->level &= ~static_cast<uint32_t>(pin);
	}
}

namespace
{

int failures = 0;
int mutexHeld = 0;

void check(bool ok, const std::string& what)
{
	if (!ok)
	{
		std::printf("  FAIL: %s\n", what.c_str());
		failures++;
	}
}

std::string toPicture(const Intersection::Frame& frame)
{
	std::string picture;
	for (int row = 0; row < 8; row++)
	{
		for (int bit = 7; bit >= 0; bit--)
		{
			picture += ((frame.rows[row] >> bit) & 1) ? '#' : '.';
		}
		picture += '\n';
	}
	return picture;
}

void expectFrame(const Intersection& intersection, const char* const (&rows)[8], const std::string& when)
{
	std::string expected;
	for (const char* row : rows)
	{
		expected += row;
		expected += '\n';
	}
	std::string actual = toPicture(intersection.frame());
	check(actual == expected, when + ": frame differs\n  expected:\n" + expected + "  actual:\n" + actual);
}

void moveCars(Intersection& intersection, int times)
{
	for (int i = 0; i < times; i++)
	{
		intersection.moveCars();
	}
}

Intersection makeIntersection()
{
	Intersection intersection;
	intersection.setMutex(&mutexHeld);
	return intersection;
}

// The crossing quirk: a car still in the crossing when its light turns red
// must carry on straight, not turn into the crossing lane or vanish.
// Yellow is shortened to one car move to force the situation.
void carInCrossingGoesStraight()
{
	Intersection x = makeIntersection(); // N-S green, E-W red
	x.addCars(true, false, true, false); // one car from the north, one from the west
	moveCars(x, 3);
	expectFrame(x, {
		"........",
		"........",
		"........",
		"..#.#...", // north car reaches the crossing, west car waits at its stop line
		"........",
		"........",
		"........",
		"........"}, "north car reaches the crossing");

	x.advanceLights(); // N-S yellow, E-W red+yellow
	x.moveCars();
	expectFrame(x, {
		"........",
		"........",
		"........",
		"..#.....",
		"....#...", // north car still in the crossing
		"........",
		"........",
		"........"}, "yellow, north car still in the crossing");

	x.advanceLights(); // N-S red, E-W green
	x.moveCars();
	expectFrame(x, {
		"........",
		"........",
		"........",
		"...#....", // west car drives into the crossing
		"........",
		"....#...", // north car carries on south
		"........",
		"........"}, "lights change");

	moveCars(x, 2);
	expectFrame(x, {
		"........",
		"........",
		"........",
		".....#..",
		"........",
		"........",
		"........",
		"....#..."}, "north car leaves to the south");
}

// Cars stop at the stop line on red and queue behind each other, then drive on green.
void redLightQueuesCars()
{
	Intersection x = makeIntersection(); // E-W red
	x.addCars(false, false, true, false);
	moveCars(x, 2);
	x.addCars(false, false, true, false);
	moveCars(x, 5);
	expectFrame(x, {
		"........",
		"........",
		"........",
		".##.....", // two west cars queued at the stop line
		"........",
		"........",
		"........",
		"........"}, "two cars queued at red");

	x.advanceLights(); // E-W red+yellow: still waiting
	x.moveCars();
	expectFrame(x, {
		"........",
		"........",
		"........",
		".##.....",
		"........",
		"........",
		"........",
		"........"}, "still queued at red+yellow");

	x.advanceLights(); // E-W green
	x.moveCars();
	expectFrame(x, {
		"........",
		"........",
		"........",
		"..##....",
		"........",
		"........",
		"........",
		"........"}, "queue drives off on green");
}

// The lights follow Red -> RedYellow -> Green -> Yellow and both axes are
// never green at the same time.
void lightsNeverBothGreen()
{
	Intersection x = makeIntersection();
	const LightState expectedNorthSouth[] = {LightState::Yellow, LightState::Red, LightState::RedYellow, LightState::Green};
	for (int i = 0; i < 40; i++)
	{
		Intersection::Lights lights = x.advanceLights();
		check(lights.northSouth == expectedNorthSouth[i % 4],
		      std::string("N-S step ") + std::to_string(i) + " is " + toString(lights.northSouth));
		check(!(lights.northSouth == LightState::Green && lights.eastWest == LightState::Green),
		      std::string("both green at step ") + std::to_string(i));
	}
}

// Phase lengths: green 10 s, yellow and red+yellow 2 s.
void phaseDurations()
{
	Intersection x = makeIntersection(); // N-S green
	check(x.phaseDurationMs() == Intersection::greenMs, "N-S green phase");
	x.advanceLights();
	check(x.phaseDurationMs() == Intersection::yellowMs, "N-S yellow phase");
	x.advanceLights();
	check(x.phaseDurationMs() == Intersection::greenMs, "N-S red (E-W green) phase");
	x.advanceLights();
	check(x.phaseDurationMs() == Intersection::yellowMs, "N-S red+yellow phase");
}

// Countdown per direction through one full cycle: green and yellow count down
// to the next change, red counts down to green.
void countdownThroughCycle()
{
	Intersection x = makeIntersection();
	x.startCycle(0); // N-S green, E-W red; phase ends at 10 s

	auto expectCountdown = [&](uint32_t nowMs, uint32_t ns, uint32_t ew, const char* when) {
		Intersection::Countdown c = x.countdown(nowMs);
		check(c.northSouthSeconds == ns && c.eastWestSeconds == ew,
		      std::string(when) + ": expected " + std::to_string(ns) + "." + std::to_string(ew) +
		      ", got " + std::to_string(c.northSouthSeconds) + "." + std::to_string(c.eastWestSeconds));
	};

	expectCountdown(0, 10, 12, "start: N-S 10 s of green, E-W waits 12 s");
	expectCountdown(9001, 1, 3, "last second of N-S green");
	check(x.phaseEnd() == 10000, "first phase ends at 10 s");

	x.advanceLights(); // N-S yellow, E-W red+yellow
	check(x.phaseEnd() == 12000, "yellow phase ends at 12 s");
	expectCountdown(10000, 2, 2, "yellow: N-S turns red, E-W turns green in 2 s");

	x.advanceLights(); // N-S red, E-W green
	check(x.phaseEnd() == 22000, "E-W green phase ends at 22 s");
	expectCountdown(12000, 12, 10, "E-W green: N-S waits 12 s");

	x.advanceLights(); // N-S red+yellow, E-W yellow
	expectCountdown(22000, 2, 2, "E-W yellow");

	x.advanceLights(); // back to N-S green
	check(x.phaseEnd() == 34000, "full cycle is 24 s, no drift");
	expectCountdown(24000, 10, 12, "next cycle");
}

// The tick counter wraps after ~49 days; the countdown must not jump.
void countdownAcrossTickWrap()
{
	Intersection x = makeIntersection();
	x.startCycle(0xFFFFF000u); // phase ends 10 s later, after the wrap
	Intersection::Countdown c = x.countdown(0xFFFFF000u + 5000u);
	check(c.northSouthSeconds == 5 && c.eastWestSeconds == 7, "countdown across the tick wrap");
}

// Numbers to segment patterns, e.g. 8 and 12 -> "08.12".
void formatTwoNumbers()
{
	uint8_t patterns[SevenSegment::digitCount];
	SevenSegment::formatPair(8, 12, patterns);
	check(patterns[0] == 0x3F && patterns[1] == (0x7F | SevenSegment::decimalPoint) &&
	      patterns[2] == 0x06 && patterns[3] == 0x5B, "8 and 12 show as 08.12");

	SevenSegment::formatPair(100, 5, patterns);
	check(patterns[0] == SevenSegment::minus && patterns[1] == (SevenSegment::minus | SevenSegment::decimalPoint) &&
	      patterns[2] == 0x3F && patterns[3] == 0x6D, "too big shows as --, 5 as 05");
}

// Multiplexing on a common-cathode display: after each step exactly one digit
// pin is low (selected), and the segment pins are high for that digit's lit
// segments.
void multiplexCommonCathode()
{
	GPIO_TypeDef segmentPort = {0};
	GPIO_TypeDef digitPort = {0xF}; // digit pins start high = off, as set up in gpio.c
	SevenSegment display(
		{{&segmentPort, 1 << 0}, {&segmentPort, 1 << 1}, {&segmentPort, 1 << 2}, {&segmentPort, 1 << 3},
		 {&segmentPort, 1 << 4}, {&segmentPort, 1 << 5}, {&segmentPort, 1 << 6}, {&segmentPort, 1 << 7}},
		{{&digitPort, 1 << 0}, {&digitPort, 1 << 1}, {&digitPort, 1 << 2}, {&digitPort, 1 << 3}},
		SevenSegment::Type::CommonCathode);

	uint8_t patterns[SevenSegment::digitCount];
	SevenSegment::formatPair(8, 12, patterns);
	display.setPatterns(patterns);

	bool seen[SevenSegment::digitCount] = {};
	for (int step = 0; step < 8; step++)
	{
		display.showNextDigit();
		int selected = -1;
		int selectedCount = 0;
		for (int d = 0; d < SevenSegment::digitCount; d++)
		{
			if (((digitPort.level >> d) & 1) == 0)
			{
				selected = d;
				selectedCount++;
			}
		}
		check(selectedCount == 1, "exactly one digit selected at step " + std::to_string(step));
		if (selectedCount == 1)
		{
			seen[selected] = true;
			check(segmentPort.level == patterns[selected],
			      "segments of digit " + std::to_string(selected) + " at step " + std::to_string(step));
		}
	}
	check(seen[0] && seen[1] && seen[2] && seen[3], "all four digits get lit");
}

void run(const char* name, void (*test)())
{
	int before = failures;
	test();
	check(mutexHeld == 0, std::string(name) + ": mutex still held");
	std::printf("%s %s\n", failures == before ? "PASS" : "FAIL", name);
}

} // namespace

int main()
{
	run("carInCrossingGoesStraight", carInCrossingGoesStraight);
	run("redLightQueuesCars", redLightQueuesCars);
	run("lightsNeverBothGreen", lightsNeverBothGreen);
	run("phaseDurations", phaseDurations);
	run("countdownThroughCycle", countdownThroughCycle);
	run("countdownAcrossTickWrap", countdownAcrossTickWrap);
	run("formatTwoNumbers", formatTwoNumbers);
	run("multiplexCommonCathode", multiplexCommonCathode);

	std::printf(failures == 0 ? "All tests passed\n" : "%d check(s) failed\n", failures);
	return failures == 0 ? 0 : 1;
}
