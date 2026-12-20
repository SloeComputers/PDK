//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

// \brief CDC-ACM control interface types

#pragma once

#include "USB/Descr.h"

namespace USB {

namespace CDC {

static const uint8_t SUB_CLASS_CTRL = 0x02;
static const uint8_t SUB_CLASS_DATA = 0x00;

//------------------------------------------------------------------------------
// Class-specific descriptors

struct HeaderFunctionalDescr : public Descr
{
   HeaderFunctionalDescr(List& list_) : Descr(list_, length) {}

   uint8_t  length{5};
   uint8_t  type{TYPE_CS_INTERFACE};
   uint8_t  sub_type{0};
   uint16_t version{0x110}; // Version 1.10

} __attribute__((__packed__));

struct CallManagementFunctionalDescr : public Descr
{
   CallManagementFunctionalDescr(List& list_) : Descr(list_, length) {}

   uint8_t  length{5};
   uint8_t  type{TYPE_CS_INTERFACE};
   uint8_t  sub_type{1};
   uint8_t  capabilities{0};    //!< Does not handle call management
   uint8_t  data_interfaces{1}; //!< Number of data interfaces

} __attribute__((__packed__));

struct ACMFunctionalDescr : public Descr
{
   ACMFunctionalDescr(List& list_) : Descr(list_, length) {}

   uint8_t  length{4};
   uint8_t  type{TYPE_CS_INTERFACE};
   uint8_t  sub_type{2};
   uint8_t  capabilities{0x2}; 

} __attribute__((__packed__));

struct UnionFunctionalDescr : public Descr
{
   UnionFunctionalDescr(List& list_) : Descr(list_, length) {}

   uint8_t  length{5};
   uint8_t  type{TYPE_CS_INTERFACE};
   uint8_t  sub_type{6};
   uint8_t  control_interface{0}; 
   uint8_t  subordinate_interface{1}; 

} __attribute__((__packed__));


struct DataHeaderDescr : public Descr
{
   DataHeaderDescr(List& list_) : Descr(list_, length) {}

   uint8_t  length{9};
   uint8_t  type{TYPE_CS_INTERFACE};
   uint8_t  sub_type{1};
   uint16_t version_bcd{0x100};
   uint16_t total_length{9};
   uint8_t  in_collection{1};  // Number of streaming interfaces
   uint8_t  a_interface_nr{1}; // MIDI streaming interface 1 belongs to this AudioControl interface

} __attribute__((__packed__));

struct EndPointDescr : public Descr
{
   EndPointDescr(List& list_) : Descr(list_, length) {}

   uint8_t  length{9};
   uint8_t  type{TYPE_CS_INTERFACE};
   uint8_t  sub_type{1};
   uint16_t version_bcd{0x100};
   uint16_t total_length{9};
   uint8_t  in_collection{1};  // Number of streaming interfaces
   uint8_t  a_interface_nr{1}; // MIDI streaming interface 1 belongs to this AudioControl interface

} __attribute__((__packed__));

} // namespace CDC

} // namespace USB
