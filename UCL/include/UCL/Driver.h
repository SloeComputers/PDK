//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#pragma once

#include <cstdint>

namespace UCL {

class Driver;

struct Stream
{
   static const uint32_t CLOSED = 0;
   static const uint32_t READ   = 1 << 0;
   static const uint32_t WRITE  = 1 << 1;

   bool isOpen()  const { return mode != CLOSED; }
   bool isRead()  const { return (mode & READ) != 0; }
   bool isWrite() const { return (mode & WRITE) != 0; }
   bool isEOF()   const { return pos == size; }

   void close()
   {
      driver = nullptr;
      mode   = CLOSED;
      handle = 0;
      pos    = 0;
      size   = 0;
   }

   Driver*  driver{nullptr};
   uint32_t mode{CLOSED};
   intptr_t handle{0};
   uint32_t pos{0};
   uint32_t size{0};
};

class Driver
{
public:
   Driver() = default;

   virtual Stream* open(Stream* stream, const char* name, uint32_t mode)
   {
      return nullptr;
   }

   virtual int32_t read(Stream* stream, uint8_t* buffer, uint32_t n) = 0;

   virtual int32_t write(Stream* stream, const uint8_t* buffer, uint32_t n) = 0;

   virtual void close(Stream* stream)
   {
      stream->close();
   }
};

} // namespace UCL
