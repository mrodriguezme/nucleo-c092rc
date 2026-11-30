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

#include "user_button.h"
#include "portable/user_button.h"
#include "event_queue.h"
#include "board/portable/time.h"

static uint32_t ticks_prev = 0;

constexpr uint32_t DEBOUNCE_TIME_MS = ms_to_ticks(30);

void board_user_button_init()
{
	ticks_prev = board_ticks;
}

void board_user_button_poll()
{
	uint32_t curr_ticks = board_ticks;

	if ((curr_ticks - ticks_prev) >= DEBOUNCE_TIME_MS) {
		if (board_portable_user_button_rising_edge_detected()) {
			struct board_event_data *event = board_event_queue_reserve();

			event->type = BOARD_EVENT_TYPE_USER_BUTTON_PRESSED;
			board_event_queue_commit();
		}
		ticks_prev = curr_ticks;
	}
}
