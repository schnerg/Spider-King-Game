#include "include/lighting.h"

u0 init_lightsource( Lightsource * lightsource, i32 x, i32 y, i32 brightness )
{
	lightsource->x = x;
	lightsource->y = y;
	lightsource->brightness = brightness;
	return;
}

u0 init_lighting( LightMap * lightmap, SDL_Renderer * renderer )
{
	lightmap->lightmap = SDL_CreateTexture( renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT );
	SDL_SetTextureBlendMode( lightmap->lightmap, SDL_BLENDMODE_MOD );
	return;
}

u0 update_lighting( LightMap * lightmap, SDL_Renderer * renderer )
{
	SDL_SetRenderTarget( renderer, lightmap->lightmap );
	SDL_SetRenderDrawColor( renderer, 20, 20, 40, 255 );
	SDL_RenderClear( renderer );
	return;
}

u0 render_lighting( LightMap * lightmap, SDL_Renderer * renderer )
{
	SDL_RenderTexture( renderer, lightmap->lightmap, NULL, NULL );
	return;
}
