//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "UCL/Driver.h"

int feof(FILE* fp)
{
   UCL::Stream* stream = (UCL::Stream*)fp;

   return 0;
}
