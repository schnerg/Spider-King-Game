#include "include/render.h"

u0 render_cursor( State * state )
{
	f32 raw_x, raw_y;
	SDL_GetMouseState( &raw_x, &raw_y );
	SDL_RenderCoordinatesFromWindow( state->renderer, raw_x, raw_y, &state->ui.mouse.x, &state->ui.mouse.y );

	SDL_SetRenderTarget( state->renderer, NULL );
	set_src_rect( &state->textures.src, CURSOR );
	SDL_FRect dest = { state->ui.mouse.x, state->ui.mouse.y, 20, 20};
	SDL_RenderTexture( state->renderer, state->textures.sprites, &state->textures.src, &dest );
	return;
}

u0 render( State * state )
{
	SDL_SetRenderTarget( state->renderer, NULL );
	SDL_SetRenderDrawColor( state->renderer, 0, 0, 0, 255 );
	SDL_RenderClear( state->renderer );

	render_dungeon( &state->dungeon, &state->textures, state->renderer );
	
	// render player	
	if( !state->dungeon.transition.animating )
		render_player( &state->player, &state->textures, state->renderer  );
	
	render_light_map( &state->lightmap, state->renderer );
	
	render_hud( &state->ui );

	if( state->ui.paused )
	{
		render_message( &state->message, ( SCREEN_WIDTH / 2) - (state->message.font_texture->w / 2 ), ( SCREEN_HEIGHT / 2) - (state->message.font_texture->h / 2) , state->renderer, state->ui.pause );
		render_pause( &state->ui );
	}	
	if( state->ui.checking_inventory )
		render_inventory( &state->ui );

	
	render_cursor( state );

	//print_app_info( state->renderer, &state->app_info );
	
	SDL_SetRenderTarget( state->renderer, NULL );
	SDL_RenderPresent( state->renderer );
	return;
}
