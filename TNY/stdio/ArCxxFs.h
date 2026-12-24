//-------------------------------------------------------------------------------
// Copyright (c) 2020 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#pragma once

#include <cstdint>
#include <cstring>

#include "UCL/Driver.h"
#include "STB/ArCxx.h"

namespace TNY {

class ArCxxFs : public UCL::Driver
{
public:
   ArCxxFs() = default;

private:
   UCL::Stream* open(UCL::Stream* stream, const char* name, uint32_t mode)
   {
      stream->mode   = UCL::Stream::READ;
      stream->handle = intptr_t(STB::ArCxx::find(name, stream->size));

      if (stream->handle == 0)
      {
         stream->close();
         return nullptr;
      }

      stream->pos = 0;
      return stream;
   }

   int32_t read(UCL::Stream *stream, uint8_t* buffer, uint32_t size) override
   {
      if ((stream->pos + size) > stream->size)
         size = stream->size - stream->pos;

      memcpy(buffer, (const uint8_t*)stream->handle, size);

      stream->pos += size;
      return size;
   }

   int32_t write(UCL::Stream* stream, const uint8_t* buffer, uint32_t n) override
   {
      return -1;
   }
};

} // namespace TNY

