//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <cstdio>

#include "MTL/Driver.h"

int fputc(int ch, FILE* fp)
{
   MTL::Stream* stream = (MTL::Stream*)fp;

   uint8_t ch8 = ch;
   int32_t bytes = stream->driver->write(stream, &ch8, 1);

   return bytes == 1 ? ch
                     : EOF;
}
