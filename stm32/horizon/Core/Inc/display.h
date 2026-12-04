#ifndef DISPLAY_H
#define DISPLAY_H

#include "main.h"

HAL_StatusTypeDef display_probe(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef display_send_command(I2C_HandleTypeDef *hi2c, uint8_t *data, uint16_t size);
HAL_StatusTypeDef display_init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef display_clear(I2C_HandleTypeDef *hi2c);

#endif /* DISPLAY_H */
