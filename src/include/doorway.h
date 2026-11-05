#ifndef DOORWAY_H 
#define DOORWAY_H 

#include <SDL3/SDL.h>
#include "sys/global.h"

struct Room;

typedef struct
{	
	SDL_FRect pos;
	bool open;
	struct Room * room;
}Doorway;

Doorway * init_doorway( i32 x, i32 y );

#endif
