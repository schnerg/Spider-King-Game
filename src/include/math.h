#ifndef MATH_H
#define MATH_H

#include <SDL3/SDL.h>
#include <math.h>
#include "sys/global.h"

#ifndef M_PI
	#define M_PI 3.14159265358979323846264338327950288
#endif

f32 find_angle_radians( const SDL_FRect* a, const SDL_FRect* b );
f32 find_angle_degrees( const SDL_FRect * a, const SDL_FRect * b );

#endif
