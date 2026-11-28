#ifndef ENTITY_H
#define ENTITY_H

#define ENTITY_LIMIT 1000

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
#include "shapes.h"
#include "tools.h"


extern enum
{
	PLAYER_ID = 0,
	// enimies
	SPIDER_EATER_ID,
	SWORD_GUY_ID,
	SPIDER_KING_ID,
	FROG_KING_ID,
	// items
	BOMB_ID,
	TORCH_ID,
	PROJECTILE_ID,
	PARTICLE_ID,
	DOORWAY_ID,
	WALL_ID,
	ENTITY_TYPE_COUNT
}Entity_Type;



typedef struct
{
	u32 mask;
	i32 type_id;
	Movement movement;
	Position position;
	f32 collision;
	Visible visible;
	Color color;
	Color target_color;
	Animation animation;
	Animation lighting;
	Animation attack;
	bool active;
}Template;


typedef struct
{
	Template temps[ENTITY_TYPE_COUNT];
	u32 *mask;//[ENTITY_LIMIT];
	i32 *type_id;//[ENTITY_LIMIT];
	Movement *movement;//[ENTITY_LIMIT];
	Position* position;//[ENTITY_LIMIT];
	f32 * collision;//[ENTITY_LIMIT];
	Visible *visible;//[ENTITY_LIMIT];
	Color *color;//[ENTITY_LIMIT];
	Color *target_color;//[ENTITY_LIMIT];
	Animation *animation;//[ENTITY_LIMIT];
	Animation *lighting;//[ENTITY_LIMIT];
	Animation *attack;//[ENTITY_LIMIT];
	bool* active;//[ENTITY_LIMIT];
}Entity_manager;


u0 projectile_collition( Entity_manager * em, Int_list * room_entities, i32 id );
u0 free_entity_manager( Entity_manager * em );
u0 update_entity_attack_cooldown( Entity_manager * em, Int_list * room_entities, f32 delta_time );
bool is_entity_touching_rect( Entity_manager * em ,i32 id, SDL_FRect * r );
bool is_touching_entities( Entity_manager * em ,i32 id0, i32 id1 );
u0 init_entity_manager( Entity_manager * em );
i32 create_entity( Entity_manager * em, i32 type_id, i32 x, i32 y, f32 direction, f32 rotation );
i32 create_entity_particle( Entity_manager * em, i32 type_id, i32 x, i32 y, f32 direction, f32 rotation, Color color, f32 lifetime, i32 speed );

u0 render_entities( SDL_Renderer * renderer, Entity_manager * em, Int_list * room_entities, Textures * textures, f32 x_offset, f32 y_offset );

u0 entity_apply_momentum( Entity_manager * em, Int_list * room_entities, f32 delta_time );
u0 update_entity_pos( Entity_manager * em, Int_list * room_entities );
u0 update_player( Entity_manager * em, Int_list * room_entities );
u0 entity_collision( Entity_manager * em, Int_list * room_entities );


#endif
