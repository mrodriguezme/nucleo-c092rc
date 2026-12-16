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

/**
 * @file usart.h
 * @brief `STM32C092RC Universal synchronous receiver transmitter (USART)` MMIO addresses and register layouts
 * @see \rm0490{743}
 */

#pragma once

#include "common/util.h"

/** @defgroup usart_mmio STM32C092RC USART MMIO addresses
 *  List of STM32C092RC USART MMIO addresses
 *  @see \rm0490{50,51}
 *  @{
 */

/** @brief USART2 */
constexpr uintptr_t USART2_BASE = 0x40004400;

/** @brief USART3 */
constexpr uintptr_t USART3_BASE = 0x40004800;

/** @brief USART4 */
constexpr uintptr_t USART4_BASE = 0x40004C00;

/** @brief USART1 */
constexpr uintptr_t USART1_BASE = 0x40013800;

/** @} */

/** @defgroup usart_mmio_reg_offs STM32C092RC USART register offsets
 *  Register offset macros for the STM32C092RC USART, part of @ref usart_mmio.
 *  @see \rm0490{828}
 *  @{
 */

/** @brief USART control register 1 */
#define USART_CR1(base)	  ((base) + 0x00)

/** @brief USART control register 2 */
#define USART_CR2(base)	  ((base) + 0x04)

/** @brief USART control register 3 */
#define USART_CR3(base)	  ((base) + 0x08)

/** @brief USART baud rate register */
#define USART_BRR(base)	  ((base) + 0x0C)

/** @brief USART guard time and prescaler register*/
#define USART_GTPR(base)  ((base) + 0x10)

/** @brief USART receiver timeout register */
#define USART_RTOR(base)  ((base) + 0x14)

/** @brief USART request register */
#define USART_RQR(base)	  ((base) + 0x18)

/** @brief USART interrupt and status register */
#define USART_ISR(base)	  ((base) + 0x1C)

/** @brief USART interrupt flag clear register */
#define USART_ICR(base)	  ((base) + 0x20)

/** @brief USART receive data register */
#define USART_RDR(base)	  ((base) + 0x24)

/** @brief USART transmit data register */
#define USART_TDR(base)	  ((base) + 0x28)

/** @brief USART prescaler register */
#define USART_PRESC(base) ((base) + 0x2C)

/** @} */

/** @defgroup usart_cr1 STM32C092RC USART_CR1 register layout
 *  Register layout for USART_CR1.
 *  @see \rm0490{795,798}
 *  @{
 */

/**
 * @brief RXFIFO full interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when RXFF = 1 in the @ref usart_isr.
 */
constexpr uint32_t USART_CR1_RXFFIE = UINT32_C(1) << 31;

/**
 * @brief TXFIFO empty interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when TXFE = 1 in the @ref usart_isr.
 */
constexpr uint32_t USART_CR1_TXFEIE = 1 << 30;

/**
 * @brief FIFO mode enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: FIFO mode is disabled.
 * - 1: FIFO mode is enabled.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 *
 * @warning FIFO must not be enabled in IrDA and LIN modes.
 *
 * @note    FIFO mode can be used on standard UART communication, in SPI master/slave mode and in smartcard modes only.
 *          It must not be enabled in IrDA and LIN modes.
 */
constexpr uint32_t USART_CR1_FIFOEN = 1 << 29;

/**
 * @brief Word length
 *
 * This bit must be used in conjunction with bit 12 (M0) to determine the word length; refer to @ref USART_CR1_M0.
 *
 * It is set or cleared by software.
 *
 * - M[1:0] = '00': 1 start bit, 8 Data bits, `n` Stop bit
 * - M[1:0] = '01': 1 start bit, 9 Data bits, `n` Stop bit
 * - M[1:0] = ‘10’: 1 start bit, 7 Data bits, `n` Stop bit
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @note    In 7-bits data length mode, the smartcard mode, LIN master mode and auto baud rate (0x7F and 0x55 frames
 *          detection) are not supported.
 */
constexpr uint32_t USART_CR1_M1 = 1 << 28;

/**
 * @brief End-of-block interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when the EOBF flag is set in the USART_ISR register
 *
 * @warning If the USART does not support smartcard mode, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_CR1_EOBIE = 1 << 27;

/**
 * @brief Receiver timeout interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when the RTOF bit is set in the USART_ISR register
 *
 * @warning If the USART does not support the Receiver timeout feature, this bit is reserved and must be kept at reset
 *          value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR1_RTOIE = 1 << 26;

/**
 * @brief Driver enable assertion time
 *
 * This 5-bit value defines the time between the activation of the DE (Driver Enable) signal and the beginning of the
 * start bit. It is expressed in sample time units (1/8 or 1/16 bit time, depending on the oversampling rate).
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the Driver Enable feature is not supported, this bit is reserved and must be kept at reset value. Refer
 *          to \rm0490{745}.
 */
constexpr uint32_t USART_CR1_DEAT = GENMASK32(25, 21);

/**
 * @brief Driver enable deassertion time
 *
 * This 5-bit value defines the time between the end of the last stop bit, in a transmitted message, and the
 * de-activation of the DE (Driver Enable) signal. It is expressed in sample time units (1/8 or 1/16 bit time, depending
 * on the oversampling rate).
 *
 * @warning If the USART_TDR register is written during the DEDT time, the new data is transmitted only when the DEDT
 *          and DEAT times have both elapsed.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the Driver Enable feature is not supported, this bit is reserved and must be kept at reset value. Refer
 *          to \rm0490{745}.
 */
constexpr uint32_t USART_CR1_DEDT = GENMASK32(20, 16);

/**
 * @brief Oversampling mode
 *
 * - 0: Oversampling by 16
 * - 1: Oversampling by 8
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning In LIN, IrDA and smartcard modes, this bit must be kept cleared.
 */
constexpr uint32_t USART_CR1_OVER8 = 1 << 15;

/**
 * @brief Character match interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when the CMF bit is set in the @ref usart_isr.
 */
constexpr uint32_t USART_CR1_CMIE = 1 << 14;

/**
 * @brief Mute mode enable
 *
 * This bit enables the USART mute mode function. When set, the USART can switch between active and mute mode, as
 * defined by the WAKE bit. It is set and cleared by software.
 *
 * - 0: Receiver in active mode permanently
 * - 1: Receiver can switch between mute mode and active mode.
 */
constexpr uint32_t USART_CR1_MME = 1 << 13;

/**
 * @brief Word length
 *
 * This bit is used in conjunction with bit 28 (M1) to determine the word length. It is set or cleared by software;
 * refer to @ref USART_CR1_M1.
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR1_M0 = 1 << 12;

/**
 * @brief Receiver wake-up method
 *
 * This bit determines the USART wake-up method from mute mode. It is set or cleared by software.
 *
 * - 0: Idle line
 * - 1: Address mark
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR1_WAKE = 1 << 11;

/**
 * @brief Parity control enable
 *
 * This bit selects the hardware parity control (generation and detection).
 *
 * When the parity control is enabled, the computed parity is inserted at the MSB position (9th bit if M = 1; 8th bit
 * if M = 0) and the parity is checked on the received data. This bit is set and cleared by software. Once it is set,
 * PCE is active after the current byte (in reception and in transmission).
 *
 * - 0: Parity control disabled
 * - 1: Parity control enabled
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR1_PCE = 1 << 10;

/**
 * @brief Parity selection
 *
 * This bit selects the odd or even parity when the parity generation/detection is enabled (PCE bit set). It is set and
 * cleared by software. The parity is selected after the current byte.
 *
 * - 0: Even parity
 * - 1: Odd parity
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR1_PS = 1 << 9;

/**
 * @brief PE interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever PE = 1 in the @ref usart_isr.
 */
constexpr uint32_t USART_CR1_PEIE = 1 << 8;

/**
 * @brief TXFIFO not-full interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever TXFNF = 1 in the @ref usart_isr.
 */
constexpr uint32_t USART_CR1_TXFNFIE = 1 << 7;

/**
 * @brief Transmission complete interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever TC = 1 in the @ref usart_isr.
 */
constexpr uint32_t USART_CR1_TCIE = 1 << 6;

/**
 * @brief RXFIFO not empty interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever ORE = 1 or RXFNE = 1 in the @ref usart_isr.
 */
constexpr uint32_t USART_CR1_RXFNEIE = 1 << 5;

/**
 * @brief IDLE interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever IDLE = 1 in the @ref usart_isr.
 */
constexpr uint32_t USART_CR1_IDLEIE = 1 << 4;

/**
 * @brief Transmitter enable
 *
 * This bit enables the transmitter. It is set and cleared by software.
 *
 * - 0: Transmitter is disabled
 * - 1: Transmitter is enabled
 *
 * @note During transmission, a low pulse on the TE bit ('0' followed by '1') sends a preamble (idle line) after the
 *       current word, except in smartcard mode. In order to generate an idle character, the TE must not be immediately
 *       written to '1'. To ensure the required duration, the software can poll the TEACK bit in the USART_ISR register.
 *
 * @note In smartcard mode, when TE is set, there is a 1 bit-time delay before the transmission starts.
 */
constexpr uint32_t USART_CR1_TE = 1 << 3;

/**
 * @brief Receiver enable
 *
 * This bit enables the receiver. It is set and cleared by software.
 *
 * - 0: Receiver is disabled
 * - 1: Receiver is enabled and begins searching for a start bit
 */
constexpr uint32_t USART_CR1_RE = 1 << 2;

/**
 * @brief USART enable in low-power mode
 *
 * When this bit is cleared, the USART cannot wake up the MCU from low-power mode.
 * When this bit is set, the USART can wake up the MCU from low-power mode.
 *
 * This bit is set and cleared by software.
 *
 * - 0: USART not able to wake up the MCU from low-power mode.
 * - 1: USART able to wake up the MCU from low-power mode.
 *
 * @note It is recommended to set the UESM bit just before entering low-power mode and clear it when exit from low-power
 *       mode.
 *
 * @warning If the USART does not support the wake-up from Stop feature, this bit is reserved and must be kept at reset
 *          value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR1_UESM = 1 << 1;

/**
 * @brief USART enable
 *
 * When this bit is cleared, the USART prescalers and outputs are stopped immediately, and all current operations are
 * discarded. The USART configuration is kept, but all the USART_ISR status flags are reset. This bit is set and cleared
 * by software.
 *
 * - 0: USART prescaler and outputs disabled, low-power mode
 * - 1: USART enabled
 *
 * @note To enter low-power mode without generating errors on the line, the TE bit must be previously reset and the
 *       software must wait for the TC bit in the USART_ISR to be set before resetting the UE bit.
 *
 * @note The DMA requests are also reset when UE = 0 so the DMA channel must be disabled before resetting the UE bit.
 *
 * @note In smartcard mode, (SCEN = 1), the CK is always available when CLKEN = 1, regardless of the UE bit value.
 */
constexpr uint32_t USART_CR1_UE = 1 << 0;

/** @} */

/** @defgroup usart_cr2 STM32C092RC USART_CR2 register layout
 *  Register layout for USART_CR2.
 *  @see \rm0490{802,806}
 *  @{
 */

/**
 * @brief Address of the USART node
 *
 * These bits give the address of the USART node in mute mode or a character code to be recognized in low-power or Run
 * mode:
 *
 * - In mute mode: they are used in multiprocessor communication to wake up from mute mode with 4-bit/7-bit address mark
 *   detection. The MSB of the character sent by the transmitter should be equal to 1. In 4-bit address mark detection,
 *   only ADD[3:0] bits are used.
 *
 * - In low-power mode: they are used for wake up from low-power mode on character match. When WUS[1:0] is programmed to
 *   0b00 (WUF active on address match), the wake-up from low-power mode is performed when the received character
 *   corresponds to the character programmed through ADD[6:0] or ADD[3:0] bitfield (depending on ADDM7 bit), and WUF
 *   interrupt is enabled by setting WUFIE bit. The MSB of the character sent by transmitter should be equal to 1.
 *
 * - In Run mode with mute mode inactive (for example, end-of-block detection in ModBus protocol): the whole received
 *   character (8 bits) is compared to ADD[7:0] value and CMF flag is set on match. An interrupt is generated if the
 *   CMIE bit is set.
 *
 * @warning These bits can only be written when the reception is disabled (RE = 0) or when the USART is disabled
 *          (UE = 0).
 */
constexpr uint32_t USART_CR2_ADD = GENMASK32(31, 24);

/**
 * @brief Receiver timeout enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Receiver timeout feature disabled.
 * - 1: Receiver timeout feature enabled.
 *
 * When this feature is enabled, the RTOF flag in the USART_ISR register is set if the RX line is idle (no reception)
 * for the duration programmed in the RTOR (receiver timeout register).
 *
 * @warning If the USART does not support the Receiver timeout feature, this bit is reserved and must be kept at reset
 *          value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR2_RTOEN = 1 << 23;

/** @defgroup usart_abrmod STM32C092RC USART Auto baud rate mode (ABRMOD) settings
 *  Settings for the ABRMOD bitfield of the USART_CR2 register layout.
 *  @{
 */

/**
 * @brief Auto baud rate mode
 *
 * These bits are set and cleared by software.
 *
 * @warning This bitfield can only be written when ABREN = 0 or the USART is disabled (UE = 0).
 *
 * @warning If DATAINV = 1 and/or MSBFIRST = 1 the patterns must be the same on the line, for example 0xAA for MSBFIRST)
 *
 * @warning If the USART does not support the auto baud rate feature, this bit is reserved and must be kept at reset
 *          value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR2_ABRMOD = GENMASK32(22, 21);

/** @brief Measurement of the start bit is used to detect the baud rate. */
constexpr uint32_t USART_CR2_ABRMOD_START_BIT = 0b00;

/**
 * @brief Falling edge to falling edge measurement (the received frame must start with a single bit = 1 and Frame =
 *        Start10xxxxxx)
 */
constexpr uint32_t USART_CR2_ABRMOD_FALLING_EDGE_TO_FALLING_EDGE = 0b01;

/** @brief 0x7F frame detection */
constexpr uint32_t USART_CR2_ABRMOD_HEX_7F = 0b10;

/** @brief 0x55 frame detection */
constexpr uint32_t USART_CR2_ABRMOD_HEX_55 = 0b11;

/** @} */

/**
 * @brief Auto baud rate enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Auto baud rate detection is disabled.
 * - 1: Auto baud rate detection is enabled.
 *
 * @warning If the USART does not support the auto baud rate feature, this bit is reserved and must be kept at reset
 *          value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR2_ABREN = 1 << 20;

/**
 * @brief Most significant bit first
 *
 * This bit is set and cleared by software.
 *
 * - 0: data is transmitted/received with data bit 0 first, following the start bit.
 * - 1: data is transmitted/received with the MSB (bit 7/8) first, following the start bit.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR2_MSBFIRST = 1 << 19;

/**
 * @brief Binary data inversion
 *
 * This bit is set and cleared by software.
 *
 * - 0: Logical data from the data register are send/received in positive/direct logic. (1 = H, 0 = L)
 * - 1: Logical data from the data register are send/received in negative/inverse logic. (1 = L, 0 = H).
 *
 * The parity bit is also inverted.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR2_DATAINV = 1 << 18;

/**
 * @brief TX pin active level inversion
 *
 * This bit is set and cleared by software.
 *
 * - 0: TX pin signal works using the standard logic levels (VDD = 1/idle, GND = 0/mark)
 * - 1: TX pin signal values are inverted (VDD = 0/mark, GND = 1/idle).
 *
 * This enables the use of an external inverter on the TX line.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR2_TXINV = 1 << 17;

/**
 * @brief RX pin active level inversion
 *
 * This bit is set and cleared by software.
 *
 * - 0: RX pin signal works using the standard logic levels (VDD = 1/idle, GND = 0/mark)
 * - 1: RX pin signal values are inverted (VDD = 0/mark, GND = 1/idle).
 *
 * This enables the use of an external inverter on the RX line.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR2_RXINV = 1 << 16;

/**
 * @brief Swap TX/RX pins
 *
 * This bit is set and cleared by software.
 *
 * - 0: TX/RX pins are used as defined in standard pinout
 * - 1: The TX and RX pins functions are swapped. This enables to work in the case of a cross-wired connection to
 *      another UART.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
*/
constexpr uint32_t USART_CR2_SWAP = 1 << 15;

/**
 * @brief LIN mode enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: LIN mode disabled
 * - 1: LIN mode enabled
 *
 * The LIN mode enables the capability to send LIN synchronous breaks (13 low bits) using the SBKRQ bit in the USART_CR1
 * register, and to detect LIN Sync breaks.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 * @warning If the USART does not support LIN mode, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_CR2_LINEN = 1 << 14;

/** @defgroup usart_stop STM32C092RC USART Stop bit (STOP) settings
 *  Settings for the STOP bitfield of the USART_CR2 register layout.
 *  @{
 */

/**
 * @brief Stop bits
 *
 * These bits are used for programming the stop bits.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR2_STOP = GENMASK32(13, 12);

/** @brief 1 stop bit */
constexpr uint32_t USART_CR2_STOP_BIT_ONE = 0b00;

/** @brief 0.5 stop bit */
constexpr uint32_t USART_CR2_STOP_BIT_ZERO_POINT_FIVE = 0b01;

/** @brief 2 stop bits */
constexpr uint32_t USART_CR2_STOP_BIT_TWO = 0b10;

/** @brief 1.5 stop bits */
constexpr uint32_t USART_CR2_STOP_BIT_ONE_POINT_FIVE = 0b11;

/** @} */

/**
 * @brief Clock enable
 *
 * This bit enables the user to enable the CK pin.
 *
 * - 0: CK pin disabled
 * - 1: CK pin enabled
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If neither synchronous mode nor smartcard mode is supported, this bit is reserved and must be kept at reset
 *          value. Refer to \rm0490{745}.
 *
 * @warning In smartcard mode, in order to provide correctly the CK clock to the smartcard, the steps below must be
 *          respected:
 *          - UE = 0
 *          - SCEN = 1
 *          - GTPR configuration
 *          - CLKEN = 1
 *          - UE = 1
 */
constexpr uint32_t USART_CR2_CLKEN = 1 << 11;

/**
 * @brief Clock polarity
 *
 * This bit enables the user to select the polarity of the clock output on the CK pin in synchronous mode. It works in
 * conjunction with the CPHA bit to produce the desired clock/data relationship
 *
 * - 0: Steady low value on CK pin outside transmission window
 * - 1: Steady high value on CK pin outside transmission window
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If synchronous mode is not supported, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 *
 * @warning This bit should not be written while the transmitter is enabled.
 */
constexpr uint32_t USART_CR2_CPOL = 1 << 10;

/**
 * @brief Clock phase
 *
 * This bit is used to select the phase of the clock output on the CK pin in synchronous mode. It works conjunction with
 * the CPOL bit to produce the desired clock/data relationship; visual figures located in \rm0490{760,761}
 *
 * - 0: The first clock transition is the first data capture edge
 * - 1: The second clock transition is the first data capture edge
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If synchronous mode is not supported, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 *
 * @warning This bit should not be written while the transmitter is enabled.
 */
constexpr uint32_t USART_CR2_CPHA = 1 << 9;

/**
 * @brief Last bit clock pulse
 *
 * This bit is used to select whether the clock pulse associated with the last data bit transmitted (MSB) has to be
 * output on the CK pin in synchronous mode.
 *
 * - 0: The clock pulse of the last data bit is not output to the CK pin
 * - 1: The clock pulse of the last data bit is output to the CK pin
 *
 * @warning The last bit is the 7th or 8th or 9th data bit transmitted depending on the 7 or 8 or 9 bit format selected
 *          by the M bit in the USART_CR1 register.
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If synchronous mode is not supported, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 *
 * @warning This bit should not be written while the transmitter is enabled.
 */
constexpr uint32_t USART_CR2_LBCL = 1 << 8;

/**
 * @brief LIN break detection interrupt enable
 *
 * Break interrupt mask (break detection using break delimiter).
 *
 * - 0: Interrupt is inhibited
 * - 1: An interrupt is generated whenever LBDF = 1 in the USART_ISR register
 *
 * @warning If LIN mode is not supported, this bit is reserved and must be kept at reset value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR2_LBDIE = 1 << 6;

/**
 * @brief LIN break detection length
 *
 * This bit is for selection between 11 bit or 10 bit break detection.
 *
 * - 0: 10-bit break detection
 * - 1: 11-bit break detection
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If LIN mode is not supported, this bit is reserved and must be kept at reset value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR2_LBDL = 1 << 5;

/**
 * @brief 7-bit address detection/4-bit address detection
 *
 * This bit is for selection between 4-bit address detection or 7-bit address detection.
 *
 * - 0: 4-bit address detection
 * - 1: 7-bit address detection (in 8-bit data mode)
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning In 7-bit and 9-bit data modes, the address detection is done on 6-bit and 8-bit address (ADD[5:0] and
 *          ADD[7:0]) respectively.
 */
constexpr uint32_t USART_CR2_ADDM7 = 1 << 4;

/**
 * @brief NSS pin enable
 *
 * When the DIS_NSS bit is set, the NSS pin input is ignored.
 *
 * - 0: SPI slave selection depends on NSS input pin.
 * - 1: SPI slave is always selected and NSS input pin is ignored.
 *
 * @warning When SPI slave mode is not supported, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_CR2_DIS_NSS = 1 << 3;

/**
 * @brief Synchronous slave mode enable
 *
 * When the SLVEN bit is set, the synchronous slave mode is enabled.
 *
 * - 0: Slave mode disabled.
 * - 1: Slave mode enabled.
 *
 * @warning When SPI slave mode is not supported, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_CR2_SLVEN = 1 << 0;

/** @} */

/** @defgroup usart_cr3 STM32C092RC USART_CR3 register layout
 *  Register layout for USART_CR3.
 *  @see \rm0490{806,810}
 *  @{
 */

/** @defgroup usart_txftcfg STM32C092RC USART TXFIFO threshold configuration
 *  Settings for the TXFTCFG bitfield of the USART_CR3 register layout.
 *  @{
 */

/** @brief TXFIFO threshold configuration */
constexpr uint32_t USART_CR3_TXFTCFG = GENMASK32(31, 29);

/** @brief TXFIFO reaches 1/8 of its depth */
constexpr uint32_t USART_CR3_TXFTCFG_1_DIV_8 = 0b000;

/** @brief TXFIFO reaches 1/4 of its depth */
constexpr uint32_t USART_CR3_TXFTCFG_1_DIV_4 = 0b001;

/** @brief TXFIFO reaches 1/2 of its depth */
constexpr uint32_t USART_CR3_TXFTCFG_1_DIV_2 = 0b010;

/** @brief TXFIFO reaches 3/4 of its depth */
constexpr uint32_t USART_CR3_TXFTCFG_3_DIV_4 = 0b011;

/** @brief TXFIFO reaches 7/8 of its depth */
constexpr uint32_t USART_CR3_TXFTCFG_7_DIV_8 = 0b100;

/** @brief TXFIFO becomes empty */
constexpr uint32_t USART_CR3_TXFTCFG_EMPTY = 0b101;

/** @} */

/**
 * @brief RXFIFO threshold interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when Receive FIFO reaches the threshold programmed in RXFTCFG.
 */
constexpr uint32_t USART_CR3_RXFTIE = 1 << 28;

/** @defgroup usart_rxftcfg STM32C092RC USART RXFIFO threshold configuration
 *  Settings for the RXFTCFG bitfield of the USART_CR3 register layout.
 *  @{
 */

/** @brief Receive FIFO threshold configuration */
constexpr uint32_t USART_CR3_RXFTCFG = GENMASK32(27, 25);

/** @brief Receive FIFO reaches 1/8 of its depth */
constexpr uint32_t USART_CR3_RXFTCFG_1_DIV_8 = 0b000;

/** @brief Receive FIFO reaches 1/4 of its depth */
constexpr uint32_t USART_CR3_RXFTCFG_1_DIV_4 = 0b001;

/** @brief Receive FIFO reaches 1/2 of its depth */
constexpr uint32_t USART_CR3_RXFTCFG_1_DIV_2 = 0b010;

/** @brief Receive FIFO reaches 3/4 of its depth */
constexpr uint32_t USART_CR3_RXFTCFG_3_DIV_4 = 0b011;

/** @brief Receive FIFO reaches 7/8 of its depth */
constexpr uint32_t USART_CR3_RXFTCFG_7_DIV_8 = 0b100;

/** @brief Receive FIFO becomes full */
constexpr uint32_t USART_CR3_RXFTCFG_FULL = 0b101;

/** @} */

/**
 * @brief Transmission complete before guard time, interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever TCBGT=1 in the USART_ISR register
 *
 * @warning If the USART does not support the smartcard mode, this bit is reserved and must be kept at reset value.
 *          Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_TCBGTIE = 1 << 24;

/**
 * @brief TXFIFO threshold interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when TXFIFO reaches the threshold programmed in TXFTCFG.
 */
constexpr uint32_t USART_CR3_TXFTIE = 1 << 23;

/**
 * @brief Wake-up from low-power mode interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever WUF = 1 in the USART_ISR register
 *
 * @warning WUFIE must be set before entering in low-power mode.
 *
 * @warning If the USART does not support the wake-up from Stop feature, this bit is reserved and must be kept at reset
 *          value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_WUFIE = 1 << 22;

/** @defgroup usart_wus STM32C092RC USART Wake-up from low-power mode interrupt flag selection (WUS) settings
 *  Settings for the WUS bitfield of the USART_CR3 register layout.
 *  @{
 */

/**
 * @brief This bitfield specifies the event which activates the WUF (wake-up from low-power mode flag).
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the USART does not support the wake-up from Stop feature, this bit is reserved and must be kept at reset
 *          value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_WUS = GENMASK32(21, 20);

/** @brief WUF active on address match (as defined by ADD[7:0] and ADDM7) */
constexpr uint32_t USART_CR3_WUS_ADDR_MATCH = 0b00;

/** @brief WUF active on start bit detection */
constexpr uint32_t USART_CR3_WUS_START_BIT = 0b10;

/** @brief WUF active on RXNE/RXFNE. */
constexpr uint32_t USART_CR3_WUS_RXNE_RXFNE = 0b11;

/** @} */

/**
 * @brief Smartcard auto-retry count
 *
 * This bitfield specifies the number of retries for transmission and reception in smartcard mode.
 *
 * In transmission mode, it specifies the number of automatic retransmission retries, before generating a transmission
 * error (FE bit set).
 *
 * In reception mode, it specifies the number or erroneous reception trials, before generating a reception error
 * (RXNE/RXFNE and PE bits set).
 *
 * @warning This bitfield must be programmed only when the USART is disabled (UE = 0).
 *
 * @warning When the USART is enabled (UE = 1), this bitfield may only be written to 0x0, in order to stop
            retransmission.
 *
 * - 0x0:        retransmission disabled - No automatic retransmission in transmit mode.
 * - 0x1 to 0x7: number of automatic retransmission attempts (before signaling error)
 *
 * @warning If smartcard mode is not supported, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_CR3_SCARCNT = GENMASK32(19, 17);

/**
 * @brief Driver enable polarity selection
 *
 * - 0: DE signal is active high.
 * - 1: DE signal is active low.
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the Driver Enable feature is not supported, this bit is reserved and must be kept at reset value. Refer
 *          to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_DEP = 1 << 15;

/**
 * @brief Driver enable mode
 *
 * This bit enables the user to activate the external transceiver control, through the DE signal.
 *
 * - 0: DE function is disabled.
 * - 1: DE function is enabled. The DE signal is output on the RTS pin.
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the Driver Enable feature is not supported, this bit is reserved and must be kept at reset value. Refer
 *          to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_DEM = 1 << 14;

/**
 * @brief DMA Disable on reception error
 *
 * - 0: DMA is not disabled in case of reception error. The corresponding error flag is set but RXNE is kept 0
 *      preventing from overrun. As a consequence, the DMA request is not asserted, so the erroneous data is not
 *      transferred (no DMA request), but next correct received data is transferred (used for smartcard mode).
 *
 *  - 1: DMA is disabled following a reception error. The corresponding error flag is set, as well as RXNE. The DMA
 *       request is masked until the error flag is cleared. This means that the software must first disable the DMA
 *       request (DMAR = 0) or clear RXNE/RXFNE is case FIFO mode is enabled) before clearing the error flag.
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @note    The reception errors are: parity error, framing error or noise error.
 */
constexpr uint32_t USART_CR3_DDRE = 1 << 13;

/**
 * @brief Overrun disable
 *
 * This bit is used to disable the receive overrun detection.
 *
 * - 0: Overrun Error Flag, ORE, is set when received data is not read before receiving new data.
 *
 * - 1: Overrun functionality is disabled. If new data is received while the RXNE flag is still set the ORE flag is not
 *      set and the new received data overwrites the previous content of the USART_RDR register. When FIFO mode is
 *      enabled, the RXFIFO is bypassed and data is written directly in USART_RDR register. Even when FIFO management is
 *      enabled, the RXNE flag is to be used.
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @note    This control bit enables checking the communication flow w/o reading the data
 */
constexpr uint32_t USART_CR3_OVRDIS = 1 << 12;

/**
 * @brief One sample bit method enable
 *
 * This bit enables the user to select the sample method. When the one sample bit method is selected the noise detection
 * flag (NE) is disabled.
 *
 * - 0: Three sample bit method
 * - 1: One sample bit method
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR3_ONEBIT = 1 << 11;

/**
 * @brief CTS interrupt enable
 *
 * - 0: Interrupt is inhibited
 * - 1: An interrupt is generated whenever CTSIF = 1 in the USART_ISR register
 *
 * @warning If the hardware flow control feature is not supported, this bit is reserved and must be kept at reset value.
 *          Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_CTSIE = 1 << 10;

/**
 * @brief CTS enable
 *
 * - 0: CTS hardware flow control disabled
 * - 1: CTS mode enabled, data is only transmitted when the CTS input is deasserted (tied to 0).
 *
 * @note If the CTS input is asserted while data is being transmitted, then the transmission is completed before
 *       stopping. If data is written into the data register while CTS is asserted, the transmission is postponed until
 *       CTS is deasserted.
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the hardware flow control feature is not supported, this bit is reserved and must be kept at reset value.
 *          Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_CTSE = 1 << 9;

/**
 * @brief RTS enable
 *
 * - 0: RTS hardware flow control disabled
 * - 1: RTS output enabled, data is only requested when there is space in the receive buffer. The transmission of data
 *      is expected to cease after the current character has been transmitted.
 *
 * The RTS output is deasserted (pulled to 0) when data can be received.
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the hardware flow control feature is not supported, this bit is reserved and must be kept at reset value.
 *          Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_RTSE = 1 << 8;

/**
 * @brief DMA enable transmitter
 *
 * This bit is set/reset by software.
 *
 * - 1: DMA mode is enabled for transmission
 * - 0: DMA mode is disabled for transmission
 */
constexpr uint32_t USART_CR3_DMAT = 1 << 7;

/**
 * @brief DMA enable receiver
 *
 * This bit is set/reset by software.
 *
 * - 1: DMA mode is enabled for reception
 * - 0: DMA mode is disabled for reception
 */
constexpr uint32_t USART_CR3_DMAR = 1 << 6;

/**
 * @brief Smartcard mode enable
 *
 * This bit is used for enabling smartcard mode.
 *
 * - 0: Smartcard mode disabled
 * - 1: Smartcard mode enabled
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the USART does not support smartcard mode, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_CR3_SCEN = 1 << 5;

/**
 * @brief Smartcard NACK enable
 *
 * - 0: NACK transmission in case of parity error is disabled
 * - 1: NACK transmission during parity error is enabled
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 *
 * @warning If the USART does not support smartcard mode, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_CR3_NACK = 1 << 4;

/**
 * @brief Half-duplex selection
 *
 * Selection of single-wire half-duplex mode
 *
 * - 0: Half duplex mode is not selected
 * - 1: Half duplex mode is selected
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 */
constexpr uint32_t USART_CR3_HDSEL = 1 << 3;

/**
 * @brief IrDA low-power
 *
 * This bit is used for selecting between normal and low-power IrDA modes
 *
 * - 0: Normal mode
 * - 1: Low-power mode
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If IrDA mode is not supported, this bit is reserved and must be kept at reset value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_IRLP = 1 << 2;

/**
 * @brief IrDA mode enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: IrDA disabled
 * - 1: IrDA enabled
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 *
 * @warning If IrDA mode is not supported, this bit is reserved and must be kept at reset value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_CR3_IREN = 1 << 1;

/**
 * @brief Error interrupt enable
 *
 * Error Interrupt Enable Bit is required to enable interrupt generation in case of a framing error, overrun error noise
 * flag or SPI slave underrun error (FE = 1 or ORE = 1 or NE = 1 or UDR = 1 in the USART_ISR register).
 *
 * - 0: Interrupt inhibited
 * - 1: interrupt generated when FE = 1 or ORE = 1 or NE = 1 or UDR = 1 (in SPI slave mode) in the USART_ISR register.
 */
constexpr uint32_t USART_CR3_EIE = 1 << 0;

/** @} */

/** @defgroup usart_brr STM32C092RC USART baud rate register (USART_BRR) settings
 *  Settings for the BRR bitfield of the USART_BRR register layout.
 *  @{
 */

/**
 * @brief USART baud rate
 *
 * BRR[15:4]
 *   - BRR[15:4] = USARTDIV[15:4]
 *
 * BRR[3:0]
 *   - When OVER8 = 0, BRR[3:0] = USARTDIV[3:0].
 *   - When OVER8 = 1:
 *      BRR[2:0] = USARTDIV[3:0] shifted 1 bit to the right.
 *      BRR[3] must be kept cleared.
 *
 * @warning This register can only be written when the USART is disabled (UE = 0). It may be automatically updated by
 *          hardware in auto baud rate detection mode.
 */
constexpr uint32_t USART_BRR_BRR = GENMASK32(15, 0);

/** @} */

/** @defgroup usart_gtpr STM32C092RC USART_GTPR register layout
 *  Register layout for USART_GTPR.
 *  @see \rm0490{810,811}
 *  @{
 */

/**
 * @brief Guard time value
 *
 * This bitfield is used to program the Guard time value in terms of number of baud clock periods.
 * This is used in smartcard mode. The Transmission Complete flag is set after this guard time value.
 * This bitfield can only be written when the USART is disabled (UE = 0).
 *
 * @warning If smartcard mode is not supported, this bit is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_GTPR_GT = GENMASK32(15, 8);

/**
 * @brief Prescaler value
 *
 * In IrDA low-power and normal IrDA mode:
 *   - PSC[7:0] = IrDA normal and low-power baud rate
 *   - PSC[7:0] is used to program the prescaler for dividing the USART source clock to achieve the low-power frequency:
 *     the source clock is divided by the value given in the register (8 significant bits):
 *
 * In smartcard mode:
 *   - PSC[4:0] = Prescaler value
 *   - PSC[4:0] is used to program the prescaler for dividing the USART source clock to provide the smartcard clock. The
 *     value given in the register (5 significant bits) is multiplied by 2 to give the division factor of the source
 *     clock frequency:
 *
 *       - 00000: Reserved - do not program this value
 *       - 00001: Divides the source clock by 1 (IrDA mode) / by 2 (smartcard mode)
 *       - 00010: Divides the source clock by 2 (IrDA mode) / by 4 (smartcard mode)
 *       - 00011: Divides the source clock by 3 (IrDA mode) / by 6 (smartcard mode)
 *       - ...
 *       - 11111: Divides the source clock by 31 (IrDA mode) / by 62 (smartcard mode)
 *       - 0010 0000: Divides the source clock by 32 (IrDA mode)
 *       - ...
 *       - 1111 1111: Divides the source clock by 255 (IrDA mode)
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 *
 * @warning Bits [7:5] must be kept cleared if smartcard mode is used.
 *
 * @note    This bitfield is reserved and forced by hardware to ‘0’ when the smartcard and IrDA modes are not supported.
 *          Refer to \rm0490{811}.
 */
constexpr uint32_t USART_GTPR_PSC = GENMASK32(7, 0);

/** @} */

/** @defgroup usart_rtor STM32C092RC USART receiver timeout register (USART_RTOR) settings
 *  Register layout for USART_RTOR.
 *  @see \rm0490{811,812}
 *  @note RTOR can be written on-the-fly. If the new value is lower than or equal to the counter, the RTOF flag is set.
 *  @warning This register is reserved and forced by hardware to `0x00000000` when the Receiver timeout feature is not
 *           supported. Refer to \rm0490{745}.
 *  @{
 */

/**
 * @brief Block length
 *
 * This bitfield gives the Block length in smartcard T = 1 Reception. Its value equals the number of information
 * characters + the length of the Epilogue Field (1-LEC/2-CRC) - 1.
 *
 * Examples:
 *  - BLEN = 0: 0 information characters + LEC
 *  - BLEN = 1: 0 information characters + CRC
 *  - BLEN = 255: 254 information characters + CRC (total 256 characters))
 *
 * In smartcard mode, the Block length counter is reset when TXE = 0 (TXFE = 0 in case FIFO mode is enabled).
 *
 * This bitfield can be used also in other modes. In this case, the Block length counter is reset when RE = 0 (receiver
 * disabled) and/or when the EOBCF bit is written to 1.
 *
 * @note This value can be programmed after the start of the block reception (using the data from the LEN character in
 *       the Prologue Field). It must be programmed only once per received block.
 */
constexpr uint32_t USART_RTOR_BLEN = GENMASK32(31, 24);

/**
 * @brief Receiver timeout value
 *
 * This bitfield gives the Receiver timeout value in terms of number of bits during which there is no activity on the RX
 * line.
 *
 * In standard mode, the RTOF flag is set if, after the last received character, no new start bit is detected for more
 * than the RTO value.
 *
 * In smartcard mode, this value is used to implement the CWT and BWT. See smartcard chapter for more details. In the
 * standard, the CWT/BWT measurement is done starting from the start bit of the last received character.
 *
 * @warning This value must only be programmed once per received character.
 */
constexpr uint32_t USART_RTOR_RTO = GENMASK32(23, 0);

/** @} */

/** @defgroup usart_rqr STM32C092RC USART request register (USART_RQR) layout
 *  Register layout for `USART_RQR`.
 *  @see \rm0490{812,813}
 *  @{
 */

/**
 * @brief Transmit data flush request
 *
 * When FIFO mode is disabled, writing '1' to this bit sets the TXE flag. This enables to discard the transmit data.
 * This bit must be used only in smartcard mode, when data have not been sent due to errors (NACK) and the FE flag is
 * active in the USART_ISR register.
 *
 * When FIFO is enabled, TXFRQ bit is set to flush the whole FIFO. This sets the TXFE flag (Transmit FIFO empty, bit 23
 * in the USART_ISR register). Flushing the Transmit FIFO is supported in both UART and smartcard modes.
 *
 * @note    In FIFO mode, the TXFNF flag is reset during the flush request until TxFIFO is empty in order to ensure that
 *          no data are written in the data register.
 *
 * @warning If the USART does not support smartcard mode, this bit is reserved and must be kept at reset value.
 */
constexpr uint32_t USART_RQR_TXFRQ = 1 << 4;

/**
 * @brief Receive data flush request
 *
 * Writing 1 to this bit empties the entire receive FIFO i.e. clears the bit RXFNE.
 * This enables to discard the received data without reading them, and avoid an overrun condition.
 */
constexpr uint32_t USART_RQR_RXFRQ = 1 << 3;

/**
 * @brief Mute mode request
 *
 * Writing 1 to this bit puts the USART in mute mode and resets the RWU flag.
 */
constexpr uint32_t USART_RQR_MMRQ = 1 << 2;

/**
 * @brief Send break request
 *
 * Writing 1 to this bit sets the SBKF flag and request to send a BREAK on the line, as soon as the transmit machine is
 * available.
 *
 * @warning When the application needs to send the break character following all previously inserted data, including the
 *          ones not yet transmitted, the software should wait for the TXE flag assertion before setting the SBKRQ bit.
 */
constexpr uint32_t USART_RQR_SBKRQ = 1 << 1;

/**
 * @brief Auto baud rate request
 *
 * Writing 1 to this bit resets the ABRF and ABRE flags in the USART_ISR and requests an automatic baud rate measurement
 * on the next received data frame.
 *
 * @note If the USART does not support the auto baud rate feature, this bit is reserved and must be kept at reset value.
 *       Refer to \rm0490{745}.
 */
constexpr uint32_t USART_RQR_ABRRQ = 1 << 0;

/** @} */

/** @defgroup usart_isr STM32C092RC USART interrupt and status register (USART_ISR)
 *  Register layout for `USART_ISR`.
 *  @see \rm0490{813,819}
 *  @{
 */

/**
 * @brief TXFIFO threshold flag
 *
 * This bit is set by hardware when the TXFIFO reaches the threshold programmed in TXFTCFG of USART_CR3 register i.e.
 * the TXFIFO contains TXFTCFG empty locations. An interrupt is generated if the TXFTIE bit = 1 (bit 31) in the
 * USART_CR3 register.
 *
 * - 0: TXFIFO does not reach the programmed threshold.
 * - 1: TXFIFO reached the programmed threshold
 */
constexpr uint32_t USART_ISR_TXFT = 1 << 27;

/**
 * @brief RXFIFO threshold flag
 *
 * This bit is set by hardware when the threshold programmed in RXFTCFG in USART_CR3 register is reached. This means
 * that there are (RXFTCFG - 1) data in the Receive FIFO and one data in the USART_RDR register. An interrupt is
 * generated if the RXFTIE bit = 1 (bit 27) in the USART_CR3 register.
 *
 * - 0: Receive FIFO does not reach the programmed threshold.
 * - 1: Receive FIFO reached the programmed threshold.
 *
 * @note When the RXFTCFG threshold is configured to ‘101’, RXFT flag is set if 16 data are available i.e. 15 data in
 *       the RXFIFO and 1 data in the USART_RDR. Consequently, the 17th received data does not cause an overrun error.
 *       The overrun error occurs after receiving the 18th data.
 */
constexpr uint32_t USART_ISR_RXFT = 1 << 26;

/**
 * @brief Transmission complete before guard time flag
 *
 * This bit is set when the last data written in the USART_TDR has been transmitted correctly out of the shift register.
 *
 * It is set by hardware in smartcard mode, if the transmission of a frame containing data is complete and if the
 * smartcard did not send back any NACK. An interrupt is generated if TCBGTIE = 1 in the USART_CR3 register.
 *
 * This bit is cleared by software, by writing 1 to the TCBGTCF in the USART_ICR register or by a write to the USART_TDR
 * register.
 *
 * - 0: Transmission is not complete or transmission is complete unsuccessfully (i.e. a NACK is received from the card)
 * - 1: Transmission is complete successfully (before Guard time completion and there is no NACK from the smart card).
 *
 * @note If the USART does not support the smartcard mode, this bit is reserved and kept at reset value. If the USART
 *       supports the smartcard mode and the smartcard mode is enabled, the TCBGT reset value is '1'. Refer to
 *       \rm0490{745}.
 */
constexpr uint32_t USART_ISR_TCBGT = 1 << 25;

/**
 * @brief RXFIFO full
 *
 * This bit is set by hardware when the number of received data corresponds to RXFIFO size + 1 (RXFIFO full + 1 data in
 * the USART_RDR register.
 *
 * An interrupt is generated if the RXFFIE bit = 1 in the USART_CR1 register.
 *
 * - 0: RXFIFO not full.
 * - 1: RXFIFO Full.
 */
constexpr uint32_t USART_ISR_RXFF = 1 << 24;

/**
 * @brief TXFIFO empty
 *
 * This bit is set by hardware when TXFIFO is empty. When the TXFIFO contains at least one data, this flag is cleared.
 * The TXFE flag can also be set by writing 1 to the bit TXFRQ (bit 4) in the USART_RQR register.
 *
 * An interrupt is generated if the TXFEIE bit = 1 (bit 30) in the USART_CR1 register.
 *
 * - 0: TXFIFO not empty.
 * - 1: TXFIFO empty.
 */
constexpr uint32_t USART_ISR_TXFE = 1 << 23;

/**
 * @brief Receive enable acknowledge flag
 *
 * This bit is set/reset by hardware, when the Receive Enable value is taken into account by the USART.
 * It can be used to verify that the USART is ready for reception before entering low-power mode.
 *
 * @warning If the USART does not support the wake-up from Stop feature, this bit is reserved and kept at reset value.
 *          Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ISR_REACK = 1 << 22;

/**
 * @brief Transmit enable acknowledge flag
 *
 * This bit is set/reset by hardware, when the Transmit Enable value is taken into account by the USART.
 *
 * It can be used when an idle frame request is generated by writing TE = 0, followed by TE = 1 in the USART_CR1
 * register, in order to respect the TE = 0 minimum period.
 */
constexpr uint32_t USART_ISR_TEACK = 1 << 21;

/**
 * @brief Wake-up from low-power mode flag
 *
 * This bit is set by hardware, when a wake-up event is detected. The event is defined by the WUS bitfield. It is
 * cleared by software, writing a 1 to the WUCF in the USART_ICR register.
 *
 * An interrupt is generated if WUFIE = 1 in the USART_CR3 register.
 *
 * @note When UESM is cleared, WUF flag is also cleared.
 *
 * @warning If the USART does not support the wake-up from Stop feature, this bit is reserved and kept at reset value.
 *          Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ISR_WUF = 1 << 20;

/**
 * @brief Receiver wake-up from mute mode
 *
 * This bit indicates if the USART is in mute mode. It is cleared/set by hardware when a wake-up/mute sequence is
 * recognized. The mute mode control sequence (address or IDLE) is selected by the WAKE bit in the USART_CR1 register.
 *
 * When wake-up on IDLE mode is selected, this bit can only be set by software, writing 1 to the MMRQ bit in the
 * USART_RQR register.
 *
 * - 0: Receiver in active mode
 * - 1: Receiver in mute mode
 *
 * @note If the USART does not support the wake-up from Stop feature, this bit is reserved and kept at reset value.
 *       Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ISR_RWU = 1 << 19;

/**
 * @brief Send break flag
 *
 * This bit indicates that a send break character was requested. It is set by software, by writing 1 to the SBKRQ bit in
 * the USART_CR3 register. It is automatically reset by hardware during the stop bit of break transmission.
 *
 * - 0: Break character transmitted
 * - 1: Break character requested by setting SBKRQ bit in USART_RQR register
 */
constexpr uint32_t USART_ISR_SBKF = 1 << 18;

/**
 * @brief Character match flag
 *
 * This bit is set by hardware, when a the character defined by ADD[7:0] is received. It is cleared by software, writing
 * 1 to the CMCF in the USART_ICR register.
 *
 * An interrupt is generated if CMIE = 1in the USART_CR1 register.
 *
 * - 0: No Character match detected
 * - 1: Character Match detected
 */
constexpr uint32_t USART_ISR_CMF = 1 << 17;

/**
 * @brief Busy flag
 *
 * This bit is set and reset by hardware. It is active when a communication is ongoing on the RX line (successful start
 * bit detected). It is reset at the end of the reception (successful or not).
 *
 * - 0: USART is idle (no reception)
 * - 1: Reception on going
 */
constexpr uint32_t USART_ISR_BUSY = 1 << 16;

/**
 * @brief Auto baud rate flag
 *
 * This bit is set by hardware when the automatic baud rate has been set (RXFNE is also set, generating an interrupt if
 * RXFNEIE = 1) or when the auto baud rate operation was completed without success (ABRE = 1) (ABRE, RXFNE and FE are
 * also set in this case)
 *
 * It is cleared by software, in order to request a new auto baud rate detection, by writing 1 to the ABRRQ in the
 * USART_RQR register.
 *
 * @warning If the USART does not support the auto baud rate feature, this bit is reserved and kept at reset value.
 */
constexpr uint32_t USART_ISR_ABRF = 1 << 15;

/**
 * @brief Auto baud rate error
 *
 * This bit is set by hardware if the baud rate measurement failed (baud rate out of range or character comparison
 * failed)
 *
 * It is cleared by software, by writing 1 to the ABRRQ bit in the USART_RQR register.
 *
 * @note If the USART does not support the auto baud rate feature, this bit is reserved and kept at reset value.
 */
constexpr uint32_t USART_ISR_ABRE = 1 << 14;

/**
 * @brief SPI slave underrun error flag
 *
 * In slave transmission mode, this flag is set when the first clock pulse for data transmission appears while the
 * software has not yet loaded any value into USART_TDR. This flag is reset by setting UDRCF bit in the USART_ICR
 * register.
 *
 * - 0: No underrun error
 * - 1: underrun error
 *
 * @note If the USART does not support the SPI slave mode, this bit is reserved and kept at reset value. Refer to
 *       \rm0490{745}.
 */
constexpr uint32_t USART_ISR_UDR = 1 << 13;

/**
 * @brief End of block flag
 *
 * This bit is set by hardware when a complete block has been received (for example T = 1 smartcard mode). The detection
 * is done when the number of received bytes (from the start of the block, including the prologue) is equal or greater
 * than BLEN + 4.
 *
 * An interrupt is generated if the EOBIE = 1 in the USART_CR1 register.
 *
 * It is cleared by software, writing 1 to the EOBCF in the USART_ICR register.
 *
 * - 0: End of Block not reached
 * - 1: End of Block (number of characters) reached
 *
 * @note If smartcard mode is not supported, this bit is reserved and kept at reset value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ISR_EOBF = 1 << 12;

/**
 * @brief Receiver timeout
 *
 * This bit is set by hardware when the timeout value, programmed in the RTOR register has lapsed, without any
 * communication. It is cleared by software, writing 1 to the RTOCF bit in the USART_ICR register.
 *
 * An interrupt is generated if RTOIE = 1 in the @ref usart_cr2.
 *
 * In smartcard mode, the timeout corresponds to the CWT or BWT timings.
 *
 * - 0: Timeout value not reached
 * - 1: Timeout value reached without any data reception
 *
 * @note If a time equal to the value programmed in RTOR register separates 2 characters, RTOF is not set. If this time
 *       exceeds this value + 2 sample times (2/16 or 2/8, depending on the oversampling method), RTOF flag is set.
 *
 * @note The counter counts even if RE = 0 but RTOF is set only when RE = 1. If the timeout has already elapsed when RE
 *       is set, then RTOF is set.
 *
 * @warning If the USART does not support the Receiver timeout feature, this bit is reserved and kept at reset value.
 */
constexpr uint32_t USART_ISR_RTOF = 1 << 11;

/**
 * @brief CTS flag
 *
 * This bit is set/reset by hardware. It is an inverted copy of the status of the CTS input pin.
 *
 * - 0: CTS line set
 * - 1: CTS line reset
 *
 * @warning If the hardware flow control feature is not supported, this bit is reserved and kept at reset value.
 */
constexpr uint32_t USART_ISR_CTS = 1 << 10;

/**
 * @brief CTS interrupt flag
 *
 * This bit is set by hardware when the CTS input toggles, if the CTSE bit is set. It is cleared by software, by writing
 * 1 to the CTSCF bit in the USART_ICR register.
 *
 * An interrupt is generated if CTSIE = 1 in the USART_CR3 register.
 *
 * - 0: No change occurred on the CTS status line
 * - 1: A change occurred on the CTS status line
 *
 * @warning If the hardware flow control feature is not supported, this bit is reserved and kept at reset value.
 */
constexpr uint32_t USART_ISR_CTSIF = 1 << 9;

/**
 * @brief LIN break detection flag
 *
 * This bit is set by hardware when the LIN break is detected. It is cleared by software, by writing 1 to the LBDCF in
 * the USART_ICR.
 *
 * An interrupt is generated if LBDIE = 1 in the USART_CR2 register.
 *
 * - 0: LIN Break not detected
 * - 1: LIN break detected
 *
 * @warning If the USART does not support LIN mode, this bit is reserved and kept at reset value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ISR_LBDF = 1 << 8;

/**
 * @brief TXFIFO not full
 *
 * TXFNF is set by hardware when TXFIFO is not full meaning that data can be written in the USART_TDR. Every write
 * operation to the USART_TDR places the data in the TXFIFO.
 *
 * This flag remains set until the TXFIFO is full. When the TXFIFO is full, this flag is cleared indicating that data
 * can not be written into the USART_TDR.
 *
 * An interrupt is generated if the TXFNFIE bit =1 in the USART_CR1 register.
 *
 * - 0: Transmit FIFO is full
 * - 1: Transmit FIFO is not full
 *
 * @note The TXFNF is kept reset during the flush request until TXFIFO is empty. After sending the flush request (by
 *       setting TXFRQ bit), the flag TXFNF should be checked prior to writing in TXFIFO (TXFNF and TXFE are set at the
 *       same time).
 *
 * @note This bit is used during single buffer transmission.
 */
constexpr uint32_t USART_ISR_TXFNF = 1 << 7;

/**
 * @brief Transmission complete
 *
 * This bit indicates that the last data written in the USART_TDR has been transmitted out of the shift register.
 * It is set by hardware when the transmission of a frame containing data is complete and when TXFE is set.
 *
 * An interrupt is generated if TCIE = 1 in the USART_CR1 register.
 *
 * TC bit is is cleared by software, by writing 1 to the TCCF in the USART_ICR register or by a write to the USART_TDR
 * register.
 *
 * - 0: Transmission is not complete
 * - 1: Transmission is complete
 *
 * @note If TE bit is reset and no transmission is on going, the TC bit is immediately set.
 */
constexpr uint32_t USART_ISR_TC = 1 << 6;

/**
 * @brief RXFIFO not empty
 *
 * RXFNE bit is set by hardware when the RXFIFO is not empty, meaning that data can be read from the USART_RDR register.
 * Every read operation from the USART_RDR frees a location in the RXFIFO.
 *
 * RXFNE is cleared when the RXFIFO is empty. The RXFNE flag can also be cleared by writing 1 to the RXFRQ in the
 * USART_RQR register.
 *
 * An interrupt is generated if RXFNEIE = 1 in the USART_CR1 register.
 *
 * - 0: Data is not received
 * - 1: Received data is ready to be read.
 */
constexpr uint32_t USART_ISR_RXFNE = 1 << 5;

/**
 * @brief Idle line detected
 *
 * This bit is set by hardware when an Idle Line is detected. An interrupt is generated if IDLEIE = 1 in the USART_CR1
 * register. It is cleared by software, writing 1 to the IDLECF in the USART_ICR register.
 *
 * - 0: No Idle line is detected
 * - 1: Idle line is detected
 *
 * @note The IDLE bit is not set again until the RXFNE bit has been set (i.e. a new idle line occurs).
 * @note If mute mode is enabled (MME = 1), IDLE is set if the USART is not mute (RWU = 0), whatever the mute mode
 *       selected by the WAKE bit. If RWU = 1, IDLE is not set.
 */
constexpr uint32_t USART_ISR_IDLE = 1 << 4;

/**
 * @brief Overrun error
 *
 * This bit is set by hardware when the data currently being received in the shift register is ready to be transferred
 * into the USART_RDR register while RXFF = 1. It is cleared by a software, writing 1 to the ORECF, in the USART_ICR
 * register.
 *
 * An interrupt is generated if RXFNEIE = 1 in the USART_CR1 register, or EIE = 1 in the USART_CR3 register.
 *
 * - 0: No overrun error
 * - 1: Overrun error is detected
 *
 * @note When this bit is set, the USART_RDR register content is not lost but the shift register is overwritten. An
 *       interrupt is generated if the ORE flag is set during multi buffer communication if the EIE bit is set.
 *
 * @note This bit is permanently forced to 0 (no overrun detection) when the bit OVRDIS is set in the USART_CR3
 *       register.
 */
constexpr uint32_t USART_ISR_ORE = 1 << 3;

/**
 * @brief Noise detection flag
 *
 * This bit is set by hardware when noise is detected on a received frame. It is cleared by software, writing 1 to the
 * NECF bit in the USART_ICR register.
 *
 * - 0: No noise is detected
 * - 1: Noise is detected
 *
 * @note This bit does not generate an interrupt as it appears at the same time as the RXFNE bit which itself generates
 *       an interrupt. An interrupt is generated when the NE flag is set during multi buffer communication if the EIE
 *       bit is set.
 *
 * @note When the line is noise-free, the NE flag can be disabled by programming the ONEBIT bit to 1 to increase the
 *       USART tolerance to deviations (Refer to \rm0490{763}).
 *
 * @note This error is associated with the character in the USART_RDR.
 */
constexpr uint32_t USART_ISR_NE = 1 << 2;

/**
 * @brief Framing error
 *
 * This bit is set by hardware when a de-synchronization, excessive noise or a break character is detected. It is
 * cleared by software, writing 1 to the FECF bit in the USART_ICR register.
 *
 * When transmitting data in smartcard mode, this bit is set when the maximum number of transmit attempts is reached
 * without success (the card NACKs the data frame).
 *
 * An interrupt is generated if EIE = 1 in the USART_CR3 register.
 *
 * - 0: No Framing error is detected
 * -1: Framing error or break character is detected
 *
 * @note This error is associated with the character in the USART_RDR.
 */
constexpr uint32_t USART_ISR_FE = 1 << 1;

/**
 * @brief Parity error
 *
 * This bit is set by hardware when a parity error occurs in receiver mode. It is cleared by software, writing 1 to the
 * PECF in the USART_ICR register.
 *
 * An interrupt is generated if PEIE = 1 in the USART_CR1 register.
 *
 * - 0: No parity error
 * - 1: Parity error
 *
 * @note This error is associated with the character in the USART_RDR.
 */
constexpr uint32_t USART_ISR_PE = 1 << 0;

/** @} */

/** @defgroup usart_icr STM32C092RC USART interrupt flag clear register (USART_ICR)
 *  Register layout for `USART_ICR`.
 *  @see \rm0490{824,825}
 *  @{
 */

/**
 * @brief Wake-up from low-power mode clear flag
 *
 * Writing 1 to this bit clears the WUF flag in the USART_ISR register.
 *
 * @note If the USART does not support the wake-up from Stop feature, this bit is reserved and must be kept at reset
 *       value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ICR_WUCF = 1 << 20;

/**
 * @brief Character match clear flag
 *
 * Writing 1 to this bit clears the CMF flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_CMCF = 1 << 17;

/**
 * @brief SPI slave underrun clear flag
 *
 * Writing 1 to this bit clears the UDRF flag in the USART_ISR register.
 *
 * @note If the USART does not support SPI slave mode, this bit is reserved and must be kept at reset value. Refer to
 *       \rm0490{745}.
 */
constexpr uint32_t USART_ICR_UDRCF = 1 << 13;

/**
 * @brief End of block clear flag
 *
 * Writing 1 to this bit clears the EOBF flag in the USART_ISR register.
 *
 * @note If the USART does not support smartcard mode, this bit is reserved and must be kept at reset value. Refer to
 *       \rm0490{745}.
 */
constexpr uint32_t USART_ICR_EOBCF = 1 << 12;

/**
 * @brief Receiver timeout clear flag
 *
 * Writing 1 to this bit clears the RTOF flag in the USART_ISR register.
 *
 * @note If the USART does not support the Receiver timeout feature, this bit is reserved and must be kept at reset
 *       value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ICR_RTOCF = 1 << 11;

/**
 * @brief CTS clear flag
 *
 * Writing 1 to this bit clears the CTSIF flag in the USART_ISR register.
 *
 * @note If the hardware flow control feature is not supported, this bit is reserved and must be kept at reset value.
 *       Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ICR_CTSCF = 1 << 9;

/**
 * @brief LIN break detection clear flag
 *
 * Writing 1 to this bit clears the LBDF flag in the USART_ISR register.
 *
 * @note If LIN mode is not supported, this bit is reserved and must be kept at reset value. Refer to \rm0490{745}.
 */
constexpr uint32_t USART_ICR_LBDCF = 1 << 8;

/**
 * @brief Transmission complete before Guard time clear flag
 *
 * Writing 1 to this bit clears the TCBGT flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_TCBGTCF = 1 << 7;

/**
 * @brief Transmission complete clear flag
 *
 * Writing 1 to this bit clears the TC flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_TCCF = 1 << 6;

/**
 * @brief TXFIFO empty clear flag
 *
 * Writing 1 to this bit clears the TXFE flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_TXFECF = 1 << 5;

/**
 * @brief Idle line detected clear flag
 *
 * Writing 1 to this bit clears the IDLE flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_IDLECF = 1 << 4;

/**
 * @brief Overrun error clear flag
 *
 * Writing 1 to this bit clears the ORE flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_ORECF = 1 << 3;

/**
 * @brief Noise detected clear flag
 *
 * Writing 1 to this bit clears the NE flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_NECF = 1 << 2;

/**
 * @brief Framing error clear flag
 *
 * Writing 1 to this bit clears the FE flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_FECF = 1 << 1;

/**
 * @brief Parity error clear flag
 *
 * Writing 1 to this bit clears the PE flag in the USART_ISR register.
 */
constexpr uint32_t USART_ICR_PECF = 1 << 0;

/** @} */

/**
 * @brief USART receive data register (USART_RDR) Receive data value
 *
 * Contains the received data character.
 *
 * The RDR register provides the parallel interface between the input shift register and the internal bus (see
 * \rm0490{747})
 *
 * When receiving with the parity enabled, the value read in the MSB bit is the received parity bit.
 */
constexpr uint32_t USART_RDR_RDR = GENMASK32(8, 0);

/**
 * @brief USART transmit data register (USART_TDR) Transmit data value
 *
 * Contains the data character to be transmitted.
 *
 * The USART_TDR register provides the parallel interface between the internal bus and the output shift register (see
 * \rm0490{747}).
 *
 * When transmitting with the parity enabled (PCE bit set to 1 in the USART_CR1 register), the value written in the MSB
 * (bit 7 or bit 8 depending on the data length) has no effect because it is replaced by the parity.
 *
 * @warning This register must be written only when TXE/TXFNF = 1.
 */
constexpr uint32_t USART_TDR_TDR = GENMASK32(8, 0);

/** @defgroup usart_presc STM32C092RC USART prescaler register (USART_PRESC) register layout
 *  Register layout for `USART_PRESC`.
 *  @see \rm0490{827}
 *  @{
 */

/**
 * @brief Clock prescaler
 *
 * @note When PRESCALER is programmed with a value different of the allowed ones, programmed prescaler value is 1011
 *       i.e. input clock divided by 256.
 *
 * @warning If the prescaler is not supported, this bitfield is reserved and must be kept at reset value. Refer to
 *          \rm0490{745}.
 */
constexpr uint32_t USART_PRESC_PRESCALER = GENMASK32(3, 0);

/** @brief Input clock not divided */
constexpr uint32_t USART_PRESC_PRESCALER_1 = 0b0000;

/** @brief Input clock divided by 2 */
constexpr uint32_t USART_PRESC_PRESCALER_2 = 0b0001;

/** @brief Input clock divided by 4 */
constexpr uint32_t USART_PRESC_PRESCALER_4 = 0b0010;

/** @brief Input clock divided by 6 */
constexpr uint32_t USART_PRESC_PRESCALER_6 = 0b0011;

/** @brief Input clock divided by 8 */
constexpr uint32_t USART_PRESC_PRESCALER_8 = 0b0100;

/** @brief Input clock divided by 10 */
constexpr uint32_t USART_PRESC_PRESCALER_10 = 0b0101;

/** @brief Input clock divided by 12 */
constexpr uint32_t USART_PRESC_PRESCALER_12 = 0b0110;

/** @brief Input clock divided by 16 */
constexpr uint32_t USART_PRESC_PRESCALER_16 = 0b0111;

/** @brief Input clock divided by 32 */
constexpr uint32_t USART_PRESC_PRESCALER_32 = 0b1000;

/** @brief Input clock divided by 64 */
constexpr uint32_t USART_PRESC_PRESCALER_64 = 0b1001;

/** @brief Input clock divided by 128 */
constexpr uint32_t USART_PRESC_PRESCALER_128 = 0b1010;

/** @brief Input clock divided by 256 */
constexpr uint32_t USART_PRESC_PRESCALER_256 = 0b1011;

/** @} */
