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

	f32 direction =0.0f;
	if( numkeys > 0 )
	{

		if( !state->ui.paused && state->entity_manager.attack[0].animating && !state->ui.checking_inventory &&  ( keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_UP] ) )
		{	
			if( keys[SDL_SCANCODE_UP] ) direction = PARTICLE_DIR_UP;
			else if( keys[SDL_SCANCODE_DOWN] ) direction = PARTICLE_DIR_DOWN;
			else if( keys[SDL_SCANCODE_LEFT] ) direction = PARTICLE_DIR_LEFT;
			else if( keys[SDL_SCANCODE_RIGHT] ) direction = PARTICLE_DIR_RIGHT;	
//			append_to_int_list( &state->dungeon.rooms[state->dungeon.current_room_index]->entity_ids, create_entity( &state->entity_manager, PROJECTILE_ID, state->entity_manager.position[0].pos.x + state->entity_manager.position[0].center.x, state->entity_manager.position[0].pos.y + state->entity_manager.position[0].center.y ,direction, 0) );
			append_to_int_list( &state->dungeon.rooms[state->dungeon.current_room_index]->entity_ids, create_entity_particle( &state->entity_manager, PROJECTILE_ID, state->entity_manager.position[0].pos.x + state->entity_manager.position[0].center.x, state->entity_manager.position[0].pos.y + state->entity_manager.position[0].center.y, direction, 0, (Color){ rand_in_range(0, 255), rand_in_range(0,255), rand_in_range(0,255), 40}, 100 , 600 ) );
		
			//create_particle_ex( &state->particles.particles[state->particles.index++], state->player.base->pos.x + state->player.base->pos.w / 2, state->player.base->pos.y + state->player.base->pos.h, PROJECTILE_SPEED, PARTICLE_DIR_RIGHT, PARTICLE_MASS,  0, PROJECTILE_LIFE_TIME, true, true, PROJECTILE_BRIGHTNESS,  rgba_to_hex( rand_in_range( 0, 255 ), rand_in_range(0,255), rand_in_range(0, 255), 255));
			state->entity_manager.attack[0].animating = false;
		}
	}
	return;
}
