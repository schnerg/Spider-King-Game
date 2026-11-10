#ifndef LIGHTING_H
#define LIGHTING_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "sys/global.h"
#include "app_info.h"
#include "textures.h"


#define TORCH_BRIGHTNESS 300


typedef struct
{
	SDL_Texture * lightmap;
	SDL_Texture * light_glow;// = load_texture( "src/include/assets/light.png", renderer );
}LightMap;


typedef struct
{
	i32 x, y;
	i32 brightness;
	u32 color;
}Lightsource;

//u0 render_light_rgb( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer, u8 r, u8 g, u8 b );
//u0 render_light_rgb( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer, u8 r, u8 g, u8 b );
u0 render_light( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer );

u0 init_lighting( LightMap * lightmap, SDL_Renderer * renderer );

u0 init_lightsource( Lightsource * lightsource, i32 x, i32 y, i32 brightness, u32 color );
u0 change_lightsource_color( Lightsource * lightsource, u32 color );

u0 update_lighting( LightMap * lightmap, SDL_Renderer * renderer );
//u0 render_lighting( LightMap * lightmap, SDL_Renderer * renderer );
u0 render_light_map( LightMap * lightmap, SDL_Renderer * renderer );

#endif
