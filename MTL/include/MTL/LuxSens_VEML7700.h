//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief VEML7700 I2C Lux sensor

#pragma once

#include <unistd.h>

#include "MTL/MTL.h"

namespace MTL {

template <typename I2C>
class LuxSens_VEML7700
{
public:
   LuxSens_VEML7700() = default;

   void reset()
   {
      write(CONFIG, (  0b10 << 11) | // Gain 1/8
                    (0b0000 <<  6) | // Integration time 100ms
                    (  0b00 <<  4) | // Persistance protect 1
                    (   0b0 <<  1)); // Interrupt disable
   }

   uint16_t readALS() { return read(ALS); }

   uint16_t readWHITE() { return read(WHITE); }

private:
   uint16_t read(uint8_t reg)
   {
      i2c.setTarget(ADDRESS);
      i2c.write(reg, /* stop */ false);
      uint8_t lsb = i2c.read(/* stop */ false);
      uint8_t msb = i2c.read(/* stop */ true);
      return (msb << 8) | lsb;
   }

   void write(uint8_t reg, uint16_t data)
   {
      i2c.setTarget(ADDRESS);
      i2c.write(reg,         /* stop */ false);
      i2c.write(data & 0xFF, /* stop */ false);
      i2c.write(data >> 8,   /* stop */ true);
   }

   static const uint8_t ADDRESS = 0x10;

   static const uint8_t CONFIG     = 0x00;
   static const uint8_t ALS_WH     = 0x01;
   static const uint8_t ALS_WL     = 0x02;
   static const uint8_t POWER_SAVE = 0x03;
   static const uint8_t ALS        = 0x04;
   static const uint8_t WHITE      = 0x05;
   static const uint8_t ALS_INT    = 0x06;
   static const uint8_t ID         = 0x07;

   I2C i2c{};
};

} // namespace MTL
