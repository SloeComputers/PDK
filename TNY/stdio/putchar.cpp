//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <cstdio>
#include <cstdint>

#include "MTL/MTL.h"

int putchar(int ch_)
{
   uint8_t ch = ch_;
   MTL_console_write(&ch, 1);
   return ch;
}
