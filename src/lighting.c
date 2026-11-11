#include "include/lighting.h"

//u0 init_lightsource( Lightsource * lightsource, i32 x, i32 y, i32 brightness )
u0 change_lightsource_color( Lightsource * lightsource, u32 color )
{
	lightsource->color = color;
	return;
}

u0 init_lightsource( Lightsource * lightsource, i32 x, i32 y, i32 brightness, u32 color )
{
	lightsource->x = x;
	lightsource->y = y;
	lightsource->brightness = brightness;
	lightsource->color = color;
	return;
}


u0 init_lighting( LightMap * lightmap, SDL_Renderer * renderer )
{
	lightmap->lightmap = SDL_CreateTexture( renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT );
	lightmap->light_glow = load_texture( "src/include/assets/light.png", renderer );
	SDL_SetTextureBlendMode( lightmap->lightmap, SDL_BLENDMODE_MOD );
	return;
}


u0 update_lighting( LightMap * lightmap, SDL_Renderer * renderer )
{
	SDL_SetRenderTarget( renderer, lightmap->lightmap );
	SDL_SetRenderDrawColor( renderer, 20, 20, 40, 255 );
	SDL_RenderClear( renderer );
	SDL_SetRenderTarget( renderer, NULL );
	return;
}

//u0 render_light_color( LightMap * lightmap, Lightsource * lightsource, SDL_FColor * color )

u0 render_light( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer )
{
	SDL_SetRenderTarget( renderer, lightmap->lightmap );
	SDL_SetTextureColorMod( lightmap->light_glow, (u8)(lightsource->color>>24), (u8)(lightsource->color>>16), (u8)(lightsource->color>>8) );
	SDL_SetTextureBlendMode( lightmap->light_glow, SDL_BLENDMODE_ADD );
	SDL_FRect dest = { lightsource->x - lightsource->brightness, lightsource->y - lightsource->brightness, lightsource->brightness *2.0f, lightsource->brightness *2.0f };
	SDL_RenderTexture( renderer, lightmap->light_glow, NULL, &dest );
	SDL_SetRenderTarget( renderer, NULL );
	return;
}


u0 render_light_map( LightMap * lightmap, SDL_Renderer * renderer )
{
	SDL_SetRenderTarget( renderer, NULL );
	SDL_RenderTexture( renderer, lightmap->lightmap, NULL, NULL );
	return;
}
