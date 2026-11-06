#include "include/player.h"


u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h )
{
	player->texture_frame_id = SPIDER_EATER_F0;
	player->pos.x = x;
	player->pos.y = y;
	player->pos.w = w;
	player->pos.h = h;
	player->speed = 0.09;
	return;
}


u0 render_player( Player * player, Textures * textures, SDL_Renderer * renderer )
{
	SDL_SetRenderDrawColor( renderer, 255, 255, 255, 255 );
	set_src_rect( &textures->src, player->texture_frame_id );
	SDL_RenderTexture( renderer, textures->sprites, &textures->src, &player->pos );
	return;	
}
