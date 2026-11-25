#include "ringbuf.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>


static void test_init_and_push(void) {
	RingBuffer rb;

	// initialize
	bool ok = ringbuf_init(&rb);
	(void)ok;
	assert(ok == true);
	assert(rb.write_idx == 0);
	assert(rb.count == 0);

	// pushing values
	bool push_10 = ringbuf_push(&rb, 10.0f);
	(void)push_10;

	bool push_20 = ringbuf_push(&rb, 20.0f);
	(void)push_20;

	assert(push_10 == true);
	assert(push_20 == true);
	assert(rb.count == 2);
	assert(rb.write_idx == 2);

	// calculate mean
	float mean = 0.0f;
	bool rb_mean = ringbuf_mean(&rb, &mean);
	(void)rb_mean;
	assert(rb_mean == true);
	assert(fabsf(mean - 15.0f) < 1e-6f);
}


static void test_buffer_overflow(void) {

	RingBuffer rb;
	bool ok = ringbuf_init(&rb);
	(void)ok;
	assert(ok == true);

	// start pushing elements
	ringbuf_push(&rb, 1.0f);
	ringbuf_push(&rb, 2.5f);
	ringbuf_push(&rb, 3.75f);
	ringbuf_push(&rb, 4.1f);
	ringbuf_push(&rb, 5.6f);
	ringbuf_push(&rb, 6.8f);
	ringbuf_push(&rb, 7.35f);

	assert(rb.write_idx == 7);
	ringbuf_push(&rb, 8.9f);
	assert(rb.write_idx == 0);
	assert(rb.count == 8);

	float mean = 0.0f;
	ringbuf_mean(&rb, &mean);

	assert(fabsf(mean - 5.0f) < 1e-6f);

	// push 9th and 10th elements, to exceed buffer size
	assert(rb.write_idx == 0);
	bool check_push	= ringbuf_push(&rb, 9.5f);
	assert(check_push == true);
	assert(rb.write_idx == 1);
	assert(rb.count == 8);

	bool check_mean = ringbuf_mean(&rb, &mean);
	assert(check_mean == true);
	assert(fabsf(mean - 6.0625f) < 1e-6f);

	ringbuf_push(&rb, 10.0f);
	assert(rb.write_idx == 2);
	assert(rb.count == 8);
	// check that newly inserted elements are in place
	assert(rb.buffer[0] == 9.5f);
	assert(rb.buffer[1] == 10.0f);

	ringbuf_mean(&rb, &mean);
	assert(fabsf(mean - 7.0f) <= 1e-6f);

}

static void empty_buffer_mean(void) {

	RingBuffer rb;
	// initialize buffer
	bool ok = ringbuf_init(&rb);
	(void)ok;
	assert(ok == true);
	assert(rb.count == 0);
	assert(rb.write_idx == 0);

	float mean = -1.0f; // decoy to verify mean is not overwritten
	bool got_mean = ringbuf_mean(&rb, &mean);
	(void)got_mean;
	assert(got_mean == false);
	assert(fabsf(mean - (-1.0f)) < 1e-6f);


}

int main(void) {
	test_init_and_push();
	test_buffer_overflow();
	empty_buffer_mean();
	printf("All tests pass!\n");
	return 0;
}