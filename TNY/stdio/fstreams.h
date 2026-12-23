//-------------------------------------------------------------------------------
// Copyright (c) 2026 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#pragma once

#include "MTL/Driver.h"

MTL::Stream* TNY_streamAlloc();
void         TNY_setConsoleDriver(MTL::Driver* driver_);
void         TNY_setFileDriver(MTL::Driver* driver_);
