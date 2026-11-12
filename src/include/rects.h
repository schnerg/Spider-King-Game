#ifndef RECTS_H
#define RECTS_H

#include <SDL3/SDL.h>
#include "sys/global.h"

u0 init_rect( SDL_FRect * r, f32 x, f32 y, f32 w, f32 h );
u0 add_rects( SDL_FRect * r0, SDL_FRect * r1 );

#endif
