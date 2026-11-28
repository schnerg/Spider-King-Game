#include "include/shapes.h"


u0 fill_circle( SDL_Renderer * renderer, Circle * circle)
{
	i32 r_squared = circle->radius * circle->radius;

	for( i32 y = circle->center.y - circle->radius; y <= circle->center.y + circle->radius; y++ )
	{
		for( i32 x = circle->center.x - circle->radius; x <= circle->center.x + circle->radius; x++ )
		{
			f32 dx = x - circle->center.x;
			f32 dy = y - circle->center.y;
			if( dx * dx + dy * dy <= r_squared )
			SDL_RenderPoint( renderer, x, y );
		}
	}
	return;
}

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
