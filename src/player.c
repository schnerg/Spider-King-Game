#include "include/player.h"


u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h )
{
	player->texture_frame_id = SPIDER_MAGE_F0;
	player->pos.x = x;
	player->pos.y = y;
	player->pos.w = w;
	player->pos.h = h;
	player->speed = 0.09;
	return;
}


u0 update_player( Player * player, App_info * app_info )
{
	i32 numkeys;
	const bool * keys;
	keys = SDL_GetKeyboardState( &numkeys);
	if( numkeys > 0 )
	{
		if( keys[SDL_SCANCODE_D] )
			player->pos.x += player->speed * app_info->delta_time;
		if( keys[SDL_SCANCODE_A] )
			player->pos.x -= player->speed * app_info->delta_time;
		if( keys[SDL_SCANCODE_S] )
			player->pos.y += player->speed * app_info->delta_time;
		if( keys[SDL_SCANCODE_W] )
			player->pos.y -= player->speed * app_info->delta_time;
	}
	return;
}


u0 render_player( Player * player, Textures * textures, SDL_Renderer * renderer )
{
	SDL_SetRenderDrawColor( renderer, 255, 255, 255, 255 );
	set_src_rect( &textures->src, player->texture_frame_id );
	SDL_RenderTexture( renderer, textures->sprites, &textures->src, &player->pos );
	return;	
}
