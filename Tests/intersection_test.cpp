/*
 * Host-side tests for Intersection. Build and run with: make -C Tests
 *
 * Matrix pictures: '#' is a car, north is at the top, west on the left
 * (bit 7 of each row is the left-most cell).
 */

#include <cstdio>
#include <string>
#include "intersection.hpp"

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

	std::printf(failures == 0 ? "All tests passed\n" : "%d check(s) failed\n", failures);
	return failures == 0 ? 0 : 1;
}
