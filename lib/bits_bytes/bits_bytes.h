#ifndef BITS_BYTES_H
#define BITS_BYTES_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

bool bit_set(uint8_t *byte, size_t bit_index);

bool bit_clear(uint8_t *byte, size_t bit_index);

int16_t bytes_to_int16(uint8_t high_byte, uint8_t low_byte);

bool bit_check(uint8_t byte, size_t bit_index, uint8_t* bit_value);

#endif