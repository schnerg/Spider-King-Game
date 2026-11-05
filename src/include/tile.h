#ifndef TILES_H 
#define TILES_H 

#include "sys/global.h"

#define TILE_SIZE 32

typedef struct
{
	i32 id;
}Tile;

u0 init_tile( Tile * tile, i32 id );

#endif
