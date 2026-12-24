//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdint.h>
#include <stdio.h>

#include "UCL/PrintF.h"

namespace {

class Buffer : public PrintF
{
public:
    Buffer(FILE* stream_)
       : stream(stream_)
    {
    }

    ~Buffer()
    {
       if (len != 0)
          fwrite(buffer, len, 1, stream);
    }

private:
    void putc(char ch) override
    {
       if (len == BUFFER_SIZE)
       {
           fwrite(buffer, len, 1, stream);
           len = 0;
       }

       buffer[len++] = uint8_t(ch);
       ++count;
    }

    static const unsigned BUFFER_SIZE = 32;

    FILE*    stream;
    unsigned len{};
    uint8_t  buffer[BUFFER_SIZE];
};

} // namespace

int vfprintf(FILE* stream, const char* format, va_list ap)
{
   Buffer buffer{stream};
   buffer.vprintf(format, ap);
   return buffer.size();
}

int fprintf(FILE* stream, const char* format, ...)
{
   va_list  ap;

   va_start(ap, format);
   int status = vfprintf(stream, format, ap);
   va_end(ap);

   return status;
}
