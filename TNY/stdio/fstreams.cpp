//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>

#include "fstreams.h"
#include "MTL/Driver.h"

static const unsigned MAX_STREAMS = 8;

static MTL::Stream  streams[MAX_STREAMS];
static MTL::Driver* fs_driver{nullptr};

FILE* stdin  = (FILE*) &streams[0];
FILE* stdout = (FILE*) &streams[1];
FILE* stderr = (FILE*) &streams[2];

MTL::Stream* TNY_streamAlloc()
{
   if (fs_driver == nullptr)
      return nullptr;

   for(unsigned i = 3; i < MAX_STREAMS; ++i)
   {
      if (not streams[i].isOpen())
      {
         streams[i].driver = fs_driver;
         return &streams[i];
      }
   }

   return nullptr;
}

void TNY_setConsoleDriver(MTL::Driver* driver_)
{
   streams[0].driver = driver_;
   streams[1].driver = driver_;
   streams[2].driver = driver_;
}

void TNY_setFileDriver(MTL::Driver* driver_)
{
   fs_driver = driver_;
}
