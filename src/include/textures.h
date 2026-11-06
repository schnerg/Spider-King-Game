#ifndef TEXTURES_H
#define TEXTURES_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "sys/global.h"
#include "rects.h"

extern enum
{
	EMPTY_TILE = 0,
	BRICK_WALL,
	STONE_FLOOR_F0,
	STONE_FLOOR_F1
}Tiles;

extern enum
{
	SPIDER_EATER_F0 = 0,
	RAT_F0,
	DOORWAY_CLOSED,
	DOORWAY_OPEN
}Sprites;


typedef struct
{
	SDL_FRect src;
	SDL_Texture * sheet;
	SDL_Texture * sprites;
}Textures;

u0 set_src_rect( SDL_FRect * src, i32 index );

u0 init_textures( Textures * textures, SDL_Renderer * renderer );

#endif
