#include "ringbuf.h"
#include <stdbool.h>
#include <stdio.h>

bool ringbuf_init(RingBuffer *ringbuf) {
	// initialize a ring buffer struct RingBuffer (pass by ptr)
	
	if (ringbuf == NULL)  {  
		return false;
	}

	ringbuf->write_idx = 0;
	ringbuf->count = 0;

	return true;
}

bool ringbuf_push(RingBuffer *ringbuf, float data) {
	
	if (ringbuf == NULL) return false;

	// push measurement onto struct, and increment count
	(ringbuf->buffer)[(ringbuf->write_idx)] = data;
	ringbuf->write_idx += 1;
	ringbuf->write_idx %= BUFFER_SIZE;

	if (ringbuf->count < BUFFER_SIZE) {
		ringbuf->count += 1;
	}

	return true;
}


bool ringbuf_mean(RingBuffer *ringbuf, float *mean) {
	// *mean is pointer to an output parameter we fill upon calculation
	float sum = 0;
	// check for null ptr
	if (ringbuf == NULL || mean == NULL) return false;

	// avoid div by zero
	if ((ringbuf->count) == 0) return false;


	else if ((ringbuf->count) <= BUFFER_SIZE) {
		for (size_t i = 0; i < (ringbuf->count); i++) {
			sum +=	ringbuf->buffer[i];	
		}

		*mean =  sum / (float)(ringbuf->count);	
	}
	
	return true;
}

