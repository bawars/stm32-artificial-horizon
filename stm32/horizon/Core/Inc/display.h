#ifndef DISPLAY_H
#define DISPLAY_H

#include "main.h"
#include <stdbool.h>

#define DISP_WIDTH   128U
#define DISP_HEIGHT  64U

HAL_StatusTypeDef display_probe(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef display_send_command(I2C_HandleTypeDef *hi2c, uint8_t *data, uint16_t size);
HAL_StatusTypeDef display_init(I2C_HandleTypeDef *hi2c);

void display_clear_buffer(void);
void display_set_pixel(int16_t x, int16_t y, bool on);


#endif /* DISPLAY_H */