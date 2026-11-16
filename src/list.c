#include "include/list.h"


u0 init_int_list( Int_list * list )
{
	list->items = NULL;
	list->count = 0;
	list->capacity = 0;
	list->index = 0;
	return;
}


u0 remove_item( Int_list * list, i32 index )
{
	if( index < 0  || index >= list->count )
		return;
	//for( i32 i = index; i < list->count - 1; i++ )
	list->items[index] = list->items[list->count - 1];
	list->count--;
	return;
}


u0 append_to_int_list( Int_list * list, i32 id )
{
	if( id < 0 )
		return;
	if( NULL == list->items )
	{
		list->items = calloc( 1, sizeof( i32 ) );
		list->capacity = 1;
	}
	else if( list->capacity <= list->count )
	{
		list->capacity *= 2;
		list->items = realloc( list->items, list->capacity * sizeof( i32 ) );
	}
	list->items[list->count++] = id;
	return;
}


u0 init_list( List * list, i32 item_size )
{
	list->item_size = item_size;
	list->items = NULL;
	list->count = 0;
	list->capacity = 0;
	list->index = 0;
	return;
}


u0 append_to_list( List * list, u0 * item )
{
	if( NULL == list->items )
	{
		list->items = calloc( 1, list->item_size );
		list->capacity = 1;
	}
	else if( list->capacity <= list->count )
	{
		list->capacity *= 2;
		list->items = realloc( list->items, list->item_size * list->capacity );
	}
	list->items[list->count++] = item;
	return;
}
