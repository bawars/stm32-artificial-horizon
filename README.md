# STM32 Artificial Horizon

<p align="center">
  <img src="docs/horizon-demo.gif" width="720" alt="The OLED horizon moves as the board tilts by hand">
  <br>
  <a href="https://youtu.be/rNoBVXRc5m4">Watch the full demo on YouTube</a>
</p>

I built an aircraft-style artificial horizon in C on an STM32 Nucleo-F446RE. An MPU-6050 IMU supplies accelerometer and gyroscope readings, a complementary filter estimates roll and pitch, and a 128×64 SSD1306 OLED shows the horizon in real time.

## What I built

- **Sensor and display drivers.** I wrote the MPU-6050 and SSD1306 drivers on top of ST HAL's I²C calls and used a hardware timer to schedule IMU reads at 100 Hz.
- **Calibration and sensor fusion.** The firmware averages the stationary gyro readings at startup and applies accelerometer corrections measured in opposite poses. Near vertical, where accelerometer-based roll becomes unreliable, the filter uses the gyro alone for roll once initialized.
- **OLED graphics.** I implemented a 1 KiB framebuffer, Bresenham line drawing, and a 5×7 font for the horizon, pitch ladder, and angle readouts.
- **Timing and tests.** I used the Cortex-M DWT cycle counter to measure loop and display-transfer timing and wrote host-side C tests for the attitude calculations and utility modules.

## Bench measurements

| Check | Result |
|---|---|
| Time between IMU reads with per-sample UART output disabled | 9,999.92–10,000.08 µs during the timing check |
| Largest mean gyro reading at rest | About 1.3 °/s before startup calibration and below 0.03 °/s after |
| Accelerometer-based tilt at approximately ±45° | Within about 1–2° of a phone inclinometer |

## Hardware

STM32 Nucleo-F446RE, an MPU-6050 breakout, and a 128×64 SSD1306 OLED. Both modules share I²C1.

| Module pin | Nucleo pin |
|---|---|
| SDA | D14 (PB9) |
| SCL | D15 (PB8) |
| VCC | 3V3 |
| GND | GND |

## Filter

```
θ[k] = α · (θ[k−1] + ω[k] · Δt) + (1 − α) · θ_acc[k]
```

The filter integrates the gyro rate to follow fast changes and uses accelerometer-derived tilt to correct slow drift. Linear acceleration can skew that tilt estimate. With α = 0.98 at 100 Hz, the filter has a time constant of about 0.5 s.

## Layout

- [Firmware](stm32/horizon/Core/Src) includes the [attitude filter](stm32/horizon/Core/Src/attitude.c) and [horizon renderer](stm32/horizon/Core/Src/horizon.c).
- [Portable C modules](lib) and [host-side tests](tests) can be explored without the hardware.
- [Python plotting tool](tools/plot_imu.py) visualizes logged IMU data.

## Build

In STM32CubeIDE, use **File → Import → Existing Projects into Workspace** to import [stm32/horizon](stm32/horizon), then build and flash the board. Serial output goes to the ST-LINK virtual COM port at 115200 8N1.

To run the attitude tests with GCC from the repository root:

```sh
mkdir -p build
gcc -std=c99 -Wall -Wextra -I stm32/horizon/Core/Inc -I lib \
  tests/test_attitude.c stm32/horizon/Core/Src/attitude.c -lm -o build/test_attitude
./build/test_attitude
```

`stm32/horizon/Drivers/` contains ST's HAL and BSP and Arm's CMSIS, under their own licenses.
