//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief BMP581 I2C barometic pressure sensor

#pragma once

#include <unistd.h>

#include "MTL/MTL.h"
#include "MTL/Sensor.h"

namespace MTL {

template <typename I2C>
class BaroSens_BMP581 : public SensorImpl<2>
{
public:
   BaroSens_BMP581()
      : SensorImpl<2>("BMP581")
   {
      info[0] = Sensor::Info{"Pressure",    " Pa", 1};
      info[1] = Sensor::Info{"Temperature", " 'C", 1};
   }

   void reset() override
   {
      write(CMD, 0xB6);

      usleep(10 * 1000);
   }

   float getTemperature()
   {
      write(ODR_CONFIG, 0b10);

      usleep(10 * 1000);

      uint32_t value_16 = read(TEMP_DATA_XLSB)        |
                          (read(TEMP_DATA_LSB) <<  8) |
                          (read(TEMP_DATA_MSB) << 16);

      return ((value_16 * 10) / 0x10000) * 0.1f;
   }

   float getPressure()
   {
      write(ODR_CONFIG, 0b10);
      write(OSR_CONFIG, (1 << 6));

      usleep(10 * 1000);

      uint32_t value_6 = read(PRES_DATA_XLSB)        |
                         (read(PRES_DATA_LSB) <<  8) |
                         (read(PRES_DATA_MSB) << 16);

      return ((value_6 * 10) / 0x40) * 0.1f;
   }

private:
   float getValue(unsigned index_) override
   {
      switch(index_)
      {
      case 0: return getPressure();
      case 1: return getTemperature();
      }

      return 0.0;
   }

   uint8_t read(uint8_t reg)
   {
      i2c.setTarget(ADDRESS);
      i2c.write(reg,  /* stop */ false);
      return i2c.read(/* stop */ true);
   }

   void write(uint8_t reg, uint8_t data)
   {
      i2c.setTarget(ADDRESS);
      i2c.write(reg,  /* stop */ false);
      i2c.write(data, /* stop */ true);
   }

   static const uint8_t ADDRESS = 0x47;

   static const uint8_t CHIP_ID        = 0x01;
   static const uint8_t REV_ID         = 0x02;
   static const uint8_t CHIP_STATUS    = 0x11;
   static const uint8_t DRIVE_CONFIG   = 0x13;
   static const uint8_t INT_CONFIG     = 0x14;
   static const uint8_t INT_SOURCE     = 0x15;
   static const uint8_t FIFO_CONFIG    = 0x16;
   static const uint8_t FIFO_COUNT     = 0x17;
   static const uint8_t FIFO_SEL       = 0x18;
   static const uint8_t TEMP_DATA_XLSB = 0x1D;
   static const uint8_t TEMP_DATA_LSB  = 0x1E;
   static const uint8_t TEMP_DATA_MSB  = 0x1F;
   static const uint8_t PRES_DATA_XLSB = 0x20;
   static const uint8_t PRES_DATA_LSB  = 0x21;
   static const uint8_t PRES_DATA_MSB  = 0x22;
   static const uint8_t INT_STATUS     = 0x27;
   static const uint8_t STATUS         = 0x28;
   static const uint8_t FIFO_DATA      = 0x29;
   static const uint8_t NVM_ADDR       = 0x2B;
   static const uint8_t NVM_DATA_LSB   = 0x2C;
   static const uint8_t NVM_DATA_MSB   = 0x2D;
   static const uint8_t DSP_CONFiG     = 0x30;
   static const uint8_t DSP_IIR        = 0x31;
   static const uint8_t OOR_THR_P_MSB  = 0x32;
   static const uint8_t OOR_THR_P_LSB  = 0x33;
   static const uint8_t OOR_RANGE      = 0x34;
   static const uint8_t OOR_CONFIG     = 0x35;
   static const uint8_t OSR_CONFIG     = 0x36;
   static const uint8_t ODR_CONFIG     = 0x37;
   static const uint8_t OSR_EFF        = 0x38;
   static const uint8_t CMD            = 0x7E;

   I2C i2c{};
};

} // namespace MTL
