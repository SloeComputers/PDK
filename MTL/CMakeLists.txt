#-------------------------------------------------------------------------------
# Copyright (c) 2023 John D. Haughton
# SPDX-License-Identifier: MIT
#-------------------------------------------------------------------------------

add_subdirectory(${PDK_TARGET})

target_sources(MTL PRIVATE
               MTL_PS2KeyDecode.cpp
               MTL_console.cpp
               PALVideo.cpp
               $<TARGET_OBJECTS:TGT_VEC>)

target_compile_definitions(MTL PUBLIC MTL_TARGET=1)

target_include_directories(MTL PUBLIC include) 

target_link_libraries(MTL PUBLIC UCL)
