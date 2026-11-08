#include "include/textures.h"


u0 set_src_rect( SDL_FRect * src, i32 index )
{
	i32 x = index % 16;
	i32 y = index / 16;

	src->x = x * 32;
	src->y = y * 32;
	
	src->w = 31;
	src->h = 31;
	return;
}


SDL_Texture * load_texture(  const char * file_name, SDL_Renderer * renderer )
{
	SDL_Surface * surface = IMG_Load( file_name );
	SDL_Texture * texture = SDL_CreateTextureFromSurface( renderer, surface );
	free( surface );
	return texture;
}


u0 init_textures( Textures * textures, SDL_Renderer * renderer )
{
	textures->sheet = load_texture( "src/include/assets/tiles/tilesheet.png", renderer );
	textures->sprites = load_texture( "src/include/assets/sprits/spritesheet.png", renderer );
	textures->light_glow = load_texture( "src/include/assets/light.png", renderer );
	init_rect( &textures->src, 0, 0, 32, 32 );
	return;
}


u0 destroy_textures()
{
	return;
}
