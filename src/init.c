#include "include/init.h"


u0 init( State * state )
{
	srand( time( NULL ) );
 	init_app_info( &state->app_info );
	SDL_Init( SDL_INIT_VIDEO );
	SDL_SetHint(SDL_HINT_SHUTDOWN_DBUS_ON_QUIT, "1");
	state->window = SDL_CreateWindow( "isaac_c", SCREEN_WIDTH, SCREEN_HEIGHT, 0 );
	state->renderer = SDL_CreateRenderer( state->window, NULL );
	init_dungeon( &state->dungeon );
 	setup_dungeon( &state->dungeon );
	init_player( &state->player, SCREEN_WIDTH / 2 - 25, SCREEN_HEIGHT / 2 - 25, 50, 50 );
 	init_textures( &state->textures, state->renderer );
	return;
}
