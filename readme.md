# NUCLEO-C092RC Playground

[![Build](https://github.com/mrodriguezme/nucleo-c092rc/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/mrodriguezme/nucleo-c092rc/actions/workflows/build.yml) [![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

## Introduction

This is just my personal playground for the [NUCLEO-C092RC](https://www.st.com/en/evaluation-tools/nucleo-c092rc.html).
There's no real agenda, other than what I feel like playing with. No vendor code is used - this is a learning project
into the inner workings of STM32.

> This repository should not be viewed as a tutorial in professional embedded engineering - that is not the intended
> purpose. Even the architecture I've chosen does not apply to all applications in the field, and writing an application
> without vendor code in a professional setting is very likely to be unacceptably time consuming and error prone and may
> affect your ability to get support from vendors. Even though I personally believe you're better off without vendor
> code and tooling for a variety of reasons (and even _that_ isn't true for every situation), in a professional setting
> you are probably going to come away burned. Unless you have solid, justifiable reasoning with verifiable evidence that
> you absolutely must do this, only one word applies otherwise: DON'T.

### Architecture (high to low level, in order)

   - `app` - The main application.

     The application layer is entirely blind to hardware details such as the board/MCU it is running on and **must**
     only talk to the board layer which provides high level access to board services and features. It will also never
     know or see an interrupt context; those details are handled by the `board` layer.

     When a board event occurs (e.g., the USER button was pressed), an event (in a non-ISR context) is added to the
     board event queue. It is the responsibility of the application to drain and consume event queue events and handle
     them as it sees fit.

     An example is the `BOARD_EVENT_TYPE_USER_BUTTON_PRESSED` event; when this event is received, the button has already
     been debounced in software by the board layer and at a high-level it really is as though someone (or something)
     just pressed the button without all the extraneous hardware details.

   - `board` - Provides high-level access to board services and features.

     The board layer provides a high-level abstraction over the peripherals on the board. For example, if there is an
     HD44780 or some random SPI OLED display hooked up, to the application that doesn't matter; it talks the same way:
     through the `board_display_*` API calls and doesn't know the difference one way or the other.

     Going futher, the board LED API allows manual control of the two user controllable LEDs, and automatic "blinky"
     control with different timing settings for each LED. Blinky may seem like something that would belong in the
     application layer, but it is such **common functionality** that it would be counterproductive and error prone to
     have the application implement it, when it can just call a few functions and be done with it.

  - `hal` - Provides a portability layer for the wiring between the STM32C092RC and what the board provides.

    If a different microcontroller were ever used, this is the only layer that would need to change; the upper board
    layer neither knows nor cares about the difference.

    The HAL owns the initial processing of interrupts and sets up the appropriate MCU-specific connections for a given
    peripheral (e.g., display, LEDs) and defines MCU-specific settings such as clocks and SysTick rates. It then
    dispatches each interrupt to the board layer as a high-level event, still in the ISR context. This does not go
    through the board event queue; instead, the HAL calls a function specified at compile time such that the board layer
    can take whatever actions it feels are necessary to carry out the appropriate functions.

### Proofs of life

#### Independent LED blinky timing control with HD44780 control and user button handling

Commit: [ffa70d6](https://github.com/mrodriguezme/nucleo-c092rc/commit/ffa70d6954815e2a4b5d2e17bb472889628ff791)
![Demo 01](assets/demo_01.gif)
