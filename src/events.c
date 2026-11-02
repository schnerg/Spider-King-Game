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
				state->done = true;
			}break;
			default:
			{
			}break;
		}
	}
	return;
}
