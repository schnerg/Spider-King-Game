#include "include/player.h"


u0 init_player( Player * player, i32 x, i32 y, i32 w, i32 h )
{
	player->pos.x = x;
	player->pos.y = y;
	player->pos.w = w;
	player->pos.h = h;
	player->speed = 0.5;
	return;
}


u0 render_player( Player * player, SDL_Renderer * renderer )
{
	SDL_SetRenderDrawColor( renderer, 0, 0, 0, 255 );
	SDL_RenderFillRect( renderer, &player->pos );
	return;	
}
