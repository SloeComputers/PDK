//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief USB Comms Device

#pragma once

#if defined(HW_USB_DEVICE)

#include "MTL/USBCommsInterface.h"

#endif

namespace HWR {

#if defined(HW_USB_DEVICE)

//! USB comms device
class UsbComms
   : public MTL::USBDevice
   , public MTL::Driver
{
public:
   UsbComms(uint16_t    device_id_,
            const char* device_name_)
      : MTL::USBDevice("https://github.com/SloeComputers",
                       device_id_, PDK_BCD_VERSION, device_name_,
                       PDK_PROJ_COMMIT)
      , comms_if{this}
   {
      MTL_console_driver(this);
   }

private:
   int32_t read(MTL::Stream *stream, uint8_t* buffer, uint32_t n) override
   {
      for(uint32_t i = 0; i < n; ++i)
      {
         if (comms_if.empty())
            return i;

         buffer[i] = comms_if.rx();
      }
      return n;
   }

   int32_t write(MTL::Stream* stream, const uint8_t* buffer, uint32_t n) override
   {
      comms_if.tx(buffer, n);
      return n;
   }

   MTL::USBCommsInterface comms_if;
};

#else

//! USB comms device
class UsbComms
{
public:
   UsbComms(uint16_t    device_id_,
            const char* device_name_)
   {
   }

   void irq() {}

   bool empty() const { return true; }

   uint8_t rx() { return 0; }

   void tx(uint8_t byte_) {}
};

#endif

} // namespace HWR
