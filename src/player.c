#include "include/player.h"


u0 free_player( Player * player )
{
	free( player->base );
	return;
}

u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h )
{
	player->base = init_entity( 0, PLAYER_ID, SPIDER_MAGE_F0, true, true, false, x, y, w, h, 1, 800 );
	player->health = 3;
	player->speed = 1200;
	player->can_fire = true;
	player->fire_speed = 5;// persecond
	return;
}

u0 move_player( Player * player, f64 input_x, f64 input_y )
{
	f64 len = sqrt( input_x * input_x + input_y * input_y );
	if( len > 0.0001 && player->base->mass > 0 )
	{
		f64 dir_x = input_x / len;
		f64 dir_y = input_y / len;
		player->base->momentum.x += ( dir_x * player->speed ) / player->base->mass;
		player->base->momentum.y += ( dir_y * player->speed ) / player->base->mass;
	}
	return;
}


u0 update_player( Player * player, App_info * app_info )
{
	
	static f32 time = 0;
	if( player->can_fire == false)
	{
		time += app_info->delta_time;
		if( time > 1/player->fire_speed )
		{
			time -= 1/player->fire_speed;
			player->can_fire = true;
		}
	}
	
	i32 numkeys;
	const bool * keys;
	keys = SDL_GetKeyboardState( &numkeys);
	if( numkeys > 0 )
	{
		if( keys[SDL_SCANCODE_D] )
			move_player( player, 1.0, 0.0 );
		if( keys[SDL_SCANCODE_A] )
			move_player( player, -1.0, 0.0 );
		if( keys[SDL_SCANCODE_S] )
			move_player( player, 0.0, 1.0 );
		if( keys[SDL_SCANCODE_W] )
			move_player( player, 0.0, -1.0 );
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
