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

/**
 * @file usart.h
 * @brief `STM32C092RC Universal synchronous receiver transmitter (USART)` MMIO addresses and register layouts
 * @see \rm0490{743}
 */

#pragma once

#include "common/mmio.h"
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

/** @brief USART control register 1 (USART_CR1) */
#define USART_CR1(base)	  ((base) + 0x00)

/** @brief USART control register 2 (USART_CR2) */
#define USART_CR2(base)	  ((base) + 0x04)

/** @brief USART control register 3 (USART_CR3) */
#define USART_CR3(base)	  ((base) + 0x08)

/** @brief USART baud rate register (USART_BRR) */
#define USART_BRR(base)	  ((base) + 0x0C)

/** @brief USART guard time and prescaler register (USART_GTPR) */
#define USART_GTPR(base)  ((base) + 0x10)

/** @brief USART receiver timeout register (USART_RTOR) */
#define USART_RTOR(base)  ((base) + 0x14)

/** @brief USART request register (USART_RQR) */
#define USART_RQR(base)	  ((base) + 0x18)

/** @brief USART interrupt and status register (USART_ISR) */
#define USART_ISR(base)	  ((base) + 0x1C)

/** @brief USART interrupt flag clear register (USART_ICR) */
#define USART_ICR(base)	  ((base) + 0x20)

/** @brief USART receive data register (USART_RDR) */
#define USART_RDR(base)	  ((base) + 0x24)

/** @brief USART transmit data register (USART_TDR) */
#define USART_TDR(base)	  ((base) + 0x28)

/** @brief USART prescaler register (USART_PRESC) */
#define USART_PRESC(base) ((base) + 0x2C)

/** @} */

/** @defgroup usart_cr1 STM32C092RC USART_CR1 register layout
 *  Register layout for USART_CR1
 *  @see \rm0490{795,798}
 *  @{
 */

/**
 * @brief RXFIFO full interrupt enable
 *
 * This bit is set and cleared by software.
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when RXFF = 1 in the USART_ISR register
 */
constexpr uint32_t USART_CR1_RXFFIE = UINT32_C(1) << 31;

/**
 * @brief TXFIFO empty interrupt enable
 *
 * This bit is set and cleared by software.
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when TXFE = 1 in the USART_ISR register
 */
constexpr uint32_t USART_CR1_TXFEIE = 1 << 30;

/**
 * @brief FIFO mode enable
 *
 * This bit is set and cleared by software.
 * - 0: FIFO mode is disabled.
 * - 1: FIFO mode is enabled.
 *
 * @warning This bitfield can only be written when the USART is disabled (UE = 0).
 * @warning FIFO must not be enabled in IrDA and LIN modes.
 * @note FIFO mode can be used on standard UART communication, in SPI master/slave mode and in smartcard modes only.
 */
constexpr uint32_t USART_CR1_FIFOEN = 1 << 29;

/**
 * @brief Word length
 *
 * This bit must be used in conjunction with bit 12 (M0) to determine the word length. It is set or cleared by software.
 * - M[1:0] = '00': 1 start bit, 8 Data bits, `n` Stop bit
 * - M[1:0] = '01': 1 start bit, 9 Data bits, `n` Stop bit
 * - M[1:0] = ‘10’: 1 start bit, 7 Data bits, `n` Stop bit
 *
 * @warning This bit can only be written when the USART is disabled (UE = 0).
 * @note In 7-bits data length mode, the smartcard mode, LIN master mode and auto baud rate (0x7F and 0x55 frames
 *       detection) are not supported.
 */
constexpr uint32_t USART_CR1_M1 = 1 << 28;

/**
 * @brief End-of-block interrupt enable
 *
 * This bit is set and cleared by software.
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when the EOBF flag is set in the USART_ISR register
 *
 * @warning If the USART does not support smartcard mode, this bit is reserved and must be kept at reset value. Refer to
 * \rm0490{745}.
 */
constexpr uint32_t USART_CR1_EOBIE = 1 << 27;

/**
 * @brief Receiver timeout interrupt enable
 *
 * This bit is set and cleared by software.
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
 * and DEAT times have both elapsed.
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
 * @warning  In LIN, IrDA and smartcard modes, this bit must be kept cleared.
 */
constexpr uint32_t USART_CR1_OVER8 = 1 << 15;

/**
 * @brief Character match interrupt enable
 *
 * This bit is set and cleared by software.
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated when the CMF bit is set in the USART_ISR register.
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
 * This bit is used in conjunction with bit 28 (M1) to determine the word length. It is set or cleared by software
 * (refer to bit 28 (M1)description).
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
 * - 1: USART interrupt generated whenever PE = 1 in the USART_ISR register
 */
constexpr uint32_t USART_CR1_PEIE = 1 << 8;

/**
 * @brief TXFIFO not-full interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever TXFNF = 1 in the USART_ISR register
 */
constexpr uint32_t USART_CR1_TXFNFIE = 1 << 7;

/**
 * @brief Transmission complete interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever TC = 1 in the USART_ISR register
 */
constexpr uint32_t USART_CR1_TCIE = 1 << 6;

/**
 * @brief RXFIFO not empty interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever ORE = 1 or RXFNE = 1 in the USART_ISR register
 */
constexpr uint32_t USART_CR1_RXFNEIE = 1 << 5;

/**
 * @brief IDLE interrupt enable
 *
 * This bit is set and cleared by software.
 *
 * - 0: Interrupt inhibited
 * - 1: USART interrupt generated whenever IDLE = 1 in the USART_ISR register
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
 *  Register layout for USART_CR2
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
 * @warning If DATAINV = 1 and/or MSBFIRST = 1 the patterns must be the same on the line, for example 0xAA for MSBFIRST)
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

constexpr uint32_t USART_CR2_LINEN = 1 << 14;

constexpr uint32_t USART_CR2_STOP		      = GENMASK32(13, 12);
constexpr uint32_t USART_CR2_STOP_BIT_ONE	      = 0b00;
constexpr uint32_t USART_CR2_STOP_BIT_ZERO_POINT_FIVE = 0b01;
constexpr uint32_t USART_CR2_STOP_BIT_TWO	      = 0b10;
constexpr uint32_t USART_CR2_STOP_BIT_ONE_POINT_FIVE  = 0b11;

constexpr uint32_t USART_CR2_CLKEN   = 1 << 11;
constexpr uint32_t USART_CR2_CPOL    = 1 << 10;
constexpr uint32_t USART_CR2_CPHA    = 1 << 9;
constexpr uint32_t USART_CR2_LBCL    = 1 << 8;
constexpr uint32_t USART_CR2_LBDIE   = 1 << 6;
constexpr uint32_t USART_CR2_LBDL    = 1 << 5;
constexpr uint32_t USART_CR2_ADDM7   = 1 << 4;
constexpr uint32_t USART_CR2_DIS_NSS = 1 << 3;
constexpr uint32_t USART_CR2_SLVEN   = 1 << 0;

// ----------------------------------------------------------------------------------------
// USART control register 3 (USART_CR3) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_CR3_TXFTCFG	     = GENMASK32(31, 29);
constexpr uint32_t USART_CR3_TXFTCFG_1_DIV_8 = 0b000;
constexpr uint32_t USART_CR3_TXFTCFG_1_DIV_4 = 0b001;
constexpr uint32_t USART_CR3_TXFTCFG_1_DIV_2 = 0b010;
constexpr uint32_t USART_CR3_TXFTCFG_3_DIV_4 = 0b011;
constexpr uint32_t USART_CR3_TXFTCFG_7_DIV_8 = 0b100;
constexpr uint32_t USART_CR3_TXFTCFG_EMPTY   = 0b101;

constexpr uint32_t USART_CR3_RXFTIE = 1 << 28;

constexpr uint32_t USART_CR3_RXFTCFG	     = GENMASK32(27, 25);
constexpr uint32_t USART_CR3_RXFTCFG_1_DIV_8 = 0b000;
constexpr uint32_t USART_CR3_RXFTCFG_1_DIV_4 = 0b001;
constexpr uint32_t USART_CR3_RXFTCFG_1_DIV_2 = 0b010;
constexpr uint32_t USART_CR3_RXFTCFG_3_DIV_4 = 0b011;
constexpr uint32_t USART_CR3_RXFTCFG_7_DIV_8 = 0b100;
constexpr uint32_t USART_CR3_RXFTCFG_FULL    = 0b101;

constexpr uint32_t USART_CR3_TCBGTIE = 1 << 24;
constexpr uint32_t USART_CR3_TXFTIE  = 1 << 23;
constexpr uint32_t USART_CR3_WUFIE   = 1 << 22;

constexpr uint32_t USART_CR3_WUS	    = GENMASK32(21, 20);
constexpr uint32_t USART_CR3_WUS_ADDR_MATCH = 0b00;
constexpr uint32_t USART_CR3_WUS_START_BIT  = 0b10;
constexpr uint32_t USART_CR3_WUS_RXNE_RXFNE = 0b11;

constexpr uint32_t USART_CR3_SCARCNT = GENMASK32(19, 17);
constexpr uint32_t USART_CR3_DEP     = 1 << 15;
constexpr uint32_t USART_CR3_DEM     = 1 << 14;
constexpr uint32_t USART_CR3_DDRE    = 1 << 13;
constexpr uint32_t USART_CR3_OVRDIS  = 1 << 12;
constexpr uint32_t USART_CR3_ONEBIT  = 1 << 11;
constexpr uint32_t USART_CR3_CTSIE   = 1 << 10;
constexpr uint32_t USART_CR3_CTSE    = 1 << 9;
constexpr uint32_t USART_CR3_RTSE    = 1 << 8;
constexpr uint32_t USART_CR3_DMAT    = 1 << 7;
constexpr uint32_t USART_CR3_DMAR    = 1 << 6;
constexpr uint32_t USART_CR3_SCEN    = 1 << 5;
constexpr uint32_t USART_CR3_NACK    = 1 << 4;
constexpr uint32_t USART_CR3_HDSEL   = 1 << 3;
constexpr uint32_t USART_CR3_IRLP    = 1 << 2;
constexpr uint32_t USART_CR3_IREN    = 1 << 1;
constexpr uint32_t USART_CR3_EIE     = 1 << 0;

// ----------------------------------------------------------------------------------------
// USART baud rate register (USART_BRR) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_BRR_BRR = GENMASK32(15, 0);

// ----------------------------------------------------------------------------------------
// USART guard time and prescaler register (USART_GTPR) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_GTPR_GT  = GENMASK32(15, 8);
constexpr uint32_t USART_GTPR_PSC = GENMASK32(7, 0);

// ----------------------------------------------------------------------------------------
// USART receiver timeout register (USART_RTOR) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_RTOR_BLEN = GENMASK32(31, 24);
constexpr uint32_t USART_RTOR_RTO  = GENMASK32(23, 0);

// ----------------------------------------------------------------------------------------
// USART request register (USART_RQR) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_RQR_TXFRQ = 1 << 4;
constexpr uint32_t USART_RQR_RXFRQ = 1 << 3;
constexpr uint32_t USART_RQR_MMRQ  = 1 << 2;
constexpr uint32_t USART_RQR_SBKRQ = 1 << 1;
constexpr uint32_t USART_RQR_ABRRQ = 1 << 0;

// ----------------------------------------------------------------------------------------
// USART interrupt and status register (USART_ISR) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_ISR_TXFT  = 1 << 27;
constexpr uint32_t USART_ISR_RXFT  = 1 << 26;
constexpr uint32_t USART_ISR_TCBGT = 1 << 25;
constexpr uint32_t USART_ISR_RXFF  = 1 << 24;
constexpr uint32_t USART_ISR_TXFE  = 1 << 23;
constexpr uint32_t USART_ISR_REACK = 1 << 22;
constexpr uint32_t USART_ISR_TEACK = 1 << 21;
constexpr uint32_t USART_ISR_WUF   = 1 << 20;
constexpr uint32_t USART_ISR_RWU   = 1 << 19;
constexpr uint32_t USART_ISR_SBKF  = 1 << 18;
constexpr uint32_t USART_ISR_CMF   = 1 << 17;
constexpr uint32_t USART_ISR_BUSY  = 1 << 16;
constexpr uint32_t USART_ISR_ABRF  = 1 << 15;
constexpr uint32_t USART_ISR_ABRE  = 1 << 14;
constexpr uint32_t USART_ISR_UDR   = 1 << 13;
constexpr uint32_t USART_ISR_EOBF  = 1 << 12;
constexpr uint32_t USART_ISR_RTOF  = 1 << 11;
constexpr uint32_t USART_ISR_CTS   = 1 << 10;
constexpr uint32_t USART_ISR_CTSIF = 1 << 9;
constexpr uint32_t USART_ISR_LBDF  = 1 << 8;
constexpr uint32_t USART_ISR_TXFNF = 1 << 7;
constexpr uint32_t USART_ISR_TC	   = 1 << 6;
constexpr uint32_t USART_ISR_RXFNE = 1 << 5;
constexpr uint32_t USART_ISR_IDLE  = 1 << 4;
constexpr uint32_t USART_ISR_ORE   = 1 << 3;
constexpr uint32_t USART_ISR_NE	   = 1 << 2;
constexpr uint32_t USART_ISR_FE	   = 1 << 1;
constexpr uint32_t USART_ISR_PE	   = 1 << 0;

// ----------------------------------------------------------------------------------------
// USART interrupt flag clear register (USART_ICR) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_ICR_WUCF    = 1 << 20;
constexpr uint32_t USART_ICR_CMCF    = 1 << 17;
constexpr uint32_t USART_ICR_UDRCF   = 1 << 13;
constexpr uint32_t USART_ICR_EOBCF   = 1 << 12;
constexpr uint32_t USART_ICR_RTOCF   = 1 << 11;
constexpr uint32_t USART_ICR_CTSCF   = 1 << 9;
constexpr uint32_t USART_ICR_LBDCF   = 1 << 8;
constexpr uint32_t USART_ICR_TCBGTCF = 1 << 7;
constexpr uint32_t USART_ICR_TCCF    = 1 << 6;
constexpr uint32_t USART_ICR_TXFECF  = 1 << 5;
constexpr uint32_t USART_ICR_IDLECF  = 1 << 4;
constexpr uint32_t USART_ICR_ORECF   = 1 << 3;
constexpr uint32_t USART_ICR_NECF    = 1 << 2;
constexpr uint32_t USART_ICR_FECF    = 1 << 1;
constexpr uint32_t USART_ICR_PECF    = 1 << 0;

// ----------------------------------------------------------------------------------------
// USART receive data register (USART_RDR) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_RDR_RDR = GENMASK32(8, 0);

// ----------------------------------------------------------------------------------------
// USART transmit data register (USART_TDR) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_TDR_TDR = GENMASK32(8, 0);

// ----------------------------------------------------------------------------------------
// USART prescaler register (USART_PRESC) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t USART_PRESC_PRESCALER     = GENMASK32(3, 0);
constexpr uint32_t USART_PRESC_PRESCALER_1   = 0b0000;
constexpr uint32_t USART_PRESC_PRESCALER_2   = 0b0001;
constexpr uint32_t USART_PRESC_PRESCALER_4   = 0b0010;
constexpr uint32_t USART_PRESC_PRESCALER_6   = 0b0011;
constexpr uint32_t USART_PRESC_PRESCALER_8   = 0b0100;
constexpr uint32_t USART_PRESC_PRESCALER_10  = 0b0101;
constexpr uint32_t USART_PRESC_PRESCALER_12  = 0b0110;
constexpr uint32_t USART_PRESC_PRESCALER_16  = 0b0111;
constexpr uint32_t USART_PRESC_PRESCALER_32  = 0b1000;
constexpr uint32_t USART_PRESC_PRESCALER_64  = 0b1001;
constexpr uint32_t USART_PRESC_PRESCALER_128 = 0b1010;
constexpr uint32_t USART_PRESC_PRESCALER_256 = 0b1011;
