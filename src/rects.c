#include "include/rects.h"


u0 add_rects( SDL_FRect * r0, SDL_FRect * r1 )
{
	r0->x += r1->x;
	r0->y += r1->y;
	r0->w += r1->w;
	r0->h += r1->h;
	return;
}


u0 init_rect( SDL_FRect * r, f32 x, f32 y, f32 w, f32 h )
{
	r->x = x;
	r->y = y;
	r->w = w;
	r->h = h;
	return;
}
