#include "include/init.h"


u0 init( State * state )
{
	state->app_info.running = true;
	state->app_info.width = 800;
	state->app_info.height = 600;
	SDL_Init( SDL_INIT_VIDEO );
	SDL_SetHint(SDL_HINT_SHUTDOWN_DBUS_ON_QUIT, "1");
	state->window = SDL_CreateWindow( "isaac_c", state->app_info.width, state->app_info.height, 0 );
	state->renderer = SDL_CreateRenderer( state->window, NULL );
	init_player( &state->player, state->app_info.width / 2 - 25, state->app_info.height / 2 - 25, 50, 50 );
	return;
}
