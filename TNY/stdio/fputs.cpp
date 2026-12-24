//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

int fputs(const char* s, FILE* fp)
{
   size_t n = strlen(s);
   return fwrite(s, 1, n, fp) != n ? -1 : 0;
}
