#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "bits_bytes.h"

#define NUM_BITS_8 8U

static bool validate_args(uint8_t *byte, size_t idx)
{
	if (byte == NULL) return false;

	if (idx >= NUM_BITS_8) return false;

	return true;
}

int16_t bytes_to_int16(uint8_t high_byte, uint8_t low_byte)
{
// input: two fixed-with unsigned integers (high, low),
// output: one signed 16-bit integer


	int combined = (high_byte << 8) | low_byte;

	if (combined & (1 << 15)) {
		combined -= (1 << 16);
	};
	return (int16_t)combined;
  }


bool bit_set(uint8_t *byte, size_t bit_index)
	// bit_set() sets the specified bit (bit_index) to a 1
	// input: *byte, a pointer to an 8-bit adress
	// output: bool
{
	
	if (!(validate_args(byte, bit_index))) return false;

	*byte |= (1 << bit_index);
	
	return true;
}

bool bit_clear(uint8_t *byte, size_t bit_index) 
//  bit_clear() sets the specified bit (bit_index) to a 0
//  input: *byte, 8-bit adress
//  output: bool
{
	if (!(validate_args(byte, bit_index))) return false;

	*byte &= ~(1 << bit_index);
	return true;
}