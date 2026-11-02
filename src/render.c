#include "include/render.h"


u0 render( State * state )
{
	SDL_SetRenderDrawColor( state->renderer, 255, 255, 255, 255 );
	SDL_RenderClear( state->renderer );
	render_player( &state->player, state->renderer  );
	SDL_RenderPresent( state->renderer );
	return;
}
