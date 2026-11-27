#include <stdint.h>
#include <stddef.h>
#include "blink.h"


void blink_start(BlinkState *blink_state, const BlinkStep *playing_pattern, size_t pattern_length, uint32_t pattern_speed)
{

	blink_state->playing_pattern = playing_pattern;
	blink_state->pattern_length = pattern_length;
	blink_state->curr_idx = 0;
	blink_state->tick_start = HAL_GetTick();
	blink_state->pattern_speed = pattern_speed;

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, playing_pattern[0].PinState);

}

void blink_update(BlinkState *blink_state)
{
    size_t curr_step = blink_state->curr_idx;
    uint32_t step_length = blink_state->playing_pattern[curr_step].blink_lasts * blink_state->pattern_speed;
    uint32_t runtime = HAL_GetTick() - blink_state->tick_start;

    if (runtime < step_length) return;

    // move to the next step
    blink_state->curr_idx++;

    // wrap back to 0 if we reached the end of the pattern
    if (blink_state->curr_idx >= blink_state->pattern_length) {
        blink_state->curr_idx = 0;
    }

    // set the LED to the new step's PinState
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, blink_state->playing_pattern[blink_state->curr_idx].PinState);

    //reset the stopwatch for the new step
    blink_state->tick_start = HAL_GetTick();
}