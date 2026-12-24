//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <cstdio>

#include "MTL/Driver.h"

int fgetc(FILE* fp)
{
   MTL::Stream* stream = (MTL::Stream*)fp;

   uint8_t ch8;

   while(true)
   {
      int32_t bytes = stream->driver->read(stream, &ch8, 1);
      if (bytes == 1)
         break;

      if (bytes < 0)
         return EOF;
   }

   return ch8;
}
