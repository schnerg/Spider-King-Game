#include "include/events.h"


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
			//	if( e.key.key == SDLK_SPACE )
			//		setup_dungeon( &state->dungeon );
			}break;
			default:
			{
			}break;
		}
	}
	
	return;
}
