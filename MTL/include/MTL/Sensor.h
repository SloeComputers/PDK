//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief Sensor base class

#pragma once

#include "MTL/MTL.h"

namespace MTL {

class Sensor
{
public:
   struct Info
   {
      const char* name{"?"};
      const char* unit{""};
      unsigned    places{0};
   };

   Sensor(const char* name_, unsigned num_value_, const Info* info_)
      : name(name_)
      , num_value(num_value_)
      , infop(info_)
   {
   }

   //! Sensor name
   const char* getName() const { return name; }

   //! Number of quantaties available
   unsigned getNumValue() const { return num_value; }

   const Info* getInfo(unsigned index_) const { return &infop[index_]; }

   //! Type of quantity for the given index
   const char* getType(unsigned index_) const { return infop[index_].name; }

   //! Unit of quantity for the given index
   const char* getUnit(unsigned index_) const { return infop[index_].unit; }

   //! Decimal places for quantity for the given index
   unsigned getPlaces(unsigned index_) const { return infop[index_].places; }

   //! Reset the sensor hardware
   virtual void reset() {}

   //! Enable the sensor
   virtual void start() {}

   //! Disable the sensor
   virtual void stop() {}

   //! Return the quantity for the given index
   virtual float getValue(unsigned index_) = 0;

private:
   const char* name;
   unsigned    num_value;
   const Info* infop;
};

template <unsigned NUM_VALUE>
class SensorImpl : public Sensor
{
public:
   SensorImpl(const char* name_)
      : Sensor(name_, NUM_VALUE, info)
   {
   }

protected:
   Info info[NUM_VALUE];
};

} // namespace MTL
