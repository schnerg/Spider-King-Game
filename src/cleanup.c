#include "include/cleanup.h"


u0 quit( State * state)
{
	SDL_DestroyWindow( state->window );
	SDL_DestroyRenderer( state->renderer );
	SDL_DestroyTexture( state->textures.sheet );
	SDL_Quit();
	return;
}
