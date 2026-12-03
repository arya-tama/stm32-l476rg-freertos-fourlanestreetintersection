/*
 * seven_segment.hpp
 *
 * A bare multiplexed 4-digit 7-segment display wired directly to GPIO pins:
 * 8 segment pins (a-g and the decimal point) shared by all digits, and one
 * common pin per digit. Only one digit is lit at a time; calling
 * showNextDigit() every couple of ms makes all four appear lit.
 */

#ifndef SEVEN_SEGMENT_HPP_
#define SEVEN_SEGMENT_HPP_

#include <cstdint>
#include "gpio_pin.hpp"

class SevenSegment
{
public:
	static constexpr int digitCount = 4;

	// A pattern has one bit per segment: bit 0 = a ... bit 6 = g, bit 7 = dp.
	//      a
	//    f   b
	//      g
	//    e   c
	//      d   dp
	static constexpr uint8_t blank = 0x00;
	static constexpr uint8_t minus = 0x40;
	static constexpr uint8_t decimalPoint = 0x80;

	// Pattern for a digit 0-9, or minus for anything else.
	static uint8_t encode(unsigned digit);

	// Patterns for two 2-digit numbers side by side, e.g. 8 and 12 -> "08.12".
	// The decimal point after the second digit separates them. Numbers above
	// 99 are shown as "--".
	static void formatPair(unsigned left, unsigned right, uint8_t (&patterns)[digitCount]);

	enum class Type
	{
		CommonCathode, // segment pin high = on, digit pin low = digit selected
		CommonAnode    // segment pin low = on, digit pin high = digit selected
	};

	// segments: a, b, c, d, e, f, g, dp. digits: left to right.
	SevenSegment(const GpioPin (&segments)[8], const GpioPin (&digits)[digitCount], Type type);

	// Set what to show, left to right. Takes effect as the digits refresh.
	void setPatterns(const uint8_t (&patterns)[digitCount]);

	// Switch off the current digit and light the next one.
	void showNextDigit();

private:
	void selectDigit(int digit, bool selected) const;
	void writeSegments(uint8_t pattern) const;

	GpioPin segments_[8];
	GpioPin digits_[digitCount];
	Type type_;
	uint8_t patterns_[digitCount] = {};
	int current_ = 0;
};

#endif /* SEVEN_SEGMENT_HPP_ */
