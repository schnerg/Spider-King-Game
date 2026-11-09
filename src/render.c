#include "include/render.h"


u0 render( State * state )
{
	SDL_SetRenderTarget( state->renderer, NULL );
	SDL_SetRenderDrawColor( state->renderer, 0, 0, 0, 255 );
	SDL_RenderClear( state->renderer );
	
	// render player	
	render_dungeon( &state->dungeon, &state->textures, state->renderer );
	if( !state->dungeon.transition.animating )
		render_player( &state->player, &state->textures, state->renderer  );
	render_light_map( &state->lightmap, state->renderer );

	SDL_SetGPURenderState( state->renderer, NULL );
	SDL_RenderPresent( state->renderer );
	return;
}
