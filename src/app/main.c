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
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
// THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
// TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <stdio.h>
#include <stdlib.h>

#include "common/util.h"

#include "board/board.h"
#include "board/display.h"
#include "board/leds.h"

static const char *const str_list[] = {
	// clang-format off

	[0]	= "Greetings from..",
	[1]	= "NUCLEO-C092RC!!!",
	[2]	= "STM32 HAL? Nah.",
	[3]	= "CMSIS? Nope.",
	[4]	= "Fun? Yes."

	// clang-format off
};

static size_t str_list_idx = 0;

NONNULL static void process_event(struct board_event_data *event)
{
	switch (event->type) {
	case BOARD_EVENT_TYPE_USER_BUTTON_PRESSED:
		board_display_clear();
		board_display_puts(str_list[str_list_idx]);

		str_list_idx = (str_list_idx + 1) % ARRAY_SIZE(str_list);

		printf("User button pressed!\r\n");
		break;

	default:
		break;
	}
}

static void led_green_timing_set()
{
	struct board_led_blinky_timing *timing = board_led_blinky_timing_get(BOARD_LED_GREEN);

	timing->repeat	   = BOARD_LED_BLINKY_REPEAT_ENABLED;
	timing->num_blinks = 1;
	timing->on_ms	   = 1000;
	timing->off_ms	   = 1000;
	timing->delay_ms   = 0;

	board_led_blinky_start(BOARD_LED_GREEN);
}

static void led_blue_timing_set()
{
	struct board_led_blinky_timing *timing = board_led_blinky_timing_get(BOARD_LED_BLUE);

	timing->repeat	   = BOARD_LED_BLINKY_REPEAT_ENABLED;
	timing->num_blinks = 1;
	timing->on_ms	   = 500;
	timing->off_ms	   = 500;
	timing->delay_ms   = 0;

	board_led_blinky_start(BOARD_LED_BLUE);
}

static void process_board_events()
{
	struct board_event_data *event;

	while ((event = board_event_queue_peek())) {
		process_event(event);
		board_event_queue_consume(&event);
	}
}

int main()
{
	board_init();
	printf("NUCLEO-C092RC Playground - stdout active\r\n");

	led_green_timing_set();
	led_blue_timing_set();

	for (;;) {
		board_process();
		process_board_events();
	}
	return EXIT_FAILURE;
}
