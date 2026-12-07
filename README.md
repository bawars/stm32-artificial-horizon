# STM32 Artificial Horizon

An aircraft-style artificial horizon on an STM32 Nucleo-F446RE, written in C. An MPU-6050 IMU measures acceleration and angular rate, a complementary filter estimates roll and pitch, and a 128×64 SSD1306 OLED shows a live horizon that follows the board.

[![The artificial horizon on the OLED](docs/horizon.jpg)](https://youtu.be/rNoBVXRc5m4)

▶ Click the image to watch the demo video.

## Highlights

- **Drivers** for the MPU-6050 and the SSD1306 over I2C, built on the ST HAL.
- **100 Hz sampling**, paced by a hardware-timer interrupt.
- **Calibration:** the gyro bias is averaged at startup. The accelerometer offset and gain were measured from opposite poses.
- **Complementary filter** for roll and pitch. Near ±90° pitch, roll comes from the gyro alone.
- **Graphics without a library:** a 1 KB framebuffer, Bresenham lines, a 5×7 font, and a horizon with a pitch ladder and roll and pitch readouts.
- **Timing** of the loop and the display transfer, measured with the DWT cycle counter.
- **Unit tests** for the math modules, run on a PC with GCC.

## Hardware

STM32 Nucleo-F446RE, an MPU-6050 breakout, and a 128×64 SSD1306 OLED. Both modules share I2C1:

| Module | Nucleo |
|---|---|
| SDA | D14 (PB9) |
| SCL | D15 (PB8) |
| VCC | 3V3 |
| GND | GND |

## Filter

```
θ[k] = α · (θ[k−1] + ω[k] · Δt) + (1 − α) · θ_acc[k]
```

The gyro tracks fast motion but drifts. The accelerometer doesn't drift, but it is noisy and disturbed by linear acceleration. With α = 0.98, the crossover time constant is about 0.5 s at 100 Hz.

## Measured

| What | Result |
|---|---|
| Sample period, UART output off | 10 ms ± 0.08 µs |
| Gyro bias at rest | about 1.3 °/s before calibration, below 0.03 °/s after |
| Tilt vs. a phone inclinometer at ±45° | within 1–2° |

## Layout

- `stm32/horizon/Core/Src/`: the firmware. `imu.c`, `attitude.c`, `display.c`, `horizon.c` and `main.c` are the main files.
- `lib/`: portable C modules, shared with the tests.
- `tests/`: host-side unit tests.
- `tools/`: Python plotting for logged IMU data.

## Build

- **Firmware:** in STM32CubeIDE, use **File → Import → Existing Projects into Workspace** to import `stm32/horizon`, then build and run. Serial output goes to the ST-LINK virtual COM port at 115200 8N1.
- **Tests:** for example, `gcc -std=c99 -Wall -Wextra -I lib/vec3 tests/test_vec3.c lib/vec3/vec3.c -lm -o build/test_vec3`. `test_attitude.c` also needs `-I stm32/horizon/Core/Inc -I lib` and `attitude.c`.

`stm32/horizon/Drivers/` contains ST's HAL and BSP and Arm's CMSIS, under their own licenses.
