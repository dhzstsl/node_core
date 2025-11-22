#pragma once

#include "drv_def.h"

#define COLORS      \
                    X(RGB_Black     = 0             ,"Black")      \
                    X(RGB_Red       = RGB_BITS(0)   ,"Red")      \
                    X(RGB_Green     = RGB_BITS(1)   ,"Green")      \
                    X(RGB_Blue      = RGB_BITS(2)   ,"Blue")      \
                    X(RGB_Yellow    = RGB_Red   | RGB_Green   ,"Yellow")      \
                    X(RGB_Cyan      = RGB_Green | RGB_Blue    ,"Cyan")      \
                    X(RGB_Magenta   = RGB_Red   | RGB_Blue    ,"Magenta")    \
                    X(RGB_White     = RGB_Red   | RGB_Green | RGB_Blue  ,"White") \
                    X(RGB_Error     = -1            ,"Error") 

typedef enum {
#define X(name ,desc) name ,
    COLORS
#undef X
} rgb_color_t;






