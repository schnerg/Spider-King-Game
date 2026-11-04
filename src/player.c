#include "include/player.h"


u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h )
{
	player->texture_frame_id = KNIGHT_M_IDLE_ANIM_F0;
	player->pos.x = x;
	player->pos.y = y;
	player->pos.w = w;
	player->pos.h = h;
	player->speed = 0.5;
	return;
}


u0 render_player( Player * player, Textures * textures, SDL_Renderer * renderer )
{
	//init_rect( &player->pos, player->pos.x, player->pos.y, textures->src[KNIGHT_M_IDLE_ANIM_F0].w, textures->src[KNIGHT_M_IDLE_ANIM_F0].h  );
	SDL_RenderTexture( renderer, textures->sheet, &textures->src[player->texture_frame_id], &player->pos );
	return;	
}
