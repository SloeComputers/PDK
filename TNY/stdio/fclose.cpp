//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "UCL/Driver.h"

int fclose(FILE* fp)
{
   UCL::Stream* stream = (UCL::Stream*)fp;

   if (not stream->isOpen())
      return EOF;

   stream->close();
   return 0;
}
