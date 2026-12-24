//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "fstreams.h"
#include "MTL/Driver.h"

static const unsigned MAX_STREAMS = 8;

static MTL::Stream  stream[MAX_STREAMS];
static MTL::Driver* fs_driver{nullptr};

FILE* stdin  = (FILE*) &stream[0];
FILE* stdout = (FILE*) &stream[1];
FILE* stderr = (FILE*) &stream[2];

MTL::Stream* TNY_streamAlloc()
{
   if (fs_driver == nullptr)
      return nullptr;

   for(unsigned i = 3; i < MAX_STREAMS; ++i)
   {
      if (not stream[i].isOpen())
      {
         stream[i].driver = fs_driver;
         return &stream[i];
      }
   }

   return nullptr;
}

void TNY_setConsoleDriver(MTL::Driver* driver_)
{
   stream[0].driver = driver_;
   stream[1].driver = driver_;
   stream[2].driver = driver_;
}

void TNY_setFileDriver(MTL::Driver* driver_)
{
   fs_driver = driver_;
}
