//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "fstreams.h"

FILE* fopen(const char* filename, const char* mode)
{
   UCL::Stream* stream = TNY_streamAlloc();
   if (stream == nullptr)
      return nullptr;

   uint32_t mode_mask = 0;
   for(const char* s = mode; *s; ++s)
   {
      if (*s == 'r') mode_mask |= UCL::Stream::READ;
      if (*s == 'w') mode_mask |= UCL::Stream::WRITE;
   }

   return (FILE*) stream->driver->open(stream, filename, mode_mask);
}
