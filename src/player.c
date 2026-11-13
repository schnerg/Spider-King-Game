#include "include/player.h"


u0 free_player( Player * player )
{
	free( player->base );
	return;
}

u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h )
{
	player->base = init_entity( 0, PLAYER_ID, SPIDER_MAGE_F0, true, true, false, x, y, w, h );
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
			player->base->pos.x += player->speed * app_info->delta_time;
		if( keys[SDL_SCANCODE_A] )
			player->base->pos.x -= player->speed * app_info->delta_time;
		if( keys[SDL_SCANCODE_S] )
			player->base->pos.y += player->speed * app_info->delta_time;
		if( keys[SDL_SCANCODE_W] )
			player->base->pos.y -= player->speed * app_info->delta_time;
	}
	
	init_rect( &player->base->hitbox, player->base->pos.x + player->base->pos.w / 4, player->base->pos.y + player->base->pos.h / 4, player->base->pos.w - player->base->pos.w /3, player->base->pos.h - player->base->pos.h /3.5 );
	return;
}


u0 render_player( Player * player, Textures * textures, SDL_Renderer * renderer )
{
	SDL_SetRenderDrawColor( renderer, 255, 255, 255, 255 );
	set_src_rect( &textures->src, player->base->sprite_id );
	SDL_RenderTexture( renderer, textures->sprites, &textures->src, &player->base->pos );
//	SDL_RenderFillRect( renderer, &player->hitbox);
	return;	
}
