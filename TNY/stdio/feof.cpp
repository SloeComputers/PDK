//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "MTL/Driver.h"

int feof(FILE* fp)
{
   MTL::Stream* stream = (MTL::Stream*)fp;

   return 0;
}
