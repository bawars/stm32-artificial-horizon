// Display driver file
// SSD1306 controller, OLED display.

#include "display.h"
#include <string.h>

/* Device addressing & timing */
#define DISP_I2C_ADDR_7BIT          0x3C
#define DISP_I2C_ADDR_8BIT          (DISP_I2C_ADDR_7BIT << 1)
#define DISP_I2C_TIMEOUT_MS         100U
#define DISP_CTRL_BYTE_CMD          0x00U
#define DISP_CTRL_BYTE_DATA         0x40U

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

/* Zero all 1024 bytes of GDDRAM and switch back to RAM output */
HAL_StatusTypeDef display_clear(I2C_HandleTypeDef *hi2c)
{
	if (!hi2c) {
		return HAL_ERROR;
	}

	uint8_t window_cmds[] = { 0x21, 0x00, 0x7F, 0x22, 0x00, 0x07 };
	HAL_StatusTypeDef status = display_send_command(hi2c, window_cmds, sizeof(window_cmds));
	if (status != HAL_OK) {
		return status;
	}

	uint8_t zero_buf[129] = {0};
	zero_buf[0] = DISP_CTRL_BYTE_DATA;

	for (uint8_t page = 0; page < 8; page++) {
		status = HAL_I2C_Master_Transmit(hi2c,
		                                 DISP_I2C_ADDR_8BIT,
		                                 zero_buf,
		                                 sizeof(zero_buf),
		                                 DISP_I2C_TIMEOUT_MS);
		if (status != HAL_OK) {
			return status;
		}
	}

	uint8_t follow_ram = 0xA4;
	return display_send_command(hi2c, &follow_ram, 1);
}
