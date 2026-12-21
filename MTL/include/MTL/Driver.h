//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#pragma once

#include <cstdint>

namespace MTL {

class Driver
{
public:
   Driver() = default;

   virtual int32_t read(uint8_t* buffer, uint32_t n) = 0;
   virtual int32_t write(const uint8_t* buffer, uint32_t n) = 0;
};

} // namespace MTL

