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

typedef struct
{
	i32 * items;
	i32 index;
	i32 count;
	i32 capacity;
}Int_list;


u0 remove_item( Int_list * list, i32 index );
u0 init_int_list( Int_list * list );
u0 append_to_int_list( Int_list * list, i32 id );

u0 init_list( List * list, i32 item_size );
u0 append_to_list( List * list, u0 * item );


#endif
