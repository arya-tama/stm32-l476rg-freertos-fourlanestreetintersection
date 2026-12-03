# stm32-l476rg-freertos-fourlanestreetintersection

Implementation of https://github.com/arya-tama/esp32_bare_metal_4_lane_street_intersection using STM32 Nucleo Board. 
Changes made: 
- 1x ESP32 WROVER -> 1x STM32 Nucleo-64 board with STM32L476RG MCU
- 1x Freenove 8 RGB LED Module -> 4x traffic light LED module
- 2x 74HC595 IC & 8x Resistor 220Ω & 1x 8x8 LED matrix -> 1 x 8x8 Led Matrix Module MAX7219

https://github.com/user-attachments/assets/8da77923-ed82-462e-a6e1-39859afc245d




## Countdown timer display

A bare 4-digit common-cathode 7-segment display (e.g. 5641AS / 3461AS) shows how many seconds are left for each direction: N-S on the left two digits, E-W on the right two, e.g. `10.12`. Green and yellow count down to the next change; red counts down to green.

Each segment pin goes through a 1 kΩ resistor (not less: one digit pin carries the current of up to 8 segments). The digit pins connect directly.

| Display pin | Nucleo pin | Header |
|---|---|---|
| a | PA10 | D2 |
| b | PB5 | D4 |
| c | PB4 | D5 |
| d | PB10 | D6 |
| e | PA8 | D7 |
| f | PA9 | D8 |
| g | PC7 | D9 |
| dp | PB6 | D10 |
| Digit 1 (left) | PB9 | D14 |
| Digit 2 | PB8 | D15 |
| Digit 3 | PC6 | CN10 pin 4 |
| Digit 4 (right) | PC8 | CN10 pin 2 |

On a 5641AS / 3461AS the pins are numbered counter-clockwise from bottom left, looking at the front: 1 e, 2 d, 3 dp, 4 c, 5 g, 6 digit 4, 7 b, 8 digit 3, 9 digit 2, 10 f, 11 a, 12 digit 1. Check your display's datasheet.

For a common-anode display, change `SevenSegment::Type::CommonCathode` to `CommonAnode` in `Core/Src/alt_main.cpp`.
