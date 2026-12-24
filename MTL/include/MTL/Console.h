//-------------------------------------------------------------------------------
// Copyright (c) 2024 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#pragma once

#include "MTL/MTL.h"
#include "UCL/Driver.h"

namespace MTL {

class Console : public UCL::Driver
{
public:
   Console() = default;

private:
   int32_t read(UCL::Stream *stream, uint8_t* buffer, uint32_t size) override
   {
      unsigned bytes;

      for(bytes = 0; bytes < size; ++bytes)
      {
         if (MTL_getch_empty())
            break;

         buffer[bytes] = MTL_getch();
      }

      if (bytes == 0)
         return 0;

      for(unsigned i = 0; i < bytes; ++i)
      {
         if (buffer[i] == '\r')
            buffer[i] = '\n';
      }

      if (echo)
      {
         write(stream, buffer, bytes);
      }

      return bytes;
   }

   int32_t write(UCL::Stream* stream, const uint8_t* buffer, uint32_t n) override
   {
      for(unsigned i = 0; i < n; ++i)
      {
         if (buffer[i] == '\n')
         {
            MTL_putch('\r');
         }

         MTL_putch(buffer[i]);
      }
      return n;
   }

   bool echo{true};
};

} // namespace MTL
