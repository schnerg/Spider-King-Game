#include "include/events.h"

#define PROJECTILE_SPEED 10
#define PROJECTILE_LIFE_TIME 100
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
				if( state->particles.index >= PARTICLE_LIMIT )
					state->particles.index = 0;
				if( e.key.key == SDLK_RIGHT )
					create_particle_ex( &state->particles.particles[state->particles.index++], state->player.pos.x + state->player.pos.w / 2, state->player.pos.y + state->player.pos.h, PROJECTILE_SPEED, PARTICLE_DIR_RIGHT, 0, PROJECTILE_LIFE_TIME, true, PROJECTILE_BRIGHTNESS  );
				else if( e.key.key == SDLK_UP )
					create_particle_ex( &state->particles.particles[state->particles.index++], state->player.pos.x + state->player.pos.w / 2, state->player.pos.y + state->player.pos.h, PROJECTILE_SPEED, PARTICLE_DIR_UP, 0, PROJECTILE_LIFE_TIME, true, PROJECTILE_BRIGHTNESS  );
				else if( e.key.key == SDLK_LEFT )
					create_particle_ex( &state->particles.particles[state->particles.index++], state->player.pos.x + state->player.pos.w / 2, state->player.pos.y + state->player.pos.h, PROJECTILE_SPEED, PARTICLE_DIR_LEFT, 0, PROJECTILE_LIFE_TIME, true, PROJECTILE_BRIGHTNESS  );
				else if( e.key.key == SDLK_DOWN )
					create_particle_ex( &state->particles.particles[state->particles.index++], state->player.pos.x + state->player.pos.w / 2, state->player.pos.y + state->player.pos.h, PROJECTILE_SPEED, PARTICLE_DIR_DOWN, 0, PROJECTILE_LIFE_TIME, true, PROJECTILE_BRIGHTNESS  );
			}break;
			default:
			{
			}break;
		}
	}
	
	return;
}
