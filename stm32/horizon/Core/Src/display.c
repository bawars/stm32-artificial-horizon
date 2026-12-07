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