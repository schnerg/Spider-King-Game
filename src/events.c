#include "include/events.h"


u0 events( State * state )
{
	i32 numkeys;
	const bool * keys;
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
			//	if( e.key.key == SDLK_SPACE )
			//		setup_dungeon( &state->dungeon );
			}break;
			default:
			{
			}break;
		}
	}

	keys = SDL_GetKeyboardState( &numkeys);

	if( numkeys > 0 )
	{
		if( keys[SDL_SCANCODE_D] )
			state->player.pos.x += state->player.speed * state->app_info.delta_time;
		if( keys[SDL_SCANCODE_A] )
			state->player.pos.x -= state->player.speed * state->app_info.delta_time;
		if( keys[SDL_SCANCODE_S] )
			state->player.pos.y += state->player.speed * state->app_info.delta_time;
		if( keys[SDL_SCANCODE_W] )
			state->player.pos.y -= state->player.speed * state->app_info.delta_time;
	}

	return;
}
