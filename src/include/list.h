#ifndef LIST_H
#define LIST_H

#include "sys/global.h"

typedef struct
{
	u0 ** items;
	u64 item_size;
	i32 index;
	i32 count;
	i32 capacity;
}List;

u0 init_list( List * list, i32 item_size );
u0 append_to_list( List * list, u0 * item );


#endif
