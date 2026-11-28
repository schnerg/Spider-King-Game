#include "include/ui.h"


u0 init_ui( UI * ui, u8 * layout, SDL_Renderer * renderer )
{
	ui->renderer = renderer;
	ui->layout = layout;
	ui->paused = false;
	ui->checking_inventory = false;
	ui->pause = SDL_CreateTexture( renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT );
	ui->hud = SDL_CreateTexture( renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT );
	ui->inventory = SDL_CreateTexture( renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT );
	SDL_SetTextureScaleMode( ui->hud, SDL_SCALEMODE_NEAREST);
	SDL_SetTextureScaleMode( ui->inventory, SDL_SCALEMODE_NEAREST);
	SDL_SetTextureScaleMode( ui->pause, SDL_SCALEMODE_NEAREST);
	return;
}


u0 free_ui( UI * ui )
{
	SDL_DestroyTexture( ui->inventory );
	SDL_DestroyTexture( ui->hud );
	SDL_DestroyTexture( ui->pause );
	return;
}

// hud
u0 render_map( UI * ui, i32 current_room, i32 x, i32 y )
{
	SDL_FRect dest;
	
	for( i32 row = 0; row < DUNGEON_HEIGHT; row++)
	{
		for( i32 col = 0; col < DUNGEON_WIDTH; col++)
		{
			init_rect( &dest, x + col * ( CELL_SIZE / DUNGEON_WIDTH ), y + row * ( CELL_SIZE / DUNGEON_HEIGHT ) , CELL_SIZE / DUNGEON_WIDTH, CELL_SIZE/ DUNGEON_HEIGHT );
			if( row * DUNGEON_WIDTH + col == current_room )
				SDL_SetRenderDrawColorHex( ui->renderer, RED );
			else if( ui->layout[row * DUNGEON_WIDTH + col] == 0 )
				SDL_SetRenderDrawColorHex( ui->renderer, WHITE );
			else
				SDL_SetRenderDrawColorHex( ui->renderer, BLACK );
			SDL_RenderFillRect( ui->renderer, &dest);
		}
	}
	return;
}


u0 update_pause( UI * ui )
{
	SDL_SetRenderTarget( ui->renderer, ui->pause );
	SDL_SetRenderDrawColorHex( ui->renderer, BLACK_SEMI_TRANSPARENT );
	SDL_RenderClear( ui->renderer );
	SDL_SetRenderTarget( ui->renderer, NULL );
}


u0 update_hud( UI * ui, i32 current_room )
{
	SDL_SetRenderTarget( ui->renderer, ui->hud );
	SDL_SetRenderDrawColorHex( ui->renderer, TRANSPARENT );
	SDL_RenderClear( ui->renderer );
	render_map( ui, current_room,  0, 0 );
	SDL_SetRenderTarget( ui->renderer, NULL );
}


u0 render_pause( UI * ui )
{
	SDL_SetRenderTarget( ui->renderer, NULL );
	SDL_RenderTexture( ui->renderer, ui->pause, NULL, NULL );
	//SDL_SetRenderTarget( ui->renderer, NULL );
	return;
}


u0 render_hud( UI * ui )
{
	SDL_RenderTexture( ui->renderer, ui->hud, NULL, NULL );
	SDL_SetRenderTarget( ui->renderer, NULL );
	return;
}

