//-------------------------------------------------------------------------------
// Copyright (c) 2023 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include "MTL/MTL.h"
#include "MTL/Driver.h"

static MTL::Driver* driver{nullptr};

void MTL_console_driver(MTL::Driver* driver_)
{
   driver = driver_;
}

int32_t MTL_console_read(uint8_t* buffer, uint32_t n)
{
   int32_t bytes;

   if (driver != nullptr)
   {
      bytes = driver->read(nullptr, buffer, n);
   }
   else
   {
      for(bytes = 0; bytes < n; ++bytes)
      {
         if (MTL_getch_empty())
            break;

         buffer[bytes] = MTL_getch();
      }
   }

   for(int32_t i = 0; i < bytes; ++i)
   {
      if (/* echo */ true)
      {
         MTL_console_write(buffer + i, 1);
      }

      if (buffer[i] == '\r')
      {
         buffer[i] = '\n';

         if (/* echo */ true)
         {
            const uint8_t NL = '\n';
            MTL_console_write(&NL, 1);
         }
      }
   }

   return bytes;
}

int32_t MTL_console_write(const uint8_t* buffer, uint32_t n)
{
   if (driver != nullptr)
      return driver->write(nullptr, buffer, n);

   for(uint32_t i = 0; i < n; ++i)
   {
      MTL_putch(buffer[i]);
   }
   return n;
}
