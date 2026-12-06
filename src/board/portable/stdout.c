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

#include "stdout.h"
#include "config.h"
#include "mcu/usart.h"
#include "mcu/gpio.h"

GPIO_PIN_DEFINE(PIN_STDOUT_TX, A, 2);

constexpr uint32_t STDOUT_UART_BAUD_RATE = 115200;

static void gpio_init()
{
	gpio_port_pin_mode_set(PIN_STDOUT_TX_PORT, PIN_STDOUT_TX_PIN, GPIO_MODER_MODE_ALTERNATE_FUNCTION);
	gpio_port_pin_output_type_set(PIN_STDOUT_TX_PORT, PIN_STDOUT_TX_PIN, GPIO_OTYPER_PUSH_PULL);
	gpio_port_pin_output_speed_set(PIN_STDOUT_TX_PORT, PIN_STDOUT_TX_PIN, GPIO_OSPEEDR_VERY_HIGH_SPEED);
	gpio_port_pin_pupd_set(PIN_STDOUT_TX_PORT, PIN_STDOUT_TX_PIN, GPIO_PUPD_NO_PULL_UP_OR_PULL_DOWN);

	mmio_rmw_mask32(GPIO_AFRL(PIN_STDOUT_TX_PORT), GPIO_AFRL_AFSEL2, GPIO_AFSEL_AF1);
}

static void uart_init()
{
	mmio_write32(USART_BRR(STDOUT_UART), BOARD_CPU_CLKFREQ_HZ / STDOUT_UART_BAUD_RATE);
	mmio_write32(USART_CR1(STDOUT_UART), USART_CR1_TE | USART_CR1_UE);
}

void board_portable_stdout_init()
{
	gpio_init();
	uart_init();
}
