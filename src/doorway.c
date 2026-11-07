#include "include/doorway.h"


Doorway * init_doorway( i32 index, i32 x, i32 y )
{
	Doorway * doorway = calloc( 1, sizeof( Doorway ) );
	doorway->room_index = index;
	doorway->open = true;
	doorway->pos.x = x;
	doorway->pos.y = y;
	doorway->pos.w = 32;
	doorway->pos.h = 32;
	return doorway;
}
