#ifndef ENTITY_H
#define ENTITY_H

#define ENTITY_LIMIT 100

#include <SDL3/SDL.h>
#include <math.h>
#include "math.h"
#include "sys/global.h"
#include "list.h"
#include "animations.h"
#include "app_info.h"
#include "collision.h"
#include "components.h"
#include "textures.h"
#include "rects.h"


extern enum
{
	PLAYER_ID = 0,
	// enimies
	// items
	BOMB_ID,
	TORCH_ID,
	PROJECTILE_ID,
	ENTITY_TYPE_COUNT
}Entity_Type;



typedef struct
{
	u32 mask;
	i32 type_id;
	Movement movement;
	Position position;
	SDL_FRect collision;
	Visible visible;
	Color color;
	Color target_color;
	Animation animation;
	bool active;
}Template;


typedef struct
{
	Template temps[ENTITY_TYPE_COUNT];
	u32 mask[ENTITY_LIMIT];
	i32 type_id[ENTITY_LIMIT];
	Movement movement[ENTITY_LIMIT];
	Position position[ENTITY_LIMIT];
	SDL_FRect collision[ENTITY_LIMIT];
	Visible visible[ENTITY_LIMIT];
	Color color[ENTITY_LIMIT];
	Color target_color[ENTITY_LIMIT];
	Animation animation[ENTITY_LIMIT];
	bool active[ENTITY_LIMIT];
}Entity_manager;


bool is_entity_touching_rect( Entity_manager * em ,i32 id, SDL_FRect * r );
u0 init_entity_manager( Entity_manager * em );
//i32 create_entity( Entity_manager * em, i32 type_id, i32 x, i32 y );
i32 create_entity( Entity_manager * em, i32 type_id, i32 x, i32 y, f32 direction, f32 rotation );
u0 render_entities( SDL_Renderer * renderer, Entity_manager * em, Int_list * room_entities, Textures * textures );
u0 entity_apply_momentum( Entity_manager * em, Int_list * room_entities, f32 delta_time );
u0 update_entity_pos( Entity_manager * em, Int_list * room_entities );
u0 update_player( Entity_manager * em, Int_list * room_entities );
u0 entity_collision( Entity_manager * em, Int_list * room_entities );


#endif
