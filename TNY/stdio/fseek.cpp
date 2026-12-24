//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "UCL/Driver.h"

int fseek(FILE* fp, long offset, int whence)
{
   UCL::Stream* stream = (UCL::Stream*)fp;

   if ((stream == nullptr) || not stream->isOpen())
      return -1;

   long new_pos;

   switch(whence)
   {
   case SEEK_SET:
      new_pos = offset;
      break;

   case SEEK_CUR:
      new_pos = stream->pos + offset;
      break;

   case SEEK_END:
      new_pos = stream->size + offset;
      break;

   default:
      return -1;
   }

   if (new_pos < 0)
      return -1;

   if (new_pos > stream->size)
      new_pos = stream->size;

   stream->pos = new_pos;

   return new_pos;
}
