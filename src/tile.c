#include "include/tile.h"


u0 init_tile( Tile * tile, i32 id, bool solid )
{
	tile->id = id;
	tile->solid = solid;
	return;
}
