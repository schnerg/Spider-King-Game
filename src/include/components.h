#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "colors.h"

//compents
#define COMP_NONE					0b00000000'00000000'00000000'00000000u
#define COMP_SOLID				0b00000000'00000000'00000000'00000001u
#define COMP_POSITION			0b00000000'00000000'00000000'00000010u
#define COMP_MOVEMENT			0b00000000'00000000'00000000'00000100u
#define COMP_VISIBLE			0b00000000'00000000'00000000'00001000u
#define COMP_PLAYER				0b00000000'00000000'00000000'00010000u

#define COMP_COLOR				0b00000000'00000000'00000000'00100000u
#define COMP_COLOR_CHANGE	0b00000000'00000000'00000000'01000000u
#define COMP_LIGHTSOURCE	0b00000000'00000000'00000000'10000000u
#define COMP_ANIMATION		0b00000000'00000000'00000001'00000000u
#define COMP_STATIC				0b00000000'00000000'00000010'00000000u
#define COMP_SPRITE				0b00000000'00000000'00000100'00000000u
#define COMP_ATTACK				0b00000000'00000000'00001000'00000000u

extern enum
{
	SPRITE,
	TILE
}entityshow_type;

typedef struct
{
	SDL_FRect pos;
	SDL_FPoint center;
}Position;


typedef struct
{
	f32 direction;
	SDL_FPoint velocity;
	SDL_FPoint momentum;
	f32 friction;
	i32 max_speed;
	f32 mass;
}Movement;


typedef struct
{
	i32 sprite_id;
	bool flip;
	f32 angle;
	bool show;
	i32 type;
}Visible;

typedef struct
{
	i32 x_off, y_off;
	SDL_FRect hitbox;
}Hitbox;


#endif
