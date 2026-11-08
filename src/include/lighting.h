#ifndef LIGHTING_H
#define LIGHTING_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "sys/global.h"
#include "app_info.h"

typedef struct
{
	SDL_Texture * lightmap;
}LightMap;


typedef struct
{
	i32 x, y;
	i32 brightness;
}Lightsource;

u0 init_lighting( LightMap * lightmap, SDL_Renderer * renderer );
u0 init_lightsource( Lightsource * lightsource, i32 x, i32 y, i32 brightness );

u0 update_lighting( LightMap * lightmap, SDL_Renderer * renderer );
u0 render_lighting( LightMap * lightmap, SDL_Renderer * renderer );

#endif
