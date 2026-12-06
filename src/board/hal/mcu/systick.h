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

#include "common/mmio.h"
#include "common/util.h"
#include "intrinsics.h"

// ----------------------------------------------------------------------------------------
// SysTick MMIO addresses
// ----------------------------------------------------------------------------------------
constexpr uintptr_t SYST_CSR   = 0xE000E010;
constexpr uintptr_t SYST_RVR   = 0xE000E014;
constexpr uintptr_t SYST_CVR   = 0xE000E018;
constexpr uintptr_t SYST_CALIB = 0xE000E01C;

// ----------------------------------------------------------------------------------------
// SysTick Control and Status Register, SYST_CSR register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t SYST_CSR_COUNTFLAG = 1 << 16;
constexpr uint32_t SYST_CSR_CLKSOURCE = 1 << 2;
constexpr uint32_t SYST_CSR_TICKINT   = 1 << 1;
constexpr uint32_t SYST_CSR_ENABLE    = 1 << 0;

// ----------------------------------------------------------------------------------------
// SysTick Calibration Value Register, SYST_CALIB register layout
// ----------------------------------------------------------------------------------------
constexpr uint32_t SYST_CALIB_NOREF	 = UINT32_C(1) << 31;
constexpr uint32_t SYST_CALIB_SKEW	 = 1 << 30;
constexpr uint32_t SYST_CALIB_TENMS_MASK = GENMASK32(23, 0);
