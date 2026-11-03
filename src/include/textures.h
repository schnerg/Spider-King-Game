#ifndef TEXTURES_H
#define TEXTURES_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_image.h>
#include "sys/global.h"

enum{

}FLOOR_TEXTURES;

enum{

}WALL_TEXTURES;

enum
{
}PLAYER_FRAMES;


typedef struct
{
	SDL_Texture * floor;
	SDL_Texture * wall;
}Textures;


#endif
