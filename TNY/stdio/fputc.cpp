//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <cstdio>

#include "MTL/Driver.h"

int fputc(int ch, FILE* fp)
{
   MTL::Stream* stream = (MTL::Stream*)fp;

   return stream->driver->write(stream, (const uint8_t*) &ch, 1) == 1 ? ch
                                                                      : -1;
}
