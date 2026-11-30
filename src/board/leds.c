// SPDX-License-Identifier: MIT
//
// Copyright 2026 Michael Rodriguez <me@mrodriguez.me>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
// documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to
// permit persons to whom the Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
// Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
// WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

#include <assert.h>
#include <stddef.h>
#include <string.h>

#include "leds.h"

#include "portable/leds.h"
#include "portable/time.h"

enum blinky_state {
	BLINKY_IDLE,
	BLINKY_WAITING_FOR_OFF,
	BLINKY_WAITING_FOR_ON,
};

static struct led_ctrl_ops {
	void (*on)();
	void (*off)();
} const led_ctrl_cfg[BOARD_LED_COUNT] = {
	// clang-format off

	[BOARD_LED_GREEN] = {
		.on	= board_portable_led_green_on,
		.off	= board_portable_led_green_off
	},

	[BOARD_LED_BLUE] = {
		.on	= board_portable_led_blue_on,
		.off	= board_portable_led_blue_off
	}

	// clang-format on
};

static struct blinky_led {
	struct board_led_blinky_timing timing;
	enum blinky_state state;
	uint32_t prev_ticks;
	uint32_t timeout_ticks;
	unsigned int blinks_left;
} blinky_cfg[BOARD_LED_COUNT];

static void blinky_led_turn_on(enum board_led led_id)
{
	struct blinky_led *led = &blinky_cfg[led_id];

	led_ctrl_cfg[led_id].on();

	led->timeout_ticks = led->timing.on_ms;
	led->state	   = BLINKY_WAITING_FOR_OFF;
}

static void blinky_led_turn_off(enum board_led led_id)
{
	struct blinky_led *led = &blinky_cfg[led_id];

	led_ctrl_cfg[led_id].off();

	if (--led->blinks_left) {
		led->timeout_ticks = led->timing.off_ms;
		led->state	   = BLINKY_WAITING_FOR_ON;

		return;
	}

	if (led->timing.repeat == BOARD_LED_BLINKY_REPEAT_DISABLED) {
		led->state = BLINKY_IDLE;
		return;
	}

	led->blinks_left   = led->timing.num_blinks;
	led->timeout_ticks = led->timing.off_ms + led->timing.delay_ms;
	led->state	   = BLINKY_WAITING_FOR_ON;
}

void board_led_blinky_start(enum board_led led_id)
{
	struct blinky_led *led = &blinky_cfg[led_id];

	if (!led->timing.num_blinks)
		return;

	led->blinks_left = led->timing.num_blinks;
	led->prev_ticks	 = board_ticks;

	blinky_led_turn_on(led_id);
}

void board_led_blinky_stop(enum board_led led_id)
{
	led_ctrl_cfg[led_id].off();
	memset(&blinky_cfg[led_id], 0, sizeof(blinky_cfg[led_id]));
}

void board_led_on(enum board_led led)
{
	// Manual control is only allowed if blinky mode is disabled
	assert(blinky_cfg[led].state == BLINKY_IDLE);

	led_ctrl_cfg[led].on();
}

void board_led_off(enum board_led led)
{
	// Manual control is only allowed if blinky mode is disabled
	assert(blinky_cfg[led].state == BLINKY_IDLE);

	led_ctrl_cfg[led].off();
}

struct board_led_blinky_timing *board_led_blinky_timing_get(enum board_led led)
{
	return &blinky_cfg[led].timing;
}

void board_leds_update()
{
	uint32_t curr_ticks = board_ticks;

	for (size_t led_id = 0; led_id < BOARD_LED_COUNT; ++led_id) {
		struct blinky_led *led = &blinky_cfg[led_id];

		if ((led->state == BLINKY_IDLE) || ((curr_ticks - led->prev_ticks) < led->timeout_ticks))
			continue;

		led->prev_ticks = curr_ticks;

		switch (led->state) {
		case BLINKY_WAITING_FOR_OFF:
			blinky_led_turn_off(led_id);
			break;

		case BLINKY_WAITING_FOR_ON:
			blinky_led_turn_on(led_id);
			break;

		default:
			unreachable();
		}
	}
}
