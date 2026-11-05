#ifndef DUNGEON_H
#define DUNGEON_H

#include "sys/global.h"
#include "textures.h"
#include "tools.h"
#include "room.h"
#include "list.h"

#define MIN_ROOMS 7 
#define MAX_ROOMS 15

#define DUNGEON_WIDTH 8
#define DUNGEON_HEIGHT 8
#define NUM_OF_POSSIBLE_ROOMS DUNGEON_WIDTH * DUNGEON_HEIGHT

typedef struct
{
	Player * player;
	// Dungeon generation stuff
	i32 room_count;
	List queue;
	List end_rooms;
	//List spawned_rooms;
	// other stuff	
	Room * rooms[NUM_OF_POSSIBLE_ROOMS];
	i8 layout[NUM_OF_POSSIBLE_ROOMS];
	i32 start_room;
	Room * current_room;
	Room * next_room;
}Dungeon;

u0 render_dungeon( Dungeon * dungeon, Textures * textures, SDL_Renderer * renderer );
u0 init_dungeon( Dungeon * dungeon );
u0 setup_dungeon( Dungeon * dungeon );

#endif
