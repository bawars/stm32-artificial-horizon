#include "bits_bytes.h"
#include <stdbool.h>
#include <assert.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
	uint8_t in_byte;
	size_t bit_index;
	uint8_t exp;
	bool exp_status;
} test_case;

static void test_bit_set(test_case byte) {
	
	uint8_t in = byte.in_byte;
	size_t idx = byte.bit_index;
	bool ret = bit_set(&in, idx);

	assert(ret == byte.exp_status);
	assert(in == byte.exp); 
}


static void test_bit_clear(test_case byte) {

	uint8_t in = byte.in_byte;
	size_t idx = byte.bit_index;
	bool ret = bit_clear(&in, idx);

	assert(ret == byte.exp_status);
	assert(in == byte.exp);
}

static void test_null_ptr(void) {
	uint8_t* null_ptr = NULL;
	size_t idx = 4;
	uint8_t any_byte = 1;

	assert(bit_set(null_ptr, idx) == false);
	assert(bit_clear(null_ptr, idx) == false);
	assert(bit_check(any_byte, idx, null_ptr) == false);
}

static void test_bit_check(test_case byte)
{
	uint8_t in_byte = byte.in_byte;
	size_t idx = byte.bit_index;
	uint8_t bit_value = 0xFF;

	bool ret = bit_check(in_byte, idx, &bit_value);

	assert(ret == byte.exp_status);
	if (byte.exp_status) {
		assert(bit_value == byte.exp);
	};
}


int main(void) {

	test_case bit_sets[] = {
		{.in_byte = 0x00, .bit_index = 0, .exp = 0x01, .exp_status = true},
		{.in_byte = 0x80, .bit_index = 7, .exp = 0x80, .exp_status = true},
		{.in_byte = 0x55, .bit_index = 7, .exp = 0xD5, .exp_status = true},
		{.in_byte = 0x55, .bit_index = 8, .exp = 0x55, .exp_status = false},
	};

	test_case bit_clears[] = {
		{.in_byte = 0xFF, .bit_index = 0, .exp = 0xFE, .exp_status = true},
		{.in_byte = 0x55, .bit_index = 7, .exp = 0x55, .exp_status = true},
		{.in_byte = 0xD5, .bit_index = 7, .exp = 0x55, .exp_status = true},
		{.in_byte = 0x55, .bit_index = 8, .exp = 0x55, .exp_status = false},

	};

	test_case bit_checks[] = {
		{.in_byte = 0x01, .bit_index = 0, .exp = 0x01, .exp_status = true},
		{.in_byte = 0x01, .bit_index = 1, .exp = 0x00, .exp_status = true},
		{.in_byte = 0x80, .bit_index = 7, .exp = 0x01, .exp_status = true},
		{.in_byte = 0xFF, .bit_index = 4, .exp = 0x01, .exp_status = true},
		{.in_byte = 0x00, .bit_index = 3, .exp = 0x00, .exp_status = true},
		{.in_byte = 0xAA, .bit_index = 1, .exp = 0x01, .exp_status = true},
		{.in_byte = 0x01, .bit_index = 8, .exp = 0x00, .exp_status = false},
	};
	
	// determine loop length
	size_t m = sizeof(bit_sets) / sizeof(bit_sets[0]);
	size_t n = sizeof(bit_clears) / sizeof(bit_clears[0]);
	size_t p = sizeof(bit_checks) / sizeof(bit_checks[0]);

	for (size_t i = 0; i < m; i++){
		test_bit_set(bit_sets[i]);
	};

	for (size_t j = 0; j < n; j++){
		test_bit_clear(bit_clears[j]);
	};

	for (size_t k = 0; k < p; k++){
		test_bit_check(bit_checks[k]);
	};

	test_null_ptr();



	printf("All test cases passed!\n");
}
