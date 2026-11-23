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

bool bit_check(uint8_t byte, size_t bit_index, uint8_t* bit_value)
	// check the bit value of byte at specified index (0 or 1)
	// no ptr to byte since we only want to read and not change its value
{
	
	if (!(validate_args(bit_value, bit_index))) return false;

	uint8_t bit_mask = (1 << bit_index);

	byte &= bit_mask;

	if (byte == 0) *bit_value = 0;

	else *bit_value = 1;

	return true;

}







