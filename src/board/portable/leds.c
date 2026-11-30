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

#include "leds.h"
#include "mcu/gpio.h"

GPIO_PIN_DEFINE(LED_GREEN, A, 5);
GPIO_PIN_DEFINE(LED_BLUE, C, 9);

#define pin_init_output(port, pin)                                                           \
	do {                                                                                 \
		gpio_port_pin_mode_set((port), (pin), GPIO_MODER_MODE_OUTPUT);               \
                                                                                             \
		gpio_port_pin_output_type_set((port), (pin), GPIO_OTYPER_PUSH_PULL);         \
		gpio_port_pin_output_speed_set((port), (pin), GPIO_OSPEEDR_VERY_HIGH_SPEED); \
		gpio_port_pin_pupd_set((port), (pin), GPIO_PUPD_NO_PULL_UP_OR_PULL_DOWN);    \
	} while (0)

void board_portable_leds_init()
{
	board_portable_led_green_off();
	board_portable_led_blue_off();

	pin_init_output(LED_GREEN_PORT, LED_GREEN_PIN);
	pin_init_output(LED_BLUE_PORT, LED_BLUE_PIN);
}

void board_portable_led_green_on()
{
	gpio_port_pin_set_high(LED_GREEN_PORT, LED_GREEN_PIN);
}

void board_portable_led_green_off()
{
	gpio_port_pin_set_low(LED_GREEN_PORT, LED_GREEN_PIN);
}

void board_portable_led_blue_on()
{
	gpio_port_pin_set_low(LED_BLUE_PORT, LED_BLUE_PIN);
}

void board_portable_led_blue_off()
{
	gpio_port_pin_set_high(LED_BLUE_PORT, LED_BLUE_PIN);
}
