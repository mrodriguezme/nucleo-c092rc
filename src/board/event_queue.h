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

#pragma once

#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>

#include "portable/mcu/irq.h"
#include "common/compiler_support.h"

constexpr size_t BOARD_EVENT_QUEUE_CAPACITY = 4;

static_assert((BOARD_EVENT_QUEUE_CAPACITY) && (BOARD_EVENT_QUEUE_CAPACITY & (BOARD_EVENT_QUEUE_CAPACITY - 1)) == 0,
	      "event queue capacity must be a non-zero power of two");

enum board_event_type {
	BOARD_EVENT_TYPE_USER_BUTTON_PRESSED,
};

struct board_event_data {
	enum board_event_type type;
};

struct board_event_queue {
	struct board_event_data slots[BOARD_EVENT_QUEUE_CAPACITY];

	volatile size_t read;
	volatile size_t write;
	volatile size_t dropped;

	uint32_t irq_key;
};

extern struct board_event_queue board_event_queue;

[[nodiscard]] ALWAYS_INLINE static size_t board_event_queue_mask(size_t index)
{
	return index & (BOARD_EVENT_QUEUE_CAPACITY - 1);
}

[[nodiscard]] ALWAYS_INLINE static struct board_event_data *board_event_queue_reserve()
{
	uint32_t key = board_irq_lock();

	size_t write = board_event_queue.write;
	size_t read  = board_event_queue.read;

	if (unlikely((write - read) == BOARD_EVENT_QUEUE_CAPACITY)) {
		board_event_queue.dropped++;
		board_irq_unlock(key);

		return nullptr;
	}

	board_event_queue.irq_key = key;
	return &board_event_queue.slots[board_event_queue_mask(write)];
}

ALWAYS_INLINE static void board_event_queue_commit()
{
	atomic_signal_fence(memory_order_release);
	board_event_queue.write++;

	board_irq_unlock(board_event_queue.irq_key);
}

[[nodiscard]] ALWAYS_INLINE static struct board_event_data *board_event_queue_peek()
{
	size_t read  = board_event_queue.read;
	size_t write = board_event_queue.write;

	if (read == write)
		return nullptr;

	atomic_signal_fence(memory_order_acquire);
	return &board_event_queue.slots[board_event_queue_mask(read)];
}

ALWAYS_INLINE static void board_event_queue_consume(struct board_event_data **event)
{
	atomic_signal_fence(memory_order_release);
	board_event_queue.read++;

	*event = nullptr;
}

[[nodiscard]] ALWAYS_INLINE static size_t board_event_queue_dropped()
{
	return board_event_queue.dropped;
}
