//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "MTL/Driver.h"

int fclose(FILE* fp)
{
   MTL::Stream* stream = (MTL::Stream*)fp;

   if (not stream->isOpen())
      return EOF;

   stream->close();
   return 0;
}
