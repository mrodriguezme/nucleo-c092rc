# SPDX-License-Identifier: MIT
#
# Copyright 2026 Michael Rodriguez <me@mrodriguez.me>
#
# Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
# documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
# rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
# persons to whom the Software is furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
# Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
# THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS
# OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
# OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

add_library(board INTERFACE)

target_sources(
	board INTERFACE
	hal/mcu/exti.h
	hal/mcu/gpio.h
	hal/mcu/intrinsics.h
	hal/mcu/irq.h
	hal/mcu/nvic.h
	hal/mcu/rcc.h
	hal/mcu/systick.h
	hal/mcu/usart.h
	hal/mcu/util.h
	hal/config.h
	hal/display.c
	hal/display.h
	hal/leds.c
	hal/leds.h
	hal/hal.c
	hal/hal.h
	hal/startup.c
	hal/stdout.c
	hal/stdout.h
	hal/time.c
	hal/time.h
	hal/user_button.c
	hal/user_button.h
	board.c
	board.h
	display.c
	display.h
	event_queue.c
	event_queue.h
	leds.c
	leds.h
	libc.c
	stdout.c
	time.c
	time.h
	user_button.c
	user_button.h
)

set_target_properties(
	board PROPERTIES
	INTERFACE_LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/board.ld"
)

target_link_directories(board INTERFACE hal/mcu)
target_link_libraries(board INTERFACE drivers)

toolchain_target_linker_script_set(board "${CMAKE_CURRENT_SOURCE_DIR}/board.ld")
