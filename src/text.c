#include "include/text.h"


u0 init_ttf( Fonts * fonts )
{
	if( !TTF_Init() )
		die( "could not init ttf!" );
	fonts->paragraph = TTF_OpenFont( "src/include/fonts/font.ttf", PARAGRAPH_FONT_SIZE );
	return;
}


u0 quit_ttf( Fonts * fonts )
{
	if( fonts->paragraph != NULL )
		TTF_CloseFont( fonts->paragraph );
	TTF_Quit();
}



u0 free_text( Text * text )
{
	if( text->font_texture != NULL )
		SDL_DestroyTexture( text->font_texture );
	return;
}



u0 init_text( Text * text, char * message, u32 color, TTF_Font * font, SDL_Renderer * renderer )
{
	SDL_Surface * surface = TTF_RenderText_Solid( font, message, 0, hex_to_SDL_Color( color ) );
	text->font_texture = SDL_CreateTextureFromSurface( renderer, surface ); 
	SDL_DestroySurface( surface );
	return;
}


u0 render_message( Text * text, f32 x, f32 y, SDL_Renderer * renderer, SDL_Texture * target )
{
	SDL_SetRenderTarget( renderer, target );
	SDL_FRect dest = { x, y, text->font_texture->w, text->font_texture->h };
	SDL_RenderTexture( renderer, text->font_texture, NULL, &dest );
	SDL_SetRenderTarget( renderer, NULL );
	return;
}

