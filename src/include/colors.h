#ifndef COLORS_H
#define COLORS_H

#include <SDL3/SDL.h>
#include "sys/global.h"

#define BLACK 0x000000FF
#define BLACK_SEMI_TRANSPARENT 0x0000007F
#define TRANSPARENT 0x00000000
#define WHITE 0xFFFFFFFF
#define RED 0x980000FF

#define FIRE_YELLOW_ORANGE 0xFBB741FF
#define FIRE_LIGHT_ORANGE 0xF4A225FF
#define FIRE_LIGHT_YELLOW 0xF8C920FF
#define FIRE_LIGHT_AMBER 0xFADC7DFF
 

SDL_Color hex_to_SDL_Color( u32 color );
u32 rgba_to_hex( u8 red, u8 green, u8 blue, u8 alpha );
u0 SDL_SetRenderDrawColorHex( SDL_Renderer * renderer, u32 color );

#endif
