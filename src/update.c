#include "include/update.h"


u0 update( State * state )
{ 
	if( state->dungeon.transition.animating )
	{	
		f64 offset = ( state->dungeon.transition_dir < 2 )? ( ( ROOM_HEIGHT * CELL_SIZE ) - CELL_SIZE ) / ROOM_TRANSITION_FRAMES  : ( ( ROOM_WIDTH * CELL_SIZE ) - CELL_SIZE ) / ROOM_TRANSITION_FRAMES ;
		offset = ( state->dungeon.transition_dir % 2 == 0 )? offset: -offset;
		
		i32 init_offset = ( state->dungeon.transition_dir < 2 )? ( ROOM_HEIGHT 	* CELL_SIZE ) - CELL_SIZE: ( ROOM_WIDTH * CELL_SIZE ) - CELL_SIZE; 
		init_offset = ( state->dungeon.transition_dir % 2 == 0 )? -init_offset : init_offset;

		if( state->dungeon.transition.frame_count == 0 )
		{
			if( state->dungeon.transition_dir < 2 )
				state->dungeon.rooms[state->dungeon.next_room_index]->y_offset = init_offset;
			else
				state->dungeon.rooms[state->dungeon.next_room_index]->x_offset = init_offset ;
		}

		if( update_animation( &state->dungeon.transition, state->app_info.delta_time ) ) 
		{	
			if( 2 > state->dungeon.transition_dir )
			{
				state->dungeon.rooms[state->dungeon.current_room_index]->y_offset += offset;
				state->dungeon.rooms[state->dungeon.next_room_index]->y_offset += offset;	
			}	
			else
			{
				state->dungeon.rooms[state->dungeon.current_room_index]->x_offset += offset;
				state->dungeon.rooms[state->dungeon.next_room_index]->x_offset += offset;	
			}

			if( state->dungeon.transition.frame_count > ROOM_TRANSITION_FRAMES )
			{
					state->dungeon.rooms[state->dungeon.next_room_index]->x_offset = 0;
					state->dungeon.rooms[state->dungeon.next_room_index]->y_offset = 0;
				state->dungeon.current_room_index = state->dungeon.next_room_index;
				end_animation( &state->dungeon.transition );
			}
		}
	}

	for( i32 y = 0; y < DUNGEON_HEIGHT; y++ )
	{
		for( i32 x = 0; x < DUNGEON_WIDTH; x++ )
		{
			i32 index = y * DUNGEON_WIDTH + x;
			if( 0 == state->dungeon.layout[index] )
				printf(".");
			else if( index == state->dungeon.current_room_index )
				printf("@");
			else
				printf("#");
		}
		printf( "\n" );
	}
	update_dungeon( &state->dungeon, &state->app_info );
	return;
}
