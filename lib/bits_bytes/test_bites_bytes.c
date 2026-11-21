#include "bits_bytes.h"
#include <stdbool.h>
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
typedef struct {
	uint8_t in_byte;
	size_t bit_index;
	uint8_t exp_byte;
	bool exp_status;
} test_case;

static void test_set_bit(test_case byte) {
	
	uint8_t in = byte.in_byte;
	size_t idx = byte.bit_index;
	bool ret = set_bit(&in, idx);

	assert(ret == byte.exp_status);
	assert(in == byte.exp_byte); 
}


int main(void) {

	test_case set_bits[] = {
		{.in_byte = 0x00, .bit_index = 0, .exp_byte = 0x01, .exp_status = true},
		{.in_byte = 0x80, .bit_index = 7, .exp_byte = 0x80, .exp_status = true},
		{.in_byte = 0x55, .bit_index = 7, .exp_byte = 0xD5, .exp_status = true},
		{.in_byte = 0x55, .bit_index = 8, .exp_byte = 0x55, .exp_status = false},
	};
	
	// determine loop length
	size_t m = sizeof(set_bits) / sizeof(set_bits[0]);

	for (size_t i = 0; i < m; i++){
		test_set_bit(set_bits[i]);
	};

	printf("All test cases passed!\n");
}
