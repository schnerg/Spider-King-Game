#ifndef DOORWAY_H 
#define DOORWAY_H 

#include "sys/global.h"

struct Room;

typedef struct
{	
	bool open;
	struct Room * room;
}Doorway;

#endif
