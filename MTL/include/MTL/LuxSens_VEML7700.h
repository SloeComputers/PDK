//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief VEML7700 I2C Lux sensor

#pragma once

#include <unistd.h>

#include "MTL/MTL.h"
#include "MTL/Sensor.h"

namespace MTL {

template <typename I2C>
class LuxSens_VEML7700 : public SensorImpl<5>
{
public:
   LuxSens_VEML7700()
      : SensorImpl<5>("VEML7700")
   {
      info[0] = Sensor::Info{"Visible Light",    " lx", 2};
      info[1] = Sensor::Info{"White Light",      " lx", 2};
      info[2] = Sensor::Info{"Gain",             "",    3};
      info[3] = Sensor::Info{"Integration Time", " ms", 0};
      info[4] = Sensor::Info{"% Visible",        "%",   0};
   }

   void reset() override
   {
      gain = GAIN_1_8;
      intt = INTT_100MS;

      config();
   }

   float getVisibleLight()
   {
      return getLuxValue(ALS);
   }

   float getWhiteLight()
   {
      return getLuxValue(WHITE);
   }
 
   float getGain()
   {
      return 0.125f * (1 << gain);
   }

   float getIntegrationTime()
   {
      return 25.0f * (1 << intt);
   }

   float getPercentVisible()
   {
      return getVisibleLight() * 100.0f / getWhiteLight();
   }

private:
   float getValue(unsigned index_) override
   {
      switch(index_)
      {
      case 0: return getVisibleLight();
      case 1: return getWhiteLight();
      case 2: return getGain();
      case 3: return getIntegrationTime();
      case 4: return getPercentVisible();
      }

      return 0.0f;
   }

   unsigned getIntegrationTimeMS() const { return 25 * (1 << intt); }

   float getLuxValue(uint8_t reg)
   {
      unsigned raw = read(reg);

      if ((raw <= 100) || (raw > 10000))
      {
         gain = GAIN_1_8;
         intt = INTT_100MS;

         while(true)
         {
            if (raw <= 100)
            {
               if (gain < GAIN_MAX)
               {
                  ++gain;
                  if (gain == GAIN_BAD) ++gain;
               }
               else if (intt < INTT_MAX)
               {
                  ++intt;
               }
               else
               {
                  break;
               }
            }
            else if (raw > 10000)
            {
               if (gain > GAIN_MIN)
               {
                  --gain;
                  if (gain == GAIN_BAD) --gain;
               }
                  else if (intt > INTT_MIN)
               {
                  --intt;
               }
               else
               {
                  break;
               }
            }
            else
            {
               break;
            }

            config();

            raw = read(reg);
         }
      }

      return read(reg) * resolution;
   }

   void config()
   {
      static const uint16_t gain_enc[5] = {0b11, 0b10, /* XXX */ 0b00, 0b00, 0b01};
      static const uint16_t intt_enc[6] = {0b1100, 0b1000, 0b0000, 0b0001, 0b0010, 0b0011};

      write(CONFIG, (gain_enc[gain] << 11) |
                    (intt_enc[intt] <<  6) |
                    (          0b00 <<  4) | // Persistance protect 1
                    (           0b0 <<  1)); // Interrupt disable

      unsigned scale = (1 << (INTT_MAX - intt)) * (1 << (GAIN_MAX - gain));

      resolution = 0.0042f * scale;

      usleep(getIntegrationTimeMS() * 1000);
   }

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

   enum IntegrationTime : unsigned
   {
      INTT_25MS  = 0,
      INTT_50MS  = 1,
      INTT_100MS = 2,
      INTT_200MS = 3,
      INTT_400MS = 4,
      INTT_800MS = 5,

      INTT_MIN = INTT_25MS,
      INTT_MAX = INTT_800MS
   };

   enum Gain : unsigned
   {
      GAIN_1_8 = 0,
      GAIN_1_4 = 1,
      GAIN_BAD = 2, // XXX not available
      GAIN_1   = 3,
      GAIN_2   = 4,

      GAIN_MIN = GAIN_1_8,
      GAIN_MAX = GAIN_2
   };

   static const uint8_t ADDRESS = 0x10;

   static const uint8_t CONFIG     = 0x00;
   static const uint8_t ALS_WH     = 0x01;
   static const uint8_t ALS_WL     = 0x02;
   static const uint8_t POWER_SAVE = 0x03;
   static const uint8_t ALS        = 0x04;
   static const uint8_t WHITE      = 0x05;
   static const uint8_t ALS_INT    = 0x06;
   static const uint8_t ID         = 0x07;

   I2C      i2c{};
   unsigned intt{};
   unsigned gain{};
   float    resolution;
};

} // namespace MTL
