#include "ringbuf.h"
#include <stdbool.h>


bool ringbuf_init(RingBuffer *ringbuf) {
	// initialize a ring buffer struct RingBuffer (pass by ptr)
	
	if (ringbuf == NULL)  {  
		return false;
	}

	ringbuf->write_idx = 0;
	ringbuf->count = 0;

	return true;
}

int main(void) {
	return 0;
}
