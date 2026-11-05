#ifndef ROOM_H
#define ROOM_H

#include "sys/global.h"
#include "tools.h"
#include "app_info.h"
#include "player.h"
#include "tile.h"
#include "doorway.h"

#define ROOM_WIDTH SCREEN_WIDTH / CELL_SIZE 

#define ROOM_HEIGHT SCREEN_HEIGHT / CELL_SIZE 

extern enum
{
	DOOR_UP = 0,
	DOOR_LEFT,
	DOOR_RIGHT,
	DOOR_DOWN
}DOORWAY_DIR;


typedef struct
{
	//i32 neighbour_count;
	//i32 map_width, map_height;
	Doorway * doors[4];
	Player * player;
	Tile tiles[ROOM_WIDTH * ROOM_HEIGHT];
}Room;


u0 render_room( Room * room, Textures * textures, SDL_Renderer * renderer );
u0 free_room( Room * room );
Room * generate_room( i8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height );
//u0 generate_room( i8 * layout, Room * rooms, Room * room, i32 index, i32 dungeon_width, i32 dungeon_height );

#endif
