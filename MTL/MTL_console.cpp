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
   if (driver != nullptr)
      return driver->read(buffer, n);

   for(uint32_t i = 0; i < n; ++i)
   {
      if (MTL_getch_empty())
         return i;

      buffer[i] = MTL_getch();
   }
   return n;
}

int32_t MTL_console_write(const uint8_t* buffer, uint32_t n)
{
   if (driver != nullptr)
      return driver->write(buffer, n);

   for(uint32_t i = 0; i < n; ++i)
   {
      MTL_putch(buffer[i]);
   }
   return n;
}
