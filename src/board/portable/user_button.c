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

#include "mcu/gpio.h"
#include "mcu/exti.h"

GPIO_PIN_DEFINE(USER_BUTTON, C, 13);

constexpr uint32_t USER_BUTTON_PIN_EXTI			  = 1 << 13;
constexpr uint32_t USER_BUTTON_PORT_EXTICR		  = EXTI_EXTICR3;
constexpr uint32_t USER_BUTTON_PORT_EXTICR_MASK		  = EXTI_EXTI13_MASK;
constexpr uint32_t USER_BUTTON_PORT_EXTICR_PORT		  = EXTI_EXTICR_GPIOC;
constexpr uint32_t USER_BUTTON_PORT_EDGE_TRIGGER_CFG_REG  = EXTI_RTSR1;
constexpr uint32_t USER_BUTTON_PORT_EDGE_TRIGGER_POLL_REG = EXTI_RPR1;

void board_portable_user_button_init()
{
	// Warning: The PC13 I/O used for the user button must be set in INPUT, pull‑up (PU) with debouncing.
	// Never set the PC13 in OUTPUT level HIGH to avoid a shortcut when the user button is pressed.
	gpio_port_pin_mode_set(USER_BUTTON_PORT, USER_BUTTON_PIN, GPIO_MODER_MODE_INPUT);
	gpio_port_pin_pupd_set(USER_BUTTON_PORT, USER_BUTTON_PIN, GPIO_PUPD_PULL_UP);

	mmio_set32(USER_BUTTON_PORT_EDGE_TRIGGER_CFG_REG, USER_BUTTON_PIN_EXTI);
	mmio_set32(EXTI_IMR1, USER_BUTTON_PIN_EXTI);

	mmio_rmw_mask32(USER_BUTTON_PORT_EXTICR, USER_BUTTON_PORT_EXTICR_MASK, USER_BUTTON_PORT_EXTICR_PORT);
	mmio_write32(USER_BUTTON_PORT_EDGE_TRIGGER_POLL_REG, USER_BUTTON_PIN_EXTI);
}

bool board_portable_user_button_pressed()
{
	if (mmio_read32(USER_BUTTON_PORT_EDGE_TRIGGER_POLL_REG) & USER_BUTTON_PIN_EXTI) {
		mmio_write32(USER_BUTTON_PORT_EDGE_TRIGGER_POLL_REG, USER_BUTTON_PIN_EXTI);
		return true;
	}
	return false;
}
