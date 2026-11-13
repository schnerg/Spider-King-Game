#ifndef ENTITY_H
#define ENTITY_H

#include <SDL3/SDL.h>
#include <math.h>
#include "math.h"
#include "sys/global.h"
#include "collision.h"
#include "textures.h"
#include "rects.h"

extern enum
{
	PLAYER_ID = 0,
	// enimies
	// items
	BOMB_ID,
}Entity_Type;

extern enum
{
	DIR_UP,
	DIR_DOWN,
	DIR_LEFT,
	DIR_RIGHT
}Direction;


typedef struct
{
	i32 id;
	bool active;
	i32 type;

	SDL_FRect pos;
	SDL_FRect velocity;
	SDL_FRect momentum;
	f32 max_speed;
	f32 mass;
	f32 friction;

	i32 facing;
	bool flip;

	i32 health;


	SDL_FRect hitbox;
	bool solid;
	bool object;

	i32 state;
	i32 sprite_id;
}Entity;

//SDL_FRect get_dir( f32 angle, i32 speed );
//SDL_FRect get_dir( f32 angle, f32 speed );
//
//u0 entity_transpher_momentum( Entity * e0, Entity * e1 );
//u0 entity_transpher_momentum( Entity * e0, Entity * e1, f32 rest );
u0 entity_transpher_momentum( Entity * e0, Entity * e1, f32 rest, f32 knockback );
u0 push_entity_dir( Entity * e, f32 angle, f32 speed );
//u0 init_entity( Entity * e, i32 id, i32 type, i32 sprite_id, bool active, bool solid, bool object, i32 x, i32 y, i32 w, i32 h );
//Entity * init_entity( i32 id, i32 type, i32 sprite_id, bool active, bool solid, bool object, i32 x, i32 y, i32 w, i32 h );
Entity * init_entity( i32 id, i32 type, i32 sprite_id, bool active, bool solid, bool object, i32 x, i32 y, i32 w, i32 h, f32 weight, f32 friction );
u0 entity_collision( Entity * e, SDL_FRect* object );
//u0 entity_colision( Entity * e, SDL_FRect object, i32 speed )
//u0 update_entity( Entity * e );
u0 update_entity( Entity * e, f32 delta_time );
u0 render_entity( SDL_Renderer * renderer, Entity * e, Textures * textures );

#endif
