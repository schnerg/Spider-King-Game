#include "include/render.h"


u0 render( State * state )
{
	SDL_SetRenderDrawColor( state->renderer, 255, 255, 255, 255 );
	SDL_RenderClear( state->renderer );
 	render_dungeon( &state->dungeon, &state->textures, state->renderer );
	render_player( &state->player, &state->textures, state->renderer  );
	SDL_RenderPresent( state->renderer );
	return;
}
