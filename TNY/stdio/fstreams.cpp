//-------------------------------------------------------------------------------
// Copyright (c) 2013 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>

#include "fstreams.h"
#include "ArCxxFs.h"
#include "UCL/Driver.h"
#include "MTL/Console.h"

static const unsigned MAX_STREAMS = 8;

static MTL::Console console{};

static UCL::Stream  stream[MAX_STREAMS] =
{
   {&console, UCL::Stream::READ,  0, 0, 0},
   {&console, UCL::Stream::WRITE, 1, 0, 0},
   {&console, UCL::Stream::WRITE, 2, 0, 0}
};

static TNY::ArCxxFs fs_arcxx{};
static UCL::Driver* fs_driver{&fs_arcxx};

FILE* stdin  = (FILE*) &stream[0];
FILE* stdout = (FILE*) &stream[1];
FILE* stderr = (FILE*) &stream[2];

UCL::Stream* TNY_streamAlloc()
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

void TNY_setDriver(const char* name_, UCL::Driver* driver_)
{
   if (strcmp(name_, "tty") == 0)
   {
      stream[0].driver = driver_;
      stream[1].driver = driver_;
      stream[2].driver = driver_;
   }
   else if (strcmp(name_, "fsys") == 0)
   {
      fs_driver = driver_;
   }
}
