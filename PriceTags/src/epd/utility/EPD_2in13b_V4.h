/*****************************************************************************
* | File      	:   EPD_2in13b_V4.h
* | Author      :   Waveshare team
* | Function    :   2.13inch e-paper B V4
* | Info        :
*----------------
* |	This version:   V1.0
* | Date        :   2022-04-25
* | Info        :
* -----------------------------------------------------------------------------
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
******************************************************************************/
#ifndef __EPD_2IN13B_V4_H_
#define __EPD_2IN13B_V4_H_

#include "../DEV_Config.h"

// Display resolution
#define EPD_2IN13B_V4_WIDTH       122
#define EPD_2IN13B_V4_HEIGHT      250

// False means a BUSY timeout; call Init again before retrying a refresh.
bool EPD_2IN13B_V4_Init(void);
bool EPD_2IN13B_V4_Clear(void);
bool EPD_2IN13B_V4_Display(const UBYTE *blackImage, const UBYTE *redImage);
// Full update establishes the previous-image RAM for later B/W partial updates.
// Leaves driving voltages off, retaining controller RAM between requests.
bool EPD_2IN13B_V4_DisplayMono(const UBYTE *blackImage, bool fullUpdate);
void EPD_2IN13B_V4_Sleep(void);

#endif
