#ifndef STATE_H
#define STATE_H

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "lighting.h"
#include "particles.h"
#include "app_info.h"
#include "text.h"
#include "ui.h"
#include "inventory.h"
#include "dungeon.h"
#include "textures.h"


typedef struct
{
	App_info app_info;
	Dungeon dungeon;
	Entity_manager entity_manager;	
	LightMap lightmap;
	
	SDL_Window * window;
	SDL_Renderer * renderer;
	Text message;
	Fonts fonts;
	
	Inventory inventory;
	Textures textures;
	UI ui;
}State;

#endif
