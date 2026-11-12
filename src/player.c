#include "include/player.h"


u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h )
{
	player->texture_frame_id = SPIDER_MAGE_F0;
	player->pos.x = x;
	player->pos.y = y;
	player->pos.w = w;
	player->pos.h = h;
	player->speed = 0.09;
	player->can_fire = true;
	player->fire_speed = 5;// persecond
	return;
}


u0 update_player( Player * player, App_info * app_info )
{
	
	static f32 time;
	if( player->can_fire == false)
	{
		time -= app_info->delta_time;
		if( time < 0 )
		{
			time = 1000 / player->fire_speed;
			player->can_fire = true;
		}
	}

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
	init_rect( &player->hitbox, player->pos.x + player->pos.w / 4, player->pos.y + player->pos.h / 4, player->pos.w - player->pos.w /3, player->pos.h - player->pos.h /3.5 );
	return;
}


u0 render_player( Player * player, Textures * textures, SDL_Renderer * renderer )
{
	SDL_SetRenderDrawColor( renderer, 255, 255, 255, 255 );
	set_src_rect( &textures->src, player->texture_frame_id );
	SDL_RenderTexture( renderer, textures->sprites, &textures->src, &player->pos );
//	SDL_RenderFillRect( renderer, &player->hitbox);
	return;	
}
