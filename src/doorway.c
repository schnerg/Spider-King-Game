#include "include/doorway.h"


Doorway * init_doorway( i32 index, i32 x, i32 y, f32 angle )
{
	Doorway * doorway = calloc( 1, sizeof( Doorway ) );
	doorway->room_index = index;
	doorway->open = true;
	doorway->pos.x = x;
	doorway->pos.y = y;
	doorway->pos.w = 32;
	doorway->pos.h = 32;
	doorway->angle = angle;
	return doorway;
}
