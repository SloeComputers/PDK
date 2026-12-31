//-------------------------------------------------------------------------------
// Copyright (c) 2024 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#pragma once

class TempSens
{
public:
   TempSens() = default;

   void reset() {}

   float getTemperature()
   {
      if (up)
      {
         value += rate;
         if (value > max)
         {
            up = false;
         }
      }
      else
      {
         value -= rate;
         if (value < min)
         {
            up = true;
         }
      }

      return value;
   }

private:
   float max{21.0};
   float min{9.0};
   float rate{0.01};
   bool  up{false};
   float value{15.0};
};
