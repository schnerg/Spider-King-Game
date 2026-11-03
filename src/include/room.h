#ifndef ROOM_H
#define ROOM_H

#include "sys/global.h"
#include "app_info.h"
#include "player.h"
#include "tile.h"
#include "doorway.h"

#define ROOM_WIDTH SCREEN_WIDTH / TILE_SIZE
#define ROOM_HEIGHT SCREEN_HEIGHT / TILE_SIZE

typedef struct
{
	i32 neighbour_count;
	i32 map_width, map_height;
	Player * player;
	Tile * tiles;
}Room;


u0 free_room( Room * room );
u0 generate_room( Room * rooms, Room * room, i32 index, i32 dungeon_width, i32 dungeon_height );

#endif
