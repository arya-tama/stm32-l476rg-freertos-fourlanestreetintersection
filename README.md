# stm32-l476rg-freertos-fourlanestreetintersection

Implementation of https://github.com/arya-tama/esp32_bare_metal_4_lane_street_intersection using STM32 Nucleo Board. 
Changes made: 
- 1x ESP32 WROVER -> 1x STM32 Nucleo-64 board with STM32L476RG MCU
- 1x Freenove 8 RGB LED Module -> 4x traffic light LED module
- 2x 74HC595 IC & 8x Resistor 220Ω & 1x 8x8 LED matrix -> 1 x 8x8 Led Matrix Module MAX7219

https://github.com/user-attachments/assets/8da77923-ed82-462e-a6e1-39859afc245d




## Wiring

![Wiring diagram](docs/wiring.png)

| Part | Pin | Nucleo header | MCU pin |
|---|---|---|---|
| N→S light | R, Y, G | D11, D12, D13 | PA7, PA6, PA5 |
| S→N light | R, Y, G | A3, A4, A5 | PB0, PC1, PC0 |
| W→E light | R, Y, G | A0, A1, A2 | PA0, PA1, PA4 |
| E→W light | R, Y, G | CN10 pins 30, 28, 26 | PB13, PB14, PB15 |
| All traffic lights | GND | GND | |
| LED matrix module (IN side) | VCC, GND | 5V, GND (CN6) | |
| LED matrix module (IN side) | DIN, CS, CLK | CN7 pins 3, 17, 1 | PC12 (SPI3 MOSI), PA15, PC10 (SPI3 SCK) |

The traffic light modules are assumed to have built-in resistors and pins GND, R, Y, G; check the order on yours.
