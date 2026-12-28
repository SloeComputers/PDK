//-------------------------------------------------------------------------------
// Copyright (c) 2025 John D. Haughton
// SPDX-License-Identifier: MIT
//-------------------------------------------------------------------------------

#include "GUI/Canvas.h"
#include "TNY/stdio/fstreams.h"

namespace HWR {

class Terminal : public UCL::Driver
{
public:
   Terminal(GUI::Canvas& canvas_, const GUI::Font& font_, unsigned line_space_ = 0)
      : canvas(canvas_)
      , font(font_)
      , cellw(font_.getWidth())
      , cellh(font_.getHeight() + line_space_)
      , cols(canvas.getWidth() / cellw)
      , rows(canvas.getHeight() / cellh)
      , border_x((canvas.getWidth() - cols * cellw) / 2)
      , border_y((canvas.getHeight() - rows * cellh) / 2)
   {
      TNY_setDriver("tty", this);
   }

   void clear()
   {
      canvas.clear(STB::BLACK);
      x = 0;
      y = 0;
   }

   void refresh()
   {
      canvas.refresh();
   }

private:
   void newLine()
   {
      x = 0;
      if (++y == rows)
      {
         // TODO scroll
         clear();
      }
   }

   int32_t read(UCL::Stream *stream, uint8_t* buffer, uint32_t size) override
   {
      return 0;
   }

   int32_t write(UCL::Stream* stream, const uint8_t* buffer, uint32_t n) override
   {
      for(unsigned i = 0; i < n; ++i)
      {
         uint8_t ch = buffer[i];
         if (ch == '\n')
         {
            newLine();
         }
         else if (ch >= ' ')
         {
            canvas.drawChar(STB::WHITE, STB::BLACK,
                            border_x + x * cellw, border_y + y * cellh,
                            &font, ch);
            if (++x == cols)
            {
               newLine();
            }
         }
      }
      return n;
   }

   GUI::Canvas&     canvas;
   const GUI::Font& font;
   const unsigned   cellw;
   const unsigned   cellh;
   const unsigned   cols;
   const unsigned   rows;
   const unsigned   border_x;
   const unsigned   border_y;

   unsigned x = 0;
   unsigned y = 0;
};

} // namespace HWR
