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
	STONE_FLOOR_F1,
	STONE_FLOOR_F2,
	STONE_FLOOR_F3,
}Tiles;

extern enum
{
	SPIDER_EATER_F0 = 0,
	RAT_F0,
	DOORWAY_CLOSED,
	DOORWAY_OPEN,
	SPIDER_MAGE_F0,
	SWORD_GUY_F0,
	SPIDER_EATER_F1,
	DEFUALT_GUY_F0,
	SPIDER_MAGE_F1,
	TORCH_F0,
	SWORD_GUY_F1,
	SPIDER_EATER_F2,
	SPIDER_KING_F0,
	FROG_KING_F0,
}Sprites;


typedef struct
{
	SDL_FRect src;
	SDL_Texture * sheet;
	SDL_Texture * sprites;
	SDL_Texture * light_glow;
}Textures;

u0 set_src_rect( SDL_FRect * src, i32 index );

u0 init_textures( Textures * textures, SDL_Renderer * renderer );
SDL_Texture * load_texture(  const char * file_name, SDL_Renderer * renderer );

#endif
