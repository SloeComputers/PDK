//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

int vprintf(const char* format, va_list ap)
{
   return vfprintf(stdout, format, ap);
}

int printf(const char* format, ...)
{
   va_list ap;
   va_start(ap, format);
   int status = vfprintf(stdout, format, ap);
   va_end(ap);

   return status;
}
