#ifndef TILES_H 
#define TILES_H 

#include "sys/global.h"
#include "entity.h"


typedef struct
{
	i32 id;
	bool solid;
	f32 angle;
}Tile;

u0 init_tile( Tile * tile, i32 id, f32 angle, bool solid );

#endif
