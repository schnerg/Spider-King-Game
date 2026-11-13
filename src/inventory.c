#include "include/inventory.h"

#define I_CELL_SIZE 32

u0 update_inventory( Inventory * inv, Textures * textures, UI * ui )
{
	SDL_SetRenderTarget( ui->renderer, ui->inventory );
	SDL_SetRenderDrawColorHex( ui->renderer, BLACK_SEMI_TRANSPARENT );
	SDL_RenderClear( ui->renderer );
	
	// draw inventory;
	i32 x = ( SCREEN_WIDTH / 2 ) - (INVENTORY_WIDTH * I_CELL_SIZE) / 2;	
	i32 y = (( SCREEN_HEIGHT / 4 ) * 3) - (INVENTORY_HEIGHT * I_CELL_SIZE) / 2;	
	//i32 y = 0;	
	i32 index;
	
	SDL_FRect dest = { x, y, INVENTORY_WIDTH * I_CELL_SIZE, INVENTORY_HEIGHT * I_CELL_SIZE }; // = { 0, 0, I_CELL_SIZE, I_CELL_SIZE };
	SDL_SetRenderDrawColorHex( ui->renderer, BACKGROUND_COLOR );
	SDL_RenderFillRect( ui->renderer, &dest );

	for( i32 row = 0; row < INVENTORY_HEIGHT; row++ )
	{
		for( i32 col = 0; col < INVENTORY_WIDTH; col++ )
		{
			index = row * INVENTORY_WIDTH + col;
			init_rect( &dest, col * I_CELL_SIZE + x, row * I_CELL_SIZE + y, I_CELL_SIZE - 1, I_CELL_SIZE - 1 );
			if( inv->items[index].type == 0 )
			{
				SDL_SetRenderDrawColorHex( ui->renderer, BACKGROUND_COLOR_2 );
				SDL_RenderFillRect( ui->renderer, &dest );
				continue;
			}
			else if( inv->items[index].type == BOMB_ID )
				set_src_rect( &textures->src, BOMB_F0  );
			SDL_SetRenderDrawColorHex( ui->renderer, FADED_BLUE );
			SDL_RenderFillRect( ui->renderer, &dest );
			SDL_RenderTexture( ui->renderer, textures->sprites, &textures->src, &dest );
		}
	}
	SDL_SetRenderTarget( ui->renderer, NULL );
}


u0 render_inventory( UI * ui )
{
	SDL_SetRenderTarget( ui->renderer, NULL );
	SDL_RenderTexture( ui->renderer, ui->inventory, NULL, NULL );
	return;
}


u0 init_inventory( Inventory * inv )
{
	for( i32 i = 0; i < INVENTORY_SIZE; i++ )
		inv->items[i].type = BOMB_ID;
	inv->count = 0;
	return;
}
