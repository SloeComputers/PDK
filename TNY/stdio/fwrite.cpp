//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "MTL/Driver.h"

size_t fwrite(const void* ptr, size_t size, size_t n, FILE* fp)
{
   MTL::Stream* stream = (MTL::Stream*)fp;

   int32_t bytes = stream->driver->write(stream, (const uint8_t*)ptr, size * n);
   return bytes > 0 ? (bytes / size)
                    : 0;
}
