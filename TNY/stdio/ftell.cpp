//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "UCL/Driver.h"

long ftell(FILE* fp)
{
   UCL::Stream* stream = (UCL::Stream*)fp;

   if ((stream == nullptr) || not stream->isOpen())
      return -1;

   return stream->pos;
}
