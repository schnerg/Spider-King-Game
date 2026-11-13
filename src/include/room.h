#ifndef ROOM_H
#define ROOM_H

#include "sys/global.h"
#include "animations.h"
#include "particles.h"
#include "entity.h"
#include "colors.h"
#include "lighting.h"
#include "tools.h"
#include "math.h"
#include "app_info.h"
#include "player.h"
#include "tile.h"
#include "doorway.h"
#include "collision.h"


#define ROOM_WIDTH SCREEN_WIDTH / CELL_SIZE 

#define ROOM_HEIGHT SCREEN_HEIGHT / CELL_SIZE 

#define ROOM_ENTITY_LIMIT 150
#define ROOM_ENEMY_LIMIT 20


extern enum
{
	DOOR_UP = 0,
	DOOR_DOWN,
	DOOR_LEFT,
	DOOR_RIGHT
}DOORWAY_DIR;


typedef struct
{
	//i32 neighbour_count;
	f64 x_offset, y_offset;
	Doorway * doors[4];
	Player * player;

	Tile tiles[ROOM_WIDTH * ROOM_HEIGHT];
	App_info * app_info;
	Particles * particles;
	FireLight torchs[4];

	Entity * entities[ROOM_ENTITY_LIMIT];
	i32 entity_count;
}Room;


//u0 render_room( Room * room, Textures * textures, SDL_Renderer * renderer );
u0 render_room( Room * room, Textures * textures, SDL_Renderer * renderer, bool transitioning );
u0 free_room( Room * room );
//Room * generate_room( i8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height );
//Room * generate_room( Player * player, i8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height );
//Room * generate_room( Player * player, i8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height, App_info * app_info );
Room * generate_room( Player * player, u8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height , App_info * app_info, Particles * particles);
//u0 update_room( bool * transitioning, i32 * next_room, Room * room );
//u0 update_room( bool * transitioning, i32 * next_room, i32 * dir, Room * room );
//u0 update_room( Animation * animation, i32 * next_room, i32 * dir, Room * room );
//u0 update_room( Animation * animation, i32 * next_room, LightMap * lightmap,  i32 * dir, Room * room );
//u0 update_room( Animation * animation, i32 * next_room, i32 * dir, Room * room, Textures * textures, LightMap * lightmap, SDL_Renderer * renderer );
u0 update_room( Animation * animation, i32 * next_room, i32 * dir, Room * room, LightMap * lightmap, SDL_Renderer * renderer );
//u0 generate_room( i8 * layout, Room * rooms, Room * room, i32 index, i32 dungeon_width, i32 dungeon_height );

#endif
