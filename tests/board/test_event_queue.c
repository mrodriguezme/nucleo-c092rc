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

#include "unity.h"
#include "event_queue.h"
#include <string.h>

void setUp()
{
        memset(&board_event_queue, 0, sizeof(board_event_queue));
        fake_irq_reset();
}

void tearDown() {}

static void push(enum board_event_type type)
{
        struct board_event_data *event = board_event_queue_reserve();

        TEST_ASSERT_NOT_NULL(event);
        event->type = type;
        board_event_queue_commit();
}

void test_mask_wraps_at_capacity()
{
        TEST_ASSERT_EQUAL_UINT(0, board_event_queue_mask(0));
        TEST_ASSERT_EQUAL_UINT(BOARD_EVENT_QUEUE_CAPACITY - 1, board_event_queue_mask(BOARD_EVENT_QUEUE_CAPACITY - 1));
        TEST_ASSERT_EQUAL_UINT(0, board_event_queue_mask(BOARD_EVENT_QUEUE_CAPACITY));
        TEST_ASSERT_EQUAL_UINT(1, board_event_queue_mask(BOARD_EVENT_QUEUE_CAPACITY + 1));
}

void test_peek_returns_null_when_empty()
{
        TEST_ASSERT_NULL(board_event_queue_peek());
}

void test_reserve_returns_slot_at_write_index_and_holds_lock()
{
        struct board_event_data *event = board_event_queue_reserve();

        TEST_ASSERT_EQUAL_PTR(&board_event_queue.slots[0], event);
        TEST_ASSERT_EQUAL_INT(1, fake_irq_lock_count);
        TEST_ASSERT_EQUAL_INT(0, fake_irq_unlock_count);
        TEST_ASSERT_EQUAL_UINT(0, board_event_queue.write);

        board_event_queue_commit();
}

void test_commit_publishes_event_and_releases_lock_with_saved_key()
{
        struct board_event_data *event = board_event_queue_reserve();
        event->type = BOARD_EVENT_TYPE_USER_BUTTON_PRESSED;
        board_event_queue_commit();

        TEST_ASSERT_EQUAL_UINT(1, board_event_queue.write);
        TEST_ASSERT_EQUAL_INT(1, fake_irq_unlock_count);
        TEST_ASSERT_EQUAL_UINT32(FAKE_IRQ_KEY, fake_irq_last_unlock_key);

        struct board_event_data *peeked = board_event_queue_peek();
        TEST_ASSERT_NOT_NULL(peeked);
        TEST_ASSERT_EQUAL(BOARD_EVENT_TYPE_USER_BUTTON_PRESSED, peeked->type);
}

void test_consume_advances_read_and_clears_pointer()
{
        push(BOARD_EVENT_TYPE_USER_BUTTON_PRESSED);

        struct board_event_data *event = board_event_queue_peek();
        TEST_ASSERT_NOT_NULL(event);

        board_event_queue_consume(&event);

        TEST_ASSERT_NULL(event);
        TEST_ASSERT_EQUAL_UINT(1, board_event_queue.read);
        TEST_ASSERT_NULL(board_event_queue_peek());
}

void test_reserve_fails_when_full_counts_drop_and_releases_lock(void)
{
        for (size_t i = 0; i < BOARD_EVENT_QUEUE_CAPACITY; ++i)
                push(BOARD_EVENT_TYPE_USER_BUTTON_PRESSED);

        int locks_before   = fake_irq_lock_count;
        int unlocks_before = fake_irq_unlock_count;

        TEST_ASSERT_NULL(board_event_queue_reserve());

        TEST_ASSERT_EQUAL_UINT(1, board_event_queue_dropped());

        TEST_ASSERT_EQUAL_INT(locks_before + 1, fake_irq_lock_count);
        TEST_ASSERT_EQUAL_INT(unlocks_before + 1, fake_irq_unlock_count);

        TEST_ASSERT_EQUAL_UINT(BOARD_EVENT_QUEUE_CAPACITY, board_event_queue.write);
}

void test_dropped_accumulates(void)
{
        for (size_t i = 0; i < BOARD_EVENT_QUEUE_CAPACITY; ++i)
                push(BOARD_EVENT_TYPE_USER_BUTTON_PRESSED);

        (void)board_event_queue_reserve();
        (void)board_event_queue_reserve();
        (void)board_event_queue_reserve();

        TEST_ASSERT_EQUAL_UINT(3, board_event_queue_dropped());
}

void test_space_frees_up_after_consume(void)
{
        for (size_t i = 0; i < BOARD_EVENT_QUEUE_CAPACITY; ++i)
                push(BOARD_EVENT_TYPE_USER_BUTTON_PRESSED);

        struct board_event_data *event = board_event_queue_peek();
        board_event_queue_consume(&event);

        struct board_event_data *slot = board_event_queue_reserve();
        TEST_ASSERT_NOT_NULL(slot);
        board_event_queue_commit();

        TEST_ASSERT_EQUAL_UINT(0, board_event_queue_dropped());
}

void test_indices_wrap_around_size_t_max(void)
{
        board_event_queue.read  = SIZE_MAX - 1;
        board_event_queue.write = SIZE_MAX - 1;

        for (size_t i = 0; i < BOARD_EVENT_QUEUE_CAPACITY; ++i)
                push(BOARD_EVENT_TYPE_USER_BUTTON_PRESSED);

        TEST_ASSERT_LESS_THAN_UINT(board_event_queue.read, board_event_queue.write);
        TEST_ASSERT_NULL(board_event_queue_reserve());

        struct board_event_data *event = board_event_queue_peek();
        TEST_ASSERT_NOT_NULL(event);
        board_event_queue_consume(&event);

        TEST_ASSERT_NOT_NULL(board_event_queue_reserve());
        board_event_queue_commit();
}
