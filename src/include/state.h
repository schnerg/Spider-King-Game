#ifndef STATE_H
#define STATE_H

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "player.h"


typedef struct
{	
	i32 FPS;
	f64 delta_time;
	i32 width, height;
	bool running;
}App_info;


typedef struct
{
	App_info app_info;
	SDL_Window * window;
	SDL_Renderer * renderer;
	Player player;
}State;

#endif
