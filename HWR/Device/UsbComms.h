//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief USB Comms Device

#pragma once

#if defined(HW_USB_DEVICE)

#include "MTL/USBCommsInterface.h"
#include "TNY/stdio/fstreams.h"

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
      TNY_setConsoleDriver(this);
   }

private:
   int32_t read(MTL::Stream *stream, uint8_t* buffer, uint32_t size) override
   {
      unsigned bytes;

      for(bytes = 0; bytes < size; ++bytes)
      {
         if (comms_if.empty())
            break;

         buffer[bytes] = comms_if.rx();
      }

      if (bytes == 0)
         return 0;

      for(unsigned i = 0; i < bytes; ++i)
      {
         if (buffer[i] == '\r')
            buffer[i] = '\n';
      }

      if (echo)
      {
         write(stream, buffer, bytes);
      }

      return bytes;
   }

   int32_t write(MTL::Stream* stream, const uint8_t* buffer, uint32_t n) override
   {
      uint8_t  local[64];
      unsigned j{0};

      for(unsigned i = 0; i < n; ++i)
      {
         if (buffer[i] == '\n')
         {
            local[j++] = '\r';
            if (j == 64)
            {
               comms_if.tx(local, 64);
               j = 0;
            }
         }

         local[j++] = buffer[i];
         if (j == 64)
         {
            comms_if.tx(local, 64);
            j = 0;
         }
      }

      comms_if.tx(local, j);
      return n;
   }

   MTL::USBCommsInterface comms_if;
   bool                   echo{true};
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
