# stm32-l476rg-freertos-fourlanestreetintersection

Implementation of https://github.com/arya-tama/esp32_bare_metal_4_lane_street_intersection using STM32 Nucleo Board. 
Changes made: 
- 1x ESP32 WROVER -> 1x STM32 Nucleo-64 board with STM32L476RG MCU
- 1x Freenove 8 RGB LED Module -> 4x traffic light LED module
- 2x 74HC595 IC & 8x Resistor 220Ω & 1x 8x8 LED matrix -> 1 x 8x8 Led Matrix Module MAX7219

https://github.com/user-attachments/assets/8da77923-ed82-462e-a6e1-39859afc245d




## Countdown timer display

![Complete wiring](docs/wiring.png)

A 4-digit common-cathode 7-segment display (e.g. 5641AS / 3461AS) shows how many seconds are left for each direction: N-S on the left two digits, E-W on the right two, e.g. `10.12`. Green and yellow count down to the next change; red counts down to green.

The display is driven by a second MAX7219, daisy-chained after the LED matrix module on the same SPI bus, so it needs no extra Nucleo pins. The MAX7219 multiplexes the digits itself.

| From | To |
|---|---|
| Matrix module OUT: VCC, GND, DOUT, CS, CLK | MAX7219 V+ (19), GND (4 and 9), DIN (1), LOAD (12), CLK (13) |
| MAX7219 ISET (18) | 33 kΩ resistor to V+ (sets the segment current; no resistors on the segments) |
| MAX7219 V+ to GND | 10 µF and 100 nF capacitors, close to the chip |
| MAX7219 SEG A, B, C, D, E, F, G, DP (14, 16, 20, 23, 21, 15, 17, 22) | Display a, b, c, d, e, f, g, dp (pins 11, 7, 4, 2, 1, 10, 5, 3) |
| MAX7219 DIG0, DIG1, DIG2, DIG3 (2, 11, 6, 7) | Display digit 1, 2, 3, 4 (pins 12, 9, 8, 6) |

Display pin numbers are for a 5641AS / 3461AS (pin 1 bottom left, counter-clockwise, seen from the front); check your display's datasheet. `MAX7219_IC_NUM` in `Core/Inc/max7219_SPI.h` is the number of chips in the chain (matrix + countdown = 2).
