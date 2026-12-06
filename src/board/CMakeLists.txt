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
	portable/mcu/exti.h
	portable/mcu/gpio.h
	portable/mcu/intrinsics.h
	portable/mcu/irq.h
	portable/mcu/nvic.h
	portable/mcu/rcc.h
	portable/mcu/systick.h
	portable/mcu/usart.h
	portable/mcu/util.h
	portable/config.h
	portable/display.c
	portable/display.h
	portable/leds.c
	portable/leds.h
	portable/portable.c
	portable/portable.h
	portable/startup.c
	portable/stdout.c
	portable/stdout.h
	portable/time.c
	portable/time.h
	portable/user_button.c
	portable/user_button.h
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
	user_button.c
	user_button.h
)

set_target_properties(
	board PROPERTIES
	INTERFACE_LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/portable/board.ld"
)

target_link_libraries(board INTERFACE drivers)
toolchain_target_linker_script_set(board "${CMAKE_CURRENT_SOURCE_DIR}/portable/board.ld")
