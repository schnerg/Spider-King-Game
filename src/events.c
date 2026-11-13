#include "include/events.h"

#define PROJECTILE_SPEED 10
#define PROJECTILE_LIFE_TIME 600
#define PROJECTILE_BRIGHTNESS 50

u0 events( State * state )
{
	SDL_Event e;
	while( SDL_PollEvent( &e ) )
	{
		switch( e.type )
		{
			case SDL_EVENT_QUIT:
			{
				state->app_info.running = false;
			}break;
			case SDL_EVENT_KEY_DOWN:
			{
				switch( e.key.key )
				{
					case SDLK_ESCAPE:
					{
						state->ui.paused =( state->ui.checking_inventory )?false: ( state->ui.paused )? false : true;
					}break;
					case SDLK_I:
					{
						state->ui.checking_inventory = ( state->ui.paused )? false: ( state->ui.checking_inventory )? false: true;
					}break;
				}
			}break;
			default:
			{
			}break;
		}
	}
	i32 numkeys;
	const bool * keys;
	keys = SDL_GetKeyboardState( &numkeys);
	
	if( numkeys > 0 )
	{
		if( !state->ui.paused && state->player.can_fire && ( keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_UP] ) )
		{
			state->player.can_fire = false;
			if( state->particles.index >= PARTICLE_LIMIT )
				state->particles.index = 0;
			if( keys[SDL_SCANCODE_UP] )
				create_particle_ex( &state->particles.particles[state->particles.index++], state->player.base->pos.x + state->player.base->pos.w / 2, state->player.base->pos.y + state->player.base->pos.h, PROJECTILE_SPEED, PARTICLE_DIR_UP, PARTICLE_MASS, 0, PROJECTILE_LIFE_TIME, true, true, PROJECTILE_BRIGHTNESS, rgba_to_hex( rand_in_range( 0, 255 ), rand_in_range(0,255), rand_in_range(0, 255), 255) );
			else if( keys[SDL_SCANCODE_DOWN] )
				create_particle_ex( &state->particles.particles[state->particles.index++], state->player.base->pos.x + state->player.base->pos.w / 2, state->player.base->pos.y + state->player.base->pos.h, PROJECTILE_SPEED, PARTICLE_DIR_DOWN,PARTICLE_MASS,  0, PROJECTILE_LIFE_TIME, true, true, PROJECTILE_BRIGHTNESS, rgba_to_hex( rand_in_range( 0, 255 ), rand_in_range(0,255), rand_in_range(0, 255), 255) );
			else if( keys[SDL_SCANCODE_LEFT] )
				create_particle_ex( &state->particles.particles[state->particles.index++], state->player.base->pos.x + state->player.base->pos.w / 2, state->player.base->pos.y + state->player.base->pos.h, PROJECTILE_SPEED, PARTICLE_DIR_LEFT,PARTICLE_MASS,  0, PROJECTILE_LIFE_TIME, true, true, PROJECTILE_BRIGHTNESS,  rgba_to_hex( rand_in_range( 0, 255 ), rand_in_range(0,255), rand_in_range(0, 255), 255));
			else if( keys[SDL_SCANCODE_RIGHT] )
				create_particle_ex( &state->particles.particles[state->particles.index++], state->player.base->pos.x + state->player.base->pos.w / 2, state->player.base->pos.y + state->player.base->pos.h, PROJECTILE_SPEED, PARTICLE_DIR_RIGHT,PARTICLE_MASS,  0, PROJECTILE_LIFE_TIME, true, true, PROJECTILE_BRIGHTNESS,  rgba_to_hex( rand_in_range( 0, 255 ), rand_in_range(0,255), rand_in_range(0, 255), 255));
		}
	}
	return;
}
