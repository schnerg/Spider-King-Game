#ifndef SHAPES_H 
#define SHAPES_H 

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "app_info.h"


typedef struct
{
	SDL_FPoint center;
	f32 radius;
}Circle;


u0 fill_circle( SDL_Renderer * renderer, Circle * circle);

u0 init_rect( SDL_FRect * r, f32 x, f32 y, f32 w, f32 h );
u0 add_rects( SDL_FRect * r0, SDL_FRect * r1 );


#endif
