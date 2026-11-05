#include "include/rects.h"


u0 init_rect( SDL_FRect * r, f32 x, f32 y, f32 w, f32 h )
{
	r->x = x;
	r->y = y;
	r->w = w;
	r->h = h;
	return;
}
