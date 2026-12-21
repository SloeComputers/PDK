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

private:
   USB::CDC::HeaderFunctionalDescr         d_header{descr_list};
   USB::CDC::CallManagementFunctionalDescr d_call_manage{descr_list};
   USB::CDC::ACMFunctionalDescr            d_acm_func{descr_list};
   USB::CDC::UnionFunctionalDescr          d_union_func{descr_list};
   USB::EndPointDescr                      d_endp{descr_list,
                                                  USB::EndPointDescr::IN,
                                                  USB::EndPointDescr::INTERRUPT};

   bool handleSetupReqIn(uint8_t req_) override
   {
      return false;
   }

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

   void tx(const uint8_t* byte_, uint32_t n_)
   {
      if (not is_configured)
         return;

      while(tx_busy);

      tx_busy = true;
      tx_zlp  = n_ == 64;

      out.write(byte_, n_);
      out.startTx(n_);
   }

private:
   void configured() override
   {
      in.startRx(64);
      tx_busy       = false;
      tx_zlp        = false;
      is_configured = true;
   }

   void buffRx(uint8_t ep_, const uint8_t* data_, unsigned length_) override
   {
      for(unsigned i = 0; i < length_; ++i)
      {
         fifo.push(data_[i]);
      }

      in.startRx(64);
   }

   void buffTx(uint8_t ep_) override
   {
      if (tx_zlp)
      {
         tx_zlp = false;
         out.startTx(0);
      }
      else
      {
         tx_busy = false;
      }
   }

   MTL::Fifo<uint8_t, 10> fifo{};

   // USB Configuration descriptors
   USB::EndPointDescr  d_in{descr_list,  USB::EndPointDescr::OUT, USB::EndPointDescr::BULK};
   USB::EndPointDescr  d_out{descr_list, USB::EndPointDescr::IN, USB::EndPointDescr::BULK};

   //! Endpoint implementation
   MTL::USBEndPoint in{d_in};
   MTL::USBEndPoint out{d_out};

   volatile bool is_configured{false};
   volatile bool tx_busy{false};
   volatile bool tx_zlp{false};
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

   void tx(const uint8_t* byte_, uint32_t n_)
   {
      data.tx(byte_, n_);
   }

private:
   USBCommsCtrlInterface ctrl;
   USBCommsDataInterface data;
};

} // namespace MTL
