#ifndef DUNGEON_H
#define DUNGEON_H

#include "sys/global.h"
#include "app_info.h"
#include "particles.h"
#include "lighting.h"
#include "textures.h"
#include "tools.h"
#include "room.h"
#include "list.h"
#include "animations.h"


#define MIN_END_ROOMS 5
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
	Particles * particles;
	// other stuff	
	Animation transition;

	//
	
	App_info * app_info;
	// 
	Room * rooms[NUM_OF_POSSIBLE_ROOMS];
	u8 layout[NUM_OF_POSSIBLE_ROOMS];

	i32 start_room;
	i32 transition_dir;
	i32 current_room_index;
	i32 next_room_index;
	Room * current_room;
	Room * next_room;
}Dungeon;

u0 free_dungeon( Dungeon * dungeon );

u0 render_dungeon( Dungeon * dungeon, Textures * textures, SDL_Renderer * renderer );
//u0 init_dungeon( Dungeon * dungeon );
//u0 update_dungeon( Dungeon * dungeon );
//u0 update_dungeon( Dungeon * dungeon, LightMap * lightmap );
//u0 update_dungeon( Dungeon * dungeon, LightMap * lightmap, Textures * textures, SDL_Renderer * renderer );
u0 update_dungeon( Dungeon * dungeon, LightMap * lightmap, SDL_Renderer * renderer );
//u0 init_dungeon( Dungeon * dungeon, Player * player, App_info * app_info );
u0 init_dungeon( Dungeon * dungeon, Player * player, App_info * app_info, Particles * particles );
u0 setup_dungeon( Dungeon * dungeon );

#endif
