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
void display_draw_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool on);
void display_fill_rect(int16_t x, int16_t y, int16_t w, int16_t h, bool on);
void display_draw_char(int16_t x, int16_t y, char c, bool on);
void display_draw_text(int16_t x, int16_t y, const char *str, bool on);
HAL_StatusTypeDef display_flush(I2C_HandleTypeDef *hi2c);

#endif /* DISPLAY_H */