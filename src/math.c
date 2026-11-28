#include "include/math.h"


f32 absolute( f32 i )
{
	if( i < 0 )
		return i * -1;
	return i;
}

f32 degrees_to_radians( f32 degrees )
{
	return( degrees * ( M_PI / 180.f ) );
}


f32 radians_to_degrees( f32 radians )
{
	return( radians * ( 180.f / M_PI ) );
}


f32 dist( f32 a, f32 b )
{
	return a - b;
}


f32 find_angle_degrees( const SDL_FRect * a, const SDL_FRect * b )
{
	f32 adj = dist( b->x, a->x ); 
	f32 opo = dist( b->y, a->y ); 
	f32 deg = atan2( opo, adj );
	return ( deg * 180 ) / M_PI;
}


f32 find_angle_radians( const SDL_FRect* a, const SDL_FRect* b )
{
	f32 adj = dist( b->x, a->x ); 
	f32 opo = dist( b->y, a->y ); 
	return atan2( opo, adj );
}

