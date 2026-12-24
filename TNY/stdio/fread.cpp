//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "UCL/Driver.h"

size_t fread(void* ptr, size_t size, size_t n, FILE* fp)
{
   UCL::Stream* stream = (UCL::Stream*)fp;

   int32_t bytes = stream->driver->read(stream, (uint8_t*)ptr, size * n);
   return bytes > 0 ? (bytes / size)
                    : 0;
}
