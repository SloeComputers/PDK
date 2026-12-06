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
   TempSens_SHT4x()
   {
      i2c.setTarget(0x44);
   }

   void reset()
   {
      i2c.write(0x94, /* stop */ true);
   }

   //! 
   bool read(Precission prec_, signed& tempx10_, signed& humid_)
   {
      i2c.write(/* cmd */ 0xFD, /* stop */ false);

      usleep(10 * 1000);

      uint16_t st, srh;
      bool ok = read16(false, st);
      ok = ok and read16(true,  srh);

      tempx10_ = -450 + 1750 * st / 0xFFFF;
      humd_    = -6   + 125 * srh / 0xFFFF;

           if (humid_ < 0)   humid_ = 0;
      else if (humid_ > 100) humid_ = 100;

      return ok;
   }

private:
   bool read16(bool stop_, uint16_t& data_)
   {
      uint8_t msb = i2c.read(/* stop */ false);
      uint8_t lsb = i2c.read(/* stop */ false);
      uint8_t crc = i2c.read(/* stop */ stop_);

      data = (msb << 8) | lsb;

      return true;
   }

   I2C i2c{};
};

} // namespace MTL
