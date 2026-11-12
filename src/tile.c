#include "include/tile.h"


u0 init_tile( Tile * tile, i32 id, f32 angle, bool solid )
{
	tile->id = id;
	tile->solid = solid;
	tile->angle = angle;
	return;
}
