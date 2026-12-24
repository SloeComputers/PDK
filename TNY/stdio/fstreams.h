//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#pragma once

#include "UCL/Driver.h"

UCL::Stream* TNY_streamAlloc();
void         TNY_setDriver(const char* name, UCL::Driver* driver);
