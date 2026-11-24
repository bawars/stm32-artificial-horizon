#include "ringbuf.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>


static void test_init_and_push(void) {
	RingBuffer rb;

	// initialize
	ringbuf_init(&rb);
	assert(rb.write_idx == 0);
	assert(rb.count == 0);
	
	// pushing values
    	assert(ringbuf_push(10.0f, &rb) == true);
    	assert(ringbuf_push(20.0f, &rb) == true);
    	assert(rb.count == 2);
    	assert(rb.write_idx == 2);

    	// calculate mean
    	float mean = 0.0f;
    	assert(ringbuf_mean(&rb, &mean) == true);
    	assert(fabsf(mean - 15.0f) < 1e-6f);
}



int main(void) {
test_init_and_push();
printf("All tests pass!\n");
return 0;
}
