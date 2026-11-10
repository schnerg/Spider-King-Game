#ifndef COLLISION_H
#define COLLISION_H

#include <SDL3/SDL.h>  
#include "sys/global.h"

bool is_mouse_touching( SDL_FRect * s, i32 x, i32 y );
bool is_touching( SDL_FRect * s0, SDL_FRect * s1 );
bool is_particle_touching( SDL_FRect * s, i32 x, i32 y );
#endif

