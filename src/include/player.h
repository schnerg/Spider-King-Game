#ifndef PLAYER_H
#define PLAYER_H

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "app_info.h"
#include "textures.h"
#include "rects.h"

extern enum
{
	FACING_DOWN,
	FACING_SIDE,
}facing_dir;

typedef struct
{
	i32 facing;
	bool filp;
	i32 texture_frame_id;
	SDL_FRect pos;
	SDL_FRect hitbox;
	
	f64 fire_speed;
	bool can_fire;
	f64 speed;
}Player;

u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h );
u0 update_player( Player * player, App_info * app_info );
u0 render_player( Player * player, Textures * textures, SDL_Renderer * renderer );

#endif
