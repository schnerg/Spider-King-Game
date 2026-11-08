#include "include/init.h"


u0 init( State * state )
{
	srand( time( NULL ) );
 	init_app_info( &state->app_info );
	SDL_Init( SDL_INIT_VIDEO );

	SDL_SetHint(SDL_HINT_SHUTDOWN_DBUS_ON_QUIT, "1");
	state->window = SDL_CreateWindow( "isaac_c", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE );
	state->renderer = SDL_CreateRenderer( state->window, NULL );
	SDL_SetRenderLogicalPresentation( state->renderer, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX );
	init_lighting( &state->lightmap, state->renderer );
	init_dungeon( &state->dungeon, &state->player, &state->app_info );
	init_player( &state->player, SCREEN_WIDTH / 2 - 25, SCREEN_HEIGHT / 2 - 25, 32, 32 );
 	setup_dungeon( &state->dungeon );
 	init_textures( &state->textures, state->renderer );
	init_particles( &state->particles );
	return;
}
