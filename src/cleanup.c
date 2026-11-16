#include "include/cleanup.h"


u0 quit( State * state)
{
	free_dungeon( &state->dungeon );
 	free_entity_manager( &state->entity_manager );
	//free_player( &state->player );
	SDL_DestroyWindow( state->window );
	SDL_DestroyRenderer( state->renderer );
	SDL_DestroyTexture( state->textures.sheet );
	SDL_DestroyTexture( state->textures.sprites );
	SDL_DestroyTexture( state->textures.light_glow );
	free_text( &state->message );
	quit_ttf( &state->fonts );
	free_ui( &state->ui );
	SDL_Quit();
	return;
}
