#ifndef PLAYER_H
#define PLAYER_H

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "textures.h"
#include "rects.h"

typedef struct
{
	i32 texture_frame_id;
	SDL_FRect pos;
	f64 speed;
}Player;

u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h );
u0 render_player( Player * player, Textures * textures, SDL_Renderer * renderer );

#endif
