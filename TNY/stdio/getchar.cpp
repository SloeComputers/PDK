//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <cstdio>

#include "MTL/MTL.h"

int getchar()
{
   uint8_t ch;
   while(MTL_console_read(&ch, 1) == 0);
   if (ch == '\r')
      ch = '\n';
   return ch;
}
