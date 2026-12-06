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

#include <assert.h>
#include <stdint.h>

#include "common/util.h"

// ----------------------------------------------------------------------------------------
// EXTI MMIO addresses
// ----------------------------------------------------------------------------------------
constexpr uintptr_t EXTI_BASE	     = 0x40021800;
constexpr uintptr_t EXTI_RTSR1	     = EXTI_BASE + 0x000;
constexpr uintptr_t EXTI_FTSR1	     = EXTI_BASE + 0x004;
constexpr uintptr_t EXTI_SWIER1	     = EXTI_BASE + 0x008;
constexpr uintptr_t EXTI_RPR1	     = EXTI_BASE + 0x00C;
constexpr uintptr_t EXTI_FPR1	     = EXTI_BASE + 0x010;
constexpr uintptr_t EXTI_EXTICR_BASE = EXTI_BASE + 0x060;
constexpr uintptr_t EXTI_EXTICR0     = EXTI_EXTICR_BASE + (0x4 * (1 - 1));
constexpr uintptr_t EXTI_EXTICR1     = EXTI_EXTICR_BASE + (0x4 * (2 - 1));
constexpr uintptr_t EXTI_EXTICR2     = EXTI_EXTICR_BASE + (0x4 * (3 - 1));
constexpr uintptr_t EXTI_EXTICR3     = EXTI_EXTICR_BASE + (0x4 * (4 - 1));
constexpr uintptr_t EXTI_IMR1	     = EXTI_BASE + 0x080;
constexpr uintptr_t EXTI_EMR1	     = EXTI_BASE + 0x084;

// ----------------------------------------------------------------------------------------
// EXTI rising trigger selection register 1 (EXTI_RTSR1) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t EXTI_RTSR1_RT0  = 1 << 0;
constexpr uint32_t EXTI_RTSR1_RT1  = 1 << 1;
constexpr uint32_t EXTI_RTSR1_RT2  = 1 << 2;
constexpr uint32_t EXTI_RTSR1_RT3  = 1 << 3;
constexpr uint32_t EXTI_RTSR1_RT4  = 1 << 4;
constexpr uint32_t EXTI_RTSR1_RT5  = 1 << 5;
constexpr uint32_t EXTI_RTSR1_RT6  = 1 << 6;
constexpr uint32_t EXTI_RTSR1_RT7  = 1 << 7;
constexpr uint32_t EXTI_RTSR1_RT8  = 1 << 8;
constexpr uint32_t EXTI_RTSR1_RT9  = 1 << 9;
constexpr uint32_t EXTI_RTSR1_RT10 = 1 << 10;
constexpr uint32_t EXTI_RTSR1_RT11 = 1 << 11;
constexpr uint32_t EXTI_RTSR1_RT12 = 1 << 12;
constexpr uint32_t EXTI_RTSR1_RT13 = 1 << 13;
constexpr uint32_t EXTI_RTSR1_RT14 = 1 << 14;
constexpr uint32_t EXTI_RTSR1_RT15 = 1 << 15;

// ----------------------------------------------------------------------------------------
// EXTI falling trigger selection register 1 (EXTI_FTSR1) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t EXTI_FTSR1_FT0  = 1 << 0;
constexpr uint32_t EXTI_FTSR1_FT1  = 1 << 1;
constexpr uint32_t EXTI_FTSR1_FT2  = 1 << 2;
constexpr uint32_t EXTI_FTSR1_FT3  = 1 << 3;
constexpr uint32_t EXTI_FTSR1_FT4  = 1 << 4;
constexpr uint32_t EXTI_FTSR1_FT5  = 1 << 5;
constexpr uint32_t EXTI_FTSR1_FT6  = 1 << 6;
constexpr uint32_t EXTI_FTSR1_FT7  = 1 << 7;
constexpr uint32_t EXTI_FTSR1_FT8  = 1 << 8;
constexpr uint32_t EXTI_FTSR1_FT9  = 1 << 9;
constexpr uint32_t EXTI_FTSR1_FT10 = 1 << 10;
constexpr uint32_t EXTI_FTSR1_FT11 = 1 << 11;
constexpr uint32_t EXTI_FTSR1_FT12 = 1 << 12;
constexpr uint32_t EXTI_FTSR1_FT13 = 1 << 13;
constexpr uint32_t EXTI_FTSR1_FT14 = 1 << 14;
constexpr uint32_t EXTI_FTSR1_FT15 = 1 << 15;

// ----------------------------------------------------------------------------------------
// EXTI software interrupt event register 1 (EXTI_SWIER1) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t EXTI_SWIER1_SWI0  = 1 << 0;
constexpr uint32_t EXTI_SWIER1_SWI1  = 1 << 1;
constexpr uint32_t EXTI_SWIER1_SWI2  = 1 << 2;
constexpr uint32_t EXTI_SWIER1_SWI3  = 1 << 3;
constexpr uint32_t EXTI_SWIER1_SWI4  = 1 << 4;
constexpr uint32_t EXTI_SWIER1_SWI5  = 1 << 5;
constexpr uint32_t EXTI_SWIER1_SWI6  = 1 << 6;
constexpr uint32_t EXTI_SWIER1_SWI7  = 1 << 7;
constexpr uint32_t EXTI_SWIER1_SWI8  = 1 << 8;
constexpr uint32_t EXTI_SWIER1_SWI9  = 1 << 9;
constexpr uint32_t EXTI_SWIER1_SWI10 = 1 << 10;
constexpr uint32_t EXTI_SWIER1_SWI11 = 1 << 11;
constexpr uint32_t EXTI_SWIER1_SWI12 = 1 << 12;
constexpr uint32_t EXTI_SWIER1_SWI13 = 1 << 13;
constexpr uint32_t EXTI_SWIER1_SWI14 = 1 << 14;
constexpr uint32_t EXTI_SWIER1_SWI15 = 1 << 15;

// ----------------------------------------------------------------------------------------
// EXTI rising edge pending register 1 (EXTI_RPR1) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t EXTI_RPR1_RPIF0  = 1 << 0;
constexpr uint32_t EXTI_RPR1_RPIF1  = 1 << 1;
constexpr uint32_t EXTI_RPR1_RPIF2  = 1 << 2;
constexpr uint32_t EXTI_RPR1_RPIF3  = 1 << 3;
constexpr uint32_t EXTI_RPR1_RPIF4  = 1 << 4;
constexpr uint32_t EXTI_RPR1_RPIF5  = 1 << 5;
constexpr uint32_t EXTI_RPR1_RPIF6  = 1 << 6;
constexpr uint32_t EXTI_RPR1_RPIF7  = 1 << 7;
constexpr uint32_t EXTI_RPR1_RPIF8  = 1 << 8;
constexpr uint32_t EXTI_RPR1_RPIF9  = 1 << 9;
constexpr uint32_t EXTI_RPR1_RPIF10 = 1 << 10;
constexpr uint32_t EXTI_RPR1_RPIF11 = 1 << 11;
constexpr uint32_t EXTI_RPR1_RPIF12 = 1 << 12;
constexpr uint32_t EXTI_RPR1_RPIF13 = 1 << 13;
constexpr uint32_t EXTI_RPR1_RPIF14 = 1 << 14;
constexpr uint32_t EXTI_RPR1_RPIF15 = 1 << 15;

// ----------------------------------------------------------------------------------------
// EXTI falling edge pending register 1 (EXTI_FPR1) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t EXTI_FPR1_FPIF0  = 1 << 0;
constexpr uint32_t EXTI_FPR1_FPIF1  = 1 << 1;
constexpr uint32_t EXTI_FPR1_FPIF2  = 1 << 2;
constexpr uint32_t EXTI_FPR1_FPIF3  = 1 << 3;
constexpr uint32_t EXTI_FPR1_FPIF4  = 1 << 4;
constexpr uint32_t EXTI_FPR1_FPIF5  = 1 << 5;
constexpr uint32_t EXTI_FPR1_FPIF6  = 1 << 6;
constexpr uint32_t EXTI_FPR1_FPIF7  = 1 << 7;
constexpr uint32_t EXTI_FPR1_FPIF8  = 1 << 8;
constexpr uint32_t EXTI_FPR1_FPIF9  = 1 << 9;
constexpr uint32_t EXTI_FPR1_FPIF10 = 1 << 10;
constexpr uint32_t EXTI_FPR1_FPIF11 = 1 << 11;
constexpr uint32_t EXTI_FPR1_FPIF12 = 1 << 12;
constexpr uint32_t EXTI_FPR1_FPIF13 = 1 << 13;
constexpr uint32_t EXTI_FPR1_FPIF14 = 1 << 14;
constexpr uint32_t EXTI_FPR1_FPIF15 = 1 << 15;

// ----------------------------------------------------------------------------------------
// EXTI CPU wake-up with interrupt mask register 1 (EXTI_IMR1) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t EXTI_IMR1_IM0  = 1 << 0;
constexpr uint32_t EXTI_IMR1_IM1  = 1 << 1;
constexpr uint32_t EXTI_IMR1_IM2  = 1 << 2;
constexpr uint32_t EXTI_IMR1_IM3  = 1 << 3;
constexpr uint32_t EXTI_IMR1_IM4  = 1 << 4;
constexpr uint32_t EXTI_IMR1_IM5  = 1 << 5;
constexpr uint32_t EXTI_IMR1_IM6  = 1 << 6;
constexpr uint32_t EXTI_IMR1_IM7  = 1 << 7;
constexpr uint32_t EXTI_IMR1_IM8  = 1 << 8;
constexpr uint32_t EXTI_IMR1_IM9  = 1 << 9;
constexpr uint32_t EXTI_IMR1_IM10 = 1 << 10;
constexpr uint32_t EXTI_IMR1_IM11 = 1 << 11;
constexpr uint32_t EXTI_IMR1_IM12 = 1 << 12;
constexpr uint32_t EXTI_IMR1_IM13 = 1 << 13;
constexpr uint32_t EXTI_IMR1_IM14 = 1 << 14;
constexpr uint32_t EXTI_IMR1_IM15 = 1 << 15;
constexpr uint32_t EXTI_IMR1_IM19 = 1 << 19;
constexpr uint32_t EXTI_IMR1_IM23 = 1 << 23;
constexpr uint32_t EXTI_IMR1_IM25 = 1 << 25;
constexpr uint32_t EXTI_IMR1_IM31 = UINT32_C(1) << 31;

// ----------------------------------------------------------------------------------------
// EXTI CPU wake-up with event mask register (EXTI_EMR1) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t EXTI_EMR1_EM0  = 1 << 0;
constexpr uint32_t EXTI_EMR1_EM1  = 1 << 1;
constexpr uint32_t EXTI_EMR1_EM2  = 1 << 2;
constexpr uint32_t EXTI_EMR1_EM3  = 1 << 3;
constexpr uint32_t EXTI_EMR1_EM4  = 1 << 4;
constexpr uint32_t EXTI_EMR1_EM5  = 1 << 5;
constexpr uint32_t EXTI_EMR1_EM6  = 1 << 6;
constexpr uint32_t EXTI_EMR1_EM7  = 1 << 7;
constexpr uint32_t EXTI_EMR1_EM8  = 1 << 8;
constexpr uint32_t EXTI_EMR1_EM9  = 1 << 9;
constexpr uint32_t EXTI_EMR1_EM10 = 1 << 10;
constexpr uint32_t EXTI_EMR1_EM11 = 1 << 11;
constexpr uint32_t EXTI_EMR1_EM12 = 1 << 12;
constexpr uint32_t EXTI_EMR1_EM13 = 1 << 13;
constexpr uint32_t EXTI_EMR1_EM14 = 1 << 14;
constexpr uint32_t EXTI_EMR1_EM15 = 1 << 15;
constexpr uint32_t EXTI_EMR1_EM19 = 1 << 19;
constexpr uint32_t EXTI_EMR1_EM23 = 1 << 23;
constexpr uint32_t EXTI_EMR1_EM25 = 1 << 25;
constexpr uint32_t EXTI_EMR1_EM31 = UINT32_C(1) << 31;

// ----------------------------------------------------------------------------------------
// EXTI external interrupt selection register (EXTI_EXTICRx) register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t EXTI_EXTI0_MASK  = GENMASK32(7, 0);
constexpr uint32_t EXTI_EXTI1_MASK  = GENMASK32(15, 8);
constexpr uint32_t EXTI_EXTI2_MASK  = GENMASK32(23, 16);
constexpr uint32_t EXTI_EXTI3_MASK  = GENMASK32(31, 24);
constexpr uint32_t EXTI_EXTI4_MASK  = EXTI_EXTI0_MASK;
constexpr uint32_t EXTI_EXTI5_MASK  = EXTI_EXTI1_MASK;
constexpr uint32_t EXTI_EXTI6_MASK  = EXTI_EXTI2_MASK;
constexpr uint32_t EXTI_EXTI7_MASK  = EXTI_EXTI3_MASK;
constexpr uint32_t EXTI_EXTI8_MASK  = EXTI_EXTI0_MASK;
constexpr uint32_t EXTI_EXTI9_MASK  = EXTI_EXTI1_MASK;
constexpr uint32_t EXTI_EXTI10_MASK = EXTI_EXTI2_MASK;
constexpr uint32_t EXTI_EXTI11_MASK = EXTI_EXTI3_MASK;
constexpr uint32_t EXTI_EXTI12_MASK = EXTI_EXTI0_MASK;
constexpr uint32_t EXTI_EXTI13_MASK = EXTI_EXTI1_MASK;
constexpr uint32_t EXTI_EXTI14_MASK = EXTI_EXTI2_MASK;
constexpr uint32_t EXTI_EXTI15_MASK = EXTI_EXTI3_MASK;

constexpr uint32_t EXTI_EXTICR_GPIOA = 0x00;
constexpr uint32_t EXTI_EXTICR_GPIOB = 0x01;
constexpr uint32_t EXTI_EXTICR_GPIOC = 0x02;
constexpr uint32_t EXTI_EXTICR_GPIOF = 0x05;
