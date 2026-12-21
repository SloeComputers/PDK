//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

#include "UCL/PrintF.h"
#include "MTL/MTL.h"

namespace {

class Buffer : public PrintF
{
public:
    Buffer() = default;

    ~Buffer()
    {
       if (size != 0)
          MTL_console_write(buffer, size);
    }

private:
    void putc(char ch) override
    {
       if (ch == '\n')
       {
          putc('\r');
          --count;
       }

       if (size == BUFFER_SIZE)
       {
           MTL_console_write(buffer, size);
           size = 0;
       }

       buffer[size++] = uint8_t(ch);
       ++count;
    }

    static const unsigned BUFFER_SIZE = 32;

    unsigned size{};
    uint8_t  buffer[BUFFER_SIZE];
};

} // namespace

int vprintf(const char* format, va_list ap)
{
   Buffer buffer;
   return buffer.vprintf(format, ap);
}

int printf(const char* format, ...)
{
   va_list ap;
   va_start(ap, format);
   int status = vprintf(format, ap);
   va_end(ap);
   return status;
}
