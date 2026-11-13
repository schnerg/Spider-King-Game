#ifndef STATE_H
#define STATE_H

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "lighting.h"
#include "particles.h"
#include "app_info.h"
#include "text.h"
#include "ui.h"
#include "player.h"
#include "inventory.h"
#include "dungeon.h"
#include "textures.h"


typedef struct
{
	App_info app_info;
	Dungeon dungeon;
	LightMap lightmap;
	
	SDL_Window * window;
	SDL_Renderer * renderer;
	Text message;
	Fonts fonts;
	
	Player player;
	Inventory inventory;
	Textures textures;
	Particles particles;
	UI ui;
}State;

#endif
