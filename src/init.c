#include "include/init.h"


u0 print_SDL3_library_info()
{
	const i32 compiled = SDL_VERSION;
	const i32 linked = SDL_GetVersion();
	SDL_Log( "compiled agianst sdl version %i.%i.%i ...\n", SDL_VERSIONNUM_MAJOR(compiled), SDL_VERSIONNUM_MINOR(compiled), SDL_VERSIONNUM_MICRO(compiled) );
	SDL_Log( "linking against version %i.%i.%i ...\n", SDL_VERSIONNUM_MAJOR(linked), SDL_VERSIONNUM_MINOR(linked), SDL_VERSIONNUM_MICRO(linked) );
	return;
}

u0 print_SDL3_render_info()
{
	SDL_Log("availble renderer drivers:");
	for( i32 i = 0; i< SDL_GetNumRenderDrivers(); i++ )
		SDL_Log( "%i %s", i + 1, SDL_GetRenderDriver(i) );
	return;
}


u0 init( State * state )
{
	srand( time( NULL ) );
 	init_app_info( &state->app_info );
	
	if( !SDL_Init( SDL_INIT_VIDEO ) )
		die("could not init SDL! D:")
	//SDL_SetHint(SDL_HINT_SHUTDOWN_DBUS_ON_QUIT, "1");
	
	state->window = SDL_CreateWindow( "spiderking", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE );
	if( state->window == NULL )
		die("could not create window! D:");
	//SDL_SetDefaultTextureScaleMode(state->renderer, SDL_SCALEMODE_NEAREST);
	print_SDL3_library_info();
	print_SDL3_render_info();
	//state->renderer = SDL_CreateGPURenderer( NULL, state->window );
	
	state->renderer = SDL_CreateRenderer( state->window, NULL );
	if( state->renderer == NULL )
	{
		printf( "%s\n", SDL_GetError() );
		die("could not create renderer");
	}
	SDL_SetRenderLogicalPresentation( state->renderer, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX );

	//SDL_SetRenderLogicalPresentation( state->renderer, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
	SDL_HideCursor();	
	init_entity_manager( &state->entity_manager );
	create_entity( &state->entity_manager, PLAYER_ID, SCREEN_WIDTH/2,SCREEN_HEIGHT/2, 0, 0);
	init_dungeon( &state->dungeon, &state->app_info , &state->entity_manager );
 	
	init_textures( &state->textures, state->renderer );
 	setup_dungeon( &state->dungeon );
	init_lighting( &state->lightmap, state->renderer );
	init_ui( &state->ui, state->dungeon.layout, state->renderer );
	
	init_ttf( &state->fonts );
	init_text( &state->message, "paused", WHITE, state->fonts.paragraph, state->renderer );
	//render_message( &state->text );
	return;
}
