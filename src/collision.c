#include "include/collision.h"





bool is_inRange( i32 min0, i32 max0, i32 min1, i32 max1)
{
	 return ( max0 >= min1 && min0 <= max1 );
}

bool is_circles_touching(Circle *circle0, Circle *circle1)
{
	f32 dx = circle0->center.x - circle1->center.x;
	f32 dy = circle0->center.y - circle1->center.y;
	f32 dist_sq = (dx * dx) + (dy * dy);
	f32 radii_sum = circle0->radius + circle1->radius;
	return dist_sq <= (radii_sum * radii_sum);
}


bool is_touching( SDL_FRect * s0, SDL_FRect * s1 )
{
   //return ( is_inRange( s0->x, s0->x + s0->w, s1->x, s1->x + s1->w ) && is_inRange( s0->y, s0->y + s0->h, s1->y, s1->y + s1->h ) ) ;
   bool x12 = is_inRange( s0->x, s0->x + s0->w, s1->x, s1->x + s1->w );
   bool y12 = is_inRange( s0->y, s0->y + s0->h, s1->y, s1->y + s1->h );
   return( x12==1 && y12==1 );
 }


bool is_particle_touching( SDL_FRect * s, i32 x, i32 y )
{	
	return ( s->x < x && s->x + s->w > x && s->y < y && s->y+s->h > y );
}

bool is_mouse_touching( SDL_FRect * s, i32 x, i32 y )
{	
	return ( s->x < x && s->x + s->w > x && s->y < y && s->y+s->h > y );
}
