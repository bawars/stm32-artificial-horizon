#ifndef BITS_BYTES_H
#define BITS_BYTES_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

bool set_bit(uint8_t *byte, size_t bit_index);

bool clear_bit(uint8_t *byte, size_t bit_index);


#endif