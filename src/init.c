#include "include/init.h"


u0 init( State * state )
{
	state->done = false;
	state->width = 800;
	state->height = 600;
	SDL_Init( SDL_INIT_VIDEO );
	state->window = SDL_CreateWindow( "isaac_c", state->width, state->height, 0 );
	state->renderer = SDL_CreateRenderer( state->window, NULL );
	return;
}
