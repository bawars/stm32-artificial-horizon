#ifndef BLINK_H
#define BLINK_H

#include <stddef.h>
#include <stdint.h>
#include "main.h"

/* Custom data type to hold if LED should be ON/OFF, nad a measure of time (unit step) */
typedef struct {
	GPIO_PinState PinState;
	uint32_t blink_lasts;
} BlinkStep;

typedef struct{
	const BlinkStep *playing_pattern;
	size_t pattern_length;
	size_t curr_idx;
	uint32_t tick_start;
	uint32_t pattern_speed;
} BlinkState;

void blink_start(BlinkState *blink_state, const BlinkStep *playing_pattern, size_t pattern_length, uint32_t pattern_speed);

void blink_update(BlinkState *blink_state);

#endif
