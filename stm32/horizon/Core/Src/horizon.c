#include "horizon.h"
#include "display.h"
#include "main.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define DEG_TO_RAD       0.0174532925f
#define TWO_PI           6.2831853072f
#define HORIZON_CX       64
#define HORIZON_CY       32
#define PIXELS_PER_DEG   1.4f
#define BOOT_SWEEP_MS    750U

static float roll_offset_deg = 0.0f;
static float pitch_offset_deg = 0.0f;
static uint32_t boot_start_ms = 0U;
static bool boot_active = false;


/* Clear the roll and pitch offsets and start the timer for the opening animation. */
void horizon_init(void)
{
	roll_offset_deg = 0.0f;
	pitch_offset_deg = 0.0f;
	boot_start_ms = HAL_GetTick();
	boot_active = true;
}

/* Use the current roll and pitch as the new zero point so the display
   shows level in this position. */
void horizon_tare(float current_roll_deg, float current_pitch_deg)
{
	roll_offset_deg = current_roll_deg;
	pitch_offset_deg = current_pitch_deg;
}

/* Draw the ground below the horizon using roll and pitch relative to the zero point.
   Roll tilts the horizon, and pitch shifts it on the screen. */
void horizon_render(float raw_roll_deg, float raw_pitch_deg)
{
	float roll_deg = raw_roll_deg - roll_offset_deg;
	float pitch_deg = raw_pitch_deg - pitch_offset_deg;

	/* At startup, briefly rock the displayed horizon. The motion fades out
	over 750 ms as the display settles on the measured attitude. */	
	if (boot_active) {
		uint32_t elapsed = HAL_GetTick() - boot_start_ms;
		if (elapsed < BOOT_SWEEP_MS) {
			float u = (float)elapsed / (float)BOOT_SWEEP_MS;
			float env = (1.0f - u) * (1.0f - u);
			roll_deg += 30.0f * sinf(u * TWO_PI) * env;
			pitch_deg += 12.0f * sinf(u * 3.14159265f) * env;
		} else {
			boot_active = false;
		}
	}

	float roll_rad = roll_deg * DEG_TO_RAD;
	float cos_r = cosf(roll_rad);
	float sin_r = sinf(roll_rad);
	float pitch_px = pitch_deg * PIXELS_PER_DEG;

	display_clear_buffer();

	/* Diagonal terrain scanlines below horizon ((x + y) % 4 == 0) */
	int32_t sx_fp = (int32_t)(sin_r * 65536.0f);
	int32_t cy_fp = (int32_t)(cos_r * 65536.0f);
	int32_t pitch_fp = (int32_t)(pitch_px * 65536.0f);

	for (int16_t y = 0; y < (int16_t)DISP_HEIGHT; y++) {
		int16_t x_start = (int16_t)((-y) & 3);
		int32_t d = ((int32_t)x_start - HORIZON_CX) * sx_fp + ((int32_t)y - HORIZON_CY) * cy_fp - pitch_fp;
		for (int16_t x = x_start; x < (int16_t)DISP_WIDTH; x += 4) {
			if (d > 0) {
				display_set_pixel(x, y, true);
			}
			d += 4 * sx_fp;
		}
	}

}