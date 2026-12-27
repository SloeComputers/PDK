//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief SHT4x I2C temperature sensor

#pragma once

#include <unistd.h>

#include "MTL/MTL.h"

namespace MTL {

template <typename I2C>
class TempSens_SHT4x
{
public:
   TempSens_SHT4x() = default;

   void reset()
   {
      i2c.setTarget(ADDRESS);
      i2c.write(0x94, /* stop */ true);

      usleep(10 * 1000);
   }

   //! 
   bool read(signed& tempx10_, signed& humid_)
   {
      i2c.setTarget(ADDRESS);
      i2c.write(/* cmd */ 0xFD, /* stop */ false);

      usleep(10 * 1000);

      uint16_t st, srh;
      bool ok = read16(false, st);
      ok = ok and read16(true,  srh);

      tempx10_ = -450 + 1750 * st / 0xFFFF;
      humid_   = -6   + 125 * srh / 0xFFFF;

           if (humid_ < 0)   humid_ = 0;
      else if (humid_ > 100) humid_ = 100;

      return ok;
   }

private:
   bool read16(bool stop_, uint16_t& data_)
   {
      i2c.setTarget(ADDRESS);
      uint8_t msb = i2c.read(/* stop */ false);
      uint8_t lsb = i2c.read(/* stop */ false);
      uint8_t crc = i2c.read(/* stop */ stop_);

      data_ = (msb << 8) | lsb;
      (void)crc;

      return true;
   }

   static const uint8_t ADDRESS = 0x44;

   I2C i2c{};
};

} // namespace MTL
