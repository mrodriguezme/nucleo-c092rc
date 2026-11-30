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

#pragma once

#include <stdint.h>

enum board_led {
	BOARD_LED_GREEN,
	BOARD_LED_BLUE,
	BOARD_LED_COUNT
};

enum board_led_blinky_repeat_mode {
	BOARD_LED_BLINKY_REPEAT_ENABLED,
	BOARD_LED_BLINKY_REPEAT_DISABLED
};

struct board_led_blinky_timing {
	enum board_led_blinky_repeat_mode repeat;
	unsigned int num_blinks;
	uint32_t on_ms;
	uint32_t off_ms;
	uint32_t delay_ms;
};

void board_led_on(enum board_led led);
void board_led_off(enum board_led led);

struct board_led_blinky_timing *board_led_blinky_timing_get(enum board_led led);
void board_led_blinky_start(enum board_led led);
void board_led_blinky_stop(enum board_led led);

void board_leds_update();

