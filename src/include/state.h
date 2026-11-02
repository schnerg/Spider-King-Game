#ifndef STATE_H
#define STATE_H

#include <SDL3/SDL.h>
#include "sys/global.h"

typedef struct
{
	bool done;
	i32 width, height;
	SDL_Window * window;
	SDL_Renderer * renderer;
}State;

#endif
