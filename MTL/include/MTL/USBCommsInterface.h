//-------------------------------------------------------------------------------
// Copyright (c) 2024 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#pragma once

#include "MTL/chip/USBDevice.h"

#include "MTL/Fifo.h"

#include "USB/Device.h"
#include "USB/Interface.h"
#include "USB/Comms.h"

namespace MTL {

//! USB Comms control interface
class USBCommsCtrlInterface : public USB::Interface
{
public:
   USBCommsCtrlInterface(List& list_)
      : USB::Interface(list_, USB::CLASS_COMMS, USB::CDC::SUB_CLASS_CTRL)
   {
      d_endp.max_packet_size = 8;  // 8 bytes
      d_endp.interval        = 16; // 16 ms polling
   }

   USB::CDC::HeaderFunctionalDescr         d_header{descr_list};
   USB::CDC::CallManagementFunctionalDescr d_call_manage{descr_list};
   USB::CDC::ACMFunctionalDescr            d_acm_func{descr_list};
   USB::CDC::UnionFunctionalDescr          d_union_func{descr_list};
   USB::EndPointDescr                      d_endp{descr_list, USB::EndPointDescr::IN, USB::EndPointDescr::INTERRUPT};

   MTL::USBEndPoint in{d_endp};
};


//! USB Comms data interface
class USBCommsDataInterface : public USB::Interface
{
public:
   USBCommsDataInterface(List& list_)
      : USB::Interface(list_, USB::CLASS_CDC_DATA, USB::CDC::SUB_CLASS_DATA)
   {
   }

   bool empty() const { return fifo.empty(); }

   uint8_t rx()
   {
      uint8_t byte = fifo.back();
      fifo.pop();
      return byte;
   }

   void tx(uint8_t byte_)
   {
      out.startTx(1);
      out.write(&byte_, 1);
   }

private:
   void configured() override
   {
      in.startRx(64);
   }

   void buffRx(uint8_t ep_, const uint8_t* data_, unsigned length_) override
   {
      for(unsigned i = 0; i < length_; ++i)
      {
         fifo.push(data_[i]);
      }

      out.startTx(0);
   }

   void buffTx(uint8_t ep_) override
   {
      in.startRx(64);
   }

   MTL::Fifo<uint8_t, 10> fifo{};

   // USB Configuration descriptors
   USB::EndPointDescr  d_in{descr_list,  USB::EndPointDescr::OUT, USB::EndPointDescr::BULK};
   USB::EndPointDescr  d_out{descr_list, USB::EndPointDescr::IN, USB::EndPointDescr::BULK};

   //! Endpoint implementation
   MTL::USBEndPoint in{d_in};
   MTL::USBEndPoint out{d_out};
};


//! USB Comms interface
class USBCommsInterface
{
public:
   USBCommsInterface(USB::Device* device_)
      : ctrl{device_->getInterfaceList()}
      , data{device_->getInterfaceList()}
   {
   }

   bool empty() const { return data.empty(); }

   uint8_t rx() { return data.rx(); }

   void tx(uint8_t byte_) { data.tx(byte_); }

private:
   USBCommsCtrlInterface ctrl;
   USBCommsDataInterface data;
};

} // namespace MTL
