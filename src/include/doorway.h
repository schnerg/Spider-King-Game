#ifndef DOORWAY_H 
#define DOORWAY_H 

#include <SDL3/SDL.h>
#include "sys/global.h"

//struct Room;

typedef struct
{
	f32 angle;
	SDL_FRect pos;
	bool open;
//	struct Room * room;
	i32 room_index;
}Doorway;

Doorway * init_doorway( i32 index, i32 x, i32 y, f32 angle );


#endif
