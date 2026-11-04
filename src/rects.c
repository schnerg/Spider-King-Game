#include "include/rects.h"


u0 init_rect( SDL_FRect * r, i32 x, i32 y, i32 w, i32 h )
{
	r->x = x;
	r->y = y;
	r->w = w;
	r->h = h;
	return;
}
