/*
 * seven_segment.hpp
 *
 * Digit patterns for a 4-digit 7-segment display driven by a MAX7219 in
 * no-decode mode. The MAX7219 does the multiplexing; the firmware only
 * writes one pattern byte per digit.
 */

#ifndef SEVEN_SEGMENT_HPP_
#define SEVEN_SEGMENT_HPP_

#include <cstdint>

namespace SevenSegment
{

constexpr int digitCount = 4;

// MAX7219 no-decode bit order: bit 7 = dp, 6 = a, 5 = b, 4 = c, 3 = d,
// 2 = e, 1 = f, 0 = g.
//      a
//    f   b
//      g
//    e   c
//      d   dp
constexpr uint8_t blank = 0x00;
constexpr uint8_t minus = 0x01;
constexpr uint8_t decimalPoint = 0x80;

// Pattern for a digit 0-9, or minus for anything else.
uint8_t encode(unsigned digit);

// Patterns for two 2-digit numbers side by side, e.g. 8 and 12 -> "08.12".
// The decimal point after the second digit separates them. Numbers above
// 99 are shown as "--".
void formatPair(unsigned left, unsigned right, uint8_t (&patterns)[digitCount]);

} // namespace SevenSegment

#endif /* SEVEN_SEGMENT_HPP_ */
