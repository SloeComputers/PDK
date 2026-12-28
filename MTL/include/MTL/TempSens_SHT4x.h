//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief SHT4x I2C temperature sensor

#pragma once

#include <unistd.h>

#include "MTL/MTL.h"
#include "MTL/Sensor.h"

namespace MTL {

template <typename I2C>
class TempSens_SHT4x : public SensorImpl<2>
{
public:
   TempSens_SHT4x()
      : SensorImpl<2>("SHT4x")
   {
      info[0] = Sensor::Info{"Temperature", " 'C", 1};
      info[1] = Sensor::Info{"Humidity",    "%",   0};
   }

   void reset() override
   {
      i2c.setTarget(ADDRESS);
      i2c.write(0x94, /* stop */ true);

      usleep(10 * 1000);
   }

   float getTemperature()
   {
      i2c.setTarget(ADDRESS);
      i2c.write(/* cmd */ 0xFD, /* stop */ false);

      usleep(10 * 1000);

      uint16_t st, srh;
      bool ok = read16(false, st);
      ok = ok and read16(true, srh);

      signed tempx10 = -450 + 1750 * st / 0xFFFF;

      return tempx10 * 0.1f;
   }

   float getHumidity()
   {
      i2c.setTarget(ADDRESS);
      i2c.write(/* cmd */ 0xFD, /* stop */ false);

      usleep(10 * 1000);

      uint16_t st, srh;
      bool ok = read16(false, st);
      ok = ok and read16(true,  srh);

      signed humidity = -6   + 125 * srh / 0xFFFF;

           if (humidity < 0)   humidity = 0;
      else if (humidity > 100) humidity = 100;

      return float(humidity);
   }

private:
   float getValue(unsigned index_) override
   {
      switch(index_)
      {
      case 0: return getTemperature();
      case 1: return getHumidity();
      }

      return 0.0f;
   }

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
