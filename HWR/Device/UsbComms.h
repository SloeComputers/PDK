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
class UsbComms : public MTL::USBDevice
{
public:
   UsbComms(uint16_t    device_id_,
            const char* device_name_)
      : MTL::USBDevice("https://github.com/SloeComputers",
                       device_id_, PDK_BCD_VERSION, device_name_,
                       PDK_PROJ_COMMIT)
      , comms_if{this}
   {}

   bool empty() const { return comms_if.empty(); }

   uint8_t rx() { return comms_if.rx(); }

   void tx(uint8_t byte_) { return comms_if.tx(byte_); }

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
