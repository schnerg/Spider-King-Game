#include "include/render.h"


u0 render( State * state )
{
	SDL_RenderPresent( state->renderer );
	return;
}
