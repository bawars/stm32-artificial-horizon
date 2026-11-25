#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define BUFFER_SIZE 8

typedef struct RingBuffer {
	float buffer[BUFFER_SIZE];
	size_t write_idx;
	size_t count;
} RingBuffer;


bool ringbuf_init(RingBuffer *ringbuf);

bool ringbuf_push(RingBuffer *ringbuf, float data);

bool ringbuf_mean(RingBuffer *ringbuf, float *mean); /* returns false on empty buffers */


#endif
