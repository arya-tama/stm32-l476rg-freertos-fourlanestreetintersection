/*
 * seven_segment.cpp
 */

#include "seven_segment.hpp"

namespace SevenSegment
{

namespace
{

const uint8_t digitPatterns[10] = {
	0x7E, // 0: a b c d e f
	0x30, // 1: b c
	0x6D, // 2: a b d e g
	0x79, // 3: a b c d g
	0x33, // 4: b c f g
	0x5B, // 5: a c d f g
	0x5F, // 6: a c d e f g
	0x70, // 7: a b c
	0x7F, // 8: a b c d e f g
	0x7B  // 9: a b c d f g
};

void formatNumber(unsigned value, uint8_t& tens, uint8_t& ones)
{
	if (value > 99)
	{
		tens = minus;
		ones = minus;
		return;
	}
	tens = encode(value / 10);
	ones = encode(value % 10);
}

} // namespace

uint8_t encode(unsigned digit)
{
	return digit < 10 ? digitPatterns[digit] : minus;
}

void formatPair(unsigned left, unsigned right, uint8_t (&patterns)[digitCount])
{
	formatNumber(left, patterns[0], patterns[1]);
	formatNumber(right, patterns[2], patterns[3]);
	patterns[1] |= decimalPoint;
}

} // namespace SevenSegment
