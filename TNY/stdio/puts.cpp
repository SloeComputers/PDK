//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

int puts(const char* s)
{
   fputs(s, stdout);
   fputc('\n', stdout);
   return 0;
}
