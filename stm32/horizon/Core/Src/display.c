// Display driver file
// SSD1306 controller, OLED display.

#include "display.h"
#include <string.h>

/* Device addressing & timing */
#define DISP_I2C_ADDR_7BIT          0x3C
#define DISP_I2C_ADDR_8BIT          (DISP_I2C_ADDR_7BIT << 1)
#define DISP_I2C_TIMEOUT_MS         250U
#define DISP_CTRL_BYTE_CMD          0x00U
#define DISP_CTRL_BYTE_DATA         0x40U

#define DISP_PAGES                  (DISP_HEIGHT / 8U)
#define DISP_BUF_SIZE               (DISP_WIDTH * DISP_PAGES)

/* 1024-byte framebuffer in STM32 RAM (8 pages x 128 columns) */
static uint8_t framebuffer[DISP_BUF_SIZE];

HAL_StatusTypeDef display_probe(I2C_HandleTypeDef *hi2c)
{
	if (!hi2c) {
		return HAL_ERROR;
	}

	uint32_t trials = 10;
	return HAL_I2C_IsDeviceReady(hi2c, DISP_I2C_ADDR_8BIT, trials, DISP_I2C_TIMEOUT_MS);
}

HAL_StatusTypeDef display_send_command(I2C_HandleTypeDef *hi2c, uint8_t *data, uint16_t size)
{
	if (!hi2c || !data || size == 0 || size > 31) {
		return HAL_ERROR;
	}

	uint8_t tx_buf[32];
	tx_buf[0] = DISP_CTRL_BYTE_CMD;
	memcpy(&tx_buf[1], data, size);

	return HAL_I2C_Master_Transmit(hi2c,
	                               DISP_I2C_ADDR_8BIT,
	                               tx_buf,
	                               size + 1,
	                               DISP_I2C_TIMEOUT_MS);
}

HAL_StatusTypeDef display_init(I2C_HandleTypeDef *hi2c)
{
	HAL_StatusTypeDef status = display_probe(hi2c);
	if (status != HAL_OK) {
		return status;
	}

	uint8_t init_cmds[] = {
		0xAE,
		0xD5, 0x80,
		0xA8, 0x3F,
		0xD3, 0x00,
		0x40,
		0x8D, 0x14,
		0x20, 0x00,
		0xA1,
		0xC8,
		0xDA, 0x12,
		0x81, 0xCF,
		0xD9, 0xF1,
		0xDB, 0x40,
		0xA4,
		0xA6,
		0xAF
	};

	return display_send_command(hi2c, init_cmds, sizeof(init_cmds));
}

void display_clear_buffer(void)
{
	memset(framebuffer, 0, sizeof(framebuffer)); // set bytes in framebuffer (in RAM) to 0
}


/* Set or clear one pixel in RAM */
void display_set_pixel(int16_t x, int16_t y, bool on)
{
	if (x < 0 || x >= (int16_t)DISP_WIDTH || y < 0 || y >= (int16_t)DISP_HEIGHT) {
		return;
	}

	uint16_t page = (uint16_t)y / 8U;
	uint8_t bit = (uint8_t)((uint16_t)y % 8U);
	uint16_t idx = page * DISP_WIDTH + (uint16_t)x;

	if (on) {
		framebuffer[idx] |= (uint8_t)(1U << bit);
	} else {
		framebuffer[idx] &= (uint8_t)~(1U << bit);
	}
}


/* Updates the whole OLED screen by sending the framebuffer from STM32 RAM over I2C. */
HAL_StatusTypeDef display_flush(I2C_HandleTypeDef *hi2c)
{
	if (!hi2c) {
		return HAL_ERROR;
	}

	uint8_t window_cmds[] = { 0x21, 0x00, 0x7F, 0x22, 0x00, 0x07 }; // start at col0, page0, and use whole screen
	HAL_StatusTypeDef status = display_send_command(hi2c, window_cmds, sizeof(window_cmds));
	if (status != HAL_OK) {
		return status;
	}

	return HAL_I2C_Mem_Write(hi2c,
	                         DISP_I2C_ADDR_8BIT,
	                         DISP_CTRL_BYTE_DATA,
	                         I2C_MEMADD_SIZE_8BIT,
	                         framebuffer,
	                         sizeof(framebuffer),
	                         DISP_I2C_TIMEOUT_MS);
}

/* Clears the framebuffer and sends the blank image to the OLED.
 * Then tells the OLED to show the contents of its display RAM. */
HAL_StatusTypeDef display_clear(I2C_HandleTypeDef *hi2c)
{
	display_clear_buffer();	// clear all 1024 bytes in MCU RAM

	HAL_StatusTypeDef status = display_flush(hi2c);	// send the blank framebuffer over I2C and check retur nstatus
	if (status != HAL_OK) {
		return status;
	}

	uint8_t follow_ram = 0xA4;
	return display_send_command(hi2c, &follow_ram, 1);
}

/* Draws a straight line in the framebuffer from (x0, y0) to (x1, y1), including both endpoints.
 * Turns pixels along the line on or off according to `on`, skipping any outside the screen. 
Bresenham's line algorithm */
void display_draw_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool on)
{
	int32_t dx = (x1 >= x0) ? ((int32_t)x1 - (int32_t)x0) : ((int32_t)x0 - (int32_t)x1);
	int32_t sx = (x0 < x1) ? 1 : -1;
	int32_t dy = -((y1 >= y0) ? ((int32_t)y1 - (int32_t)y0) : ((int32_t)y0 - (int32_t)y1));
	int32_t sy = (y0 < y1) ? 1 : -1;
	int32_t err = dx + dy;

	int32_t cx = x0;
	int32_t cy = y0;

	while (1) {
		if (cx >= 0 && cx < (int32_t)DISP_WIDTH && cy >= 0 && cy < (int32_t)DISP_HEIGHT) {
			display_set_pixel((int16_t)cx, (int16_t)cy, on);
		}
		if (cx == x1 && cy == y1) {
			break;
		}
		int32_t e2 = 2 * err;
		if (e2 >= dy) {
			err += dy;
			cx += sx;
		}
		if (e2 <= dx) {
			err += dx;
			cy += sy;
		}
	}
}

/* Fill a rectangle in the framebuffer, starting at top-left corner. */
void display_fill_rect(int16_t x, int16_t y, int16_t w, int16_t h, bool on)
{
	if (w <= 0 || h <= 0) {
		return;
	}

	for (int16_t j = 0; j < h; j++) {
		for (int16_t i = 0; i < w; i++) {
			display_set_pixel(x + i, y + j, on);
		}
	}
}

/* 5x7 column-major glyphs (bit 0 = top row). '*' draws a degree symbol. */
static const uint8_t *font_get_glyph(char c)
{
	static const uint8_t g_space[5] = {0x00, 0x00, 0x00, 0x00, 0x00};
	static const uint8_t g_0[5]     = {0x3E, 0x51, 0x49, 0x45, 0x3E};
	static const uint8_t g_1[5]     = {0x00, 0x42, 0x7F, 0x40, 0x00};
	static const uint8_t g_2[5]     = {0x42, 0x61, 0x51, 0x49, 0x46};
	static const uint8_t g_3[5]     = {0x22, 0x41, 0x49, 0x49, 0x36};
	static const uint8_t g_4[5]     = {0x18, 0x14, 0x12, 0x7F, 0x10};
	static const uint8_t g_5[5]     = {0x27, 0x45, 0x45, 0x45, 0x39};
	static const uint8_t g_6[5]     = {0x3C, 0x4A, 0x49, 0x49, 0x30};
	static const uint8_t g_7[5]     = {0x01, 0x71, 0x09, 0x05, 0x03};
	static const uint8_t g_8[5]     = {0x36, 0x49, 0x49, 0x49, 0x36};
	static const uint8_t g_9[5]     = {0x06, 0x49, 0x49, 0x29, 0x1E};
	static const uint8_t g_minus[5] = {0x08, 0x08, 0x08, 0x08, 0x08};
	static const uint8_t g_plus[5]  = {0x08, 0x08, 0x3E, 0x08, 0x08};
	static const uint8_t g_dot[5]   = {0x00, 0x60, 0x60, 0x00, 0x00};
	static const uint8_t g_R[5]     = {0x7F, 0x09, 0x19, 0x29, 0x46};
	static const uint8_t g_P[5]     = {0x7F, 0x09, 0x09, 0x09, 0x06};
	static const uint8_t g_deg[5]   = {0x00, 0x07, 0x05, 0x07, 0x00};

	switch (c) {
	case '0': return g_0;
	case '1': return g_1;
	case '2': return g_2;
	case '3': return g_3;
	case '4': return g_4;
	case '5': return g_5;
	case '6': return g_6;
	case '7': return g_7;
	case '8': return g_8;
	case '9': return g_9;
	case '-': return g_minus;
	case '+': return g_plus;
	case '.': return g_dot;
	case 'R': return g_R;
	case 'P': return g_P;
	case '*': return g_deg;
	default:  return g_space;
	}
}

void display_draw_char(int16_t x, int16_t y, char c, bool on)
{
	const uint8_t *glyph = font_get_glyph(c);

	for (int16_t col = 0; col < 5; col++) {
		uint8_t bits = glyph[col];
		for (int16_t row = 0; row < 7; row++) {
			if (bits & (1U << row)) {
				display_set_pixel(x + col, y + row, on);
			}
		}
	}
}

void display_draw_text(int16_t x, int16_t y, const char *str, bool on)
{
	if (!str) {
		return;
	}

	while (*str) {
		display_draw_char(x, y, *str, on);
		x += 6;
		str++;
	}
}