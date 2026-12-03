/*
 * seven_segment.cpp
 */

#include "seven_segment.hpp"

namespace
{

const uint8_t digitPatterns[10] = {
	0x3F, // 0: a b c d e f
	0x06, // 1: b c
	0x5B, // 2: a b d e g
	0x4F, // 3: a b c d g
	0x66, // 4: b c f g
	0x6D, // 5: a c d f g
	0x7D, // 6: a c d e f g
	0x07, // 7: a b c
	0x7F, // 8: a b c d e f g
	0x6F  // 9: a b c d f g
};

void writePin(const GpioPin& pin, bool high)
{
	HAL_GPIO_WritePin(pin.port, pin.pin, high ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void formatNumber(unsigned value, uint8_t& tens, uint8_t& ones)
{
	if (value > 99)
	{
		tens = SevenSegment::minus;
		ones = SevenSegment::minus;
		return;
	}
	tens = SevenSegment::encode(value / 10);
	ones = SevenSegment::encode(value % 10);
}

} // namespace

uint8_t SevenSegment::encode(unsigned digit)
{
	return digit < 10 ? digitPatterns[digit] : minus;
}

void SevenSegment::formatPair(unsigned left, unsigned right, uint8_t (&patterns)[digitCount])
{
	formatNumber(left, patterns[0], patterns[1]);
	formatNumber(right, patterns[2], patterns[3]);
	patterns[1] |= decimalPoint;
}

SevenSegment::SevenSegment(const GpioPin (&segments)[8], const GpioPin (&digits)[digitCount], Type type)
	: type_(type)
{
	for (int i = 0; i < 8; i++)
	{
		segments_[i] = segments[i];
	}
	for (int i = 0; i < digitCount; i++)
	{
		digits_[i] = digits[i];
	}
}

void SevenSegment::setPatterns(const uint8_t (&patterns)[digitCount])
{
	for (int i = 0; i < digitCount; i++)
	{
		patterns_[i] = patterns[i];
	}
}

void SevenSegment::showNextDigit()
{
	// Switch the old digit off before changing the segments, so its pattern
	// doesn't briefly show on the next digit (ghosting).
	selectDigit(current_, false);
	current_ = (current_ + 1) % digitCount;
	writeSegments(patterns_[current_]);
	selectDigit(current_, true);
}

void SevenSegment::selectDigit(int digit, bool selected) const
{
	// Common cathode: pull the digit's common pin low to light it.
	bool high = (type_ == Type::CommonCathode) ? !selected : selected;
	writePin(digits_[digit], high);
}

void SevenSegment::writeSegments(uint8_t pattern) const
{
	for (int i = 0; i < 8; i++)
	{
		bool on = (pattern >> i) & 1;
		bool high = (type_ == Type::CommonCathode) ? on : !on;
		writePin(segments_[i], high);
	}
}
