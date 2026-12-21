//-------------------------------------------------------------------------------
// Copyright (c) 2023 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

//! \brief C API

#pragma once

#include <stdint.h>

#include "MTL/Driver.h"

using Handler = void (*)(unsigned);

enum Exception
{
   EXC_BUS,
   EXC_UND,
   EXC_FPE,
   NUM_EXC
};

//! Intialise the platform
extern "C" void MTL_init();

//! Fault handler
extern "C" void MTL_fault(unsigned excep_num, unsigned long* fault_stack_ptr);

//! Halt platform
extern "C" [[ noreturn ]] void MTL_halt(unsigned status);

//! Get current 100 Hz tick count
uint32_t MTL_clock();

//! Get current microsecond tick count
uint32_t MTL_us_clock();

//! Send character to console
void MTL_putch(uint8_t ch);

//! Get character from the console
int MTL_getch();

//! Check if character avialable from the console
bool MTL_getch_empty();

//! Disable console buffering (avoids IRQs)
void MTL_nobuff();

void    MTL_console_driver(MTL::Driver* driver_);
int32_t MTL_console_read(uint8_t* buffer, uint32_t n);
int32_t MTL_console_write(const uint8_t* buffer, uint32_t n);

//! Set alert indication state
void MTL_alert(bool state_);

//! Exception handling
void MTL_excep(Exception signal, Handler handler, uint32_t data);

//! Start another core
bool MTL_start_core(unsigned index, void (*func)());
