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

static void draw_tilted_segment(float cx, float cy, float start_offset, float end_offset, float cos_r, float sin_r)
{
	int16_t x0 = (int16_t)roundf(cx + start_offset * cos_r);
	int16_t y0 = (int16_t)roundf(cy - start_offset * sin_r);
	int16_t x1 = (int16_t)roundf(cx + end_offset * cos_r);
	int16_t y1 = (int16_t)roundf(cy - end_offset * sin_r);

	display_draw_line(x0, y0, x1, y1, true);
}

static void draw_aircraft_symbol(void)
{
	/* Dark cutouts so the reticle stays crisp over terrain lines */
	display_fill_rect(46, 30, 13, 5, false);
	display_fill_rect(70, 30, 13, 5, false);
	display_fill_rect(62, 30, 5, 5, false);

	/* Left wing */
	display_draw_line(47, 32, 57, 32, true);
	display_draw_line(57, 32, 57, 34, true);

	/* Right wing */
	display_draw_line(71, 32, 81, 32, true);
	display_draw_line(71, 32, 71, 34, true);

	/* Center boresight dot */
	display_fill_rect(63, 31, 3, 3, true);
}

static void draw_corner_readouts(float roll_deg, float pitch_deg)
{
	char buf[12];
	int roll_i = (int)roundf(roll_deg);
	int pitch_i = (int)roundf(pitch_deg);

	/* Fixed-width top-left Roll badge */
	snprintf(buf, sizeof(buf), "R%+03d*", roll_i);
	int16_t w = (int16_t)(strlen(buf) * 6);
	display_fill_rect(0, 0, w + 2, 9, false);
	display_draw_text(1, 1, buf, true);

	/* Fixed-width top-right Pitch badge */
	snprintf(buf, sizeof(buf), "P%+03d*", pitch_i);
	w = (int16_t)(strlen(buf) * 6);
	display_fill_rect((int16_t)DISP_WIDTH - w - 2, 0, w + 2, 9, false);
	display_draw_text((int16_t)DISP_WIDTH - w - 1, 1, buf, true);
}

/*
 * Draw one artificial horizon frame in the display buffer. Relative to the
 * stored zero point, roll tilts the horizon and pitch shifts it.*/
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

	/* 2-pixel thick horizon line */
	if (fabsf(pitch_px) < 90.0f) {
		float hx = (float)HORIZON_CX + pitch_px * sin_r;
		float hy = (float)HORIZON_CY + pitch_px * cos_r;
		draw_tilted_segment(hx, hy, -120.0f, 120.0f, cos_r, sin_r);
		draw_tilted_segment(hx + sin_r, hy + cos_r, -120.0f, 120.0f, cos_r, sin_r);
	}

	/* Split pitch ladder at -20, -10, +10, +20 deg with horizon-pointing end-caps */
	const int8_t marks[4] = {-20, -10, 10, 20};
	for (int i = 0; i < 4; i++) {
		float offset = (pitch_deg - (float)marks[i]) * PIXELS_PER_DEG;
		if (fabsf(offset) < 75.0f) {
			float mx = (float)HORIZON_CX + offset * sin_r;
			float my = (float)HORIZON_CY + offset * cos_r;
			float gap = 14.0f;
			float bar_len = (marks[i] == 10 || marks[i] == -10) ? 8.0f : 13.0f;
			float cap_dir = (marks[i] > 0) ? 2.5f : -2.5f;

			/* Left and right split bars */
			draw_tilted_segment(mx, my, -(gap + bar_len), -gap, cos_r, sin_r);
			draw_tilted_segment(mx, my, gap, gap + bar_len, cos_r, sin_r);

			/* Outer end-caps pointing toward the horizon */
			float lx = mx - (gap + bar_len) * cos_r;
			float ly = my + (gap + bar_len) * sin_r;
			display_draw_line((int16_t)roundf(lx),
			                  (int16_t)roundf(ly),
			                  (int16_t)roundf(lx + cap_dir * sin_r),
			                  (int16_t)roundf(ly + cap_dir * cos_r),
			                  true);

			float rx = mx + (gap + bar_len) * cos_r;
			float ry = my - (gap + bar_len) * sin_r;
			display_draw_line((int16_t)roundf(rx),
			                  (int16_t)roundf(ry),
			                  (int16_t)roundf(rx + cap_dir * sin_r),
			                  (int16_t)roundf(ry + cap_dir * cos_r),
			                  true);
		}
	}

	draw_aircraft_symbol();
	draw_corner_readouts(roll_deg, pitch_deg);
}