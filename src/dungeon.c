#include "include/dungeon.h"

bool generate_dungeon_layout( Dungeon * dungeon );


u0 free_dungeon( Dungeon * dungeon )
{
	for( i32 i = 0; i < NUM_OF_POSSIBLE_ROOMS; i++ )
	{
		if( dungeon->rooms[i] != NULL )
			free_room( dungeon->rooms[i] );
	}
}

u0 init_dungeon( Dungeon * dungeon, Player * player, App_info * app_info, Particles * particles )
{
	for( i32 i = 0; i < NUM_OF_POSSIBLE_ROOMS; i++ )
		dungeon->rooms[i] = NULL;
	dungeon->player = player;
	dungeon->app_info = app_info;
	dungeon->particles = particles;
	start_animation( &dungeon->transition, false, 1 / ROOM_TRANSITION_FRAMES );
	
	init_list( &dungeon->queue, sizeof( i32 * ) );
	init_list( &dungeon->end_rooms, sizeof( i32 * ) );
	return;
}


u0 update_dungeon( Dungeon * dungeon, LightMap * lightmap, SDL_Renderer * renderer )
{
	if( dungeon->transition.animating )
	{	
		
		if( dungeon->transition.frame_count == 0 )
		{
			dungeon->transition.start_val = ( dungeon->transition_dir < 2 )? ( ROOM_HEIGHT 	* CELL_SIZE ) - CELL_SIZE: ( ROOM_WIDTH * CELL_SIZE ) - CELL_SIZE; 
			dungeon->transition.start_val = ( dungeon->transition_dir % 2 == 0 )? -dungeon->transition.start_val : dungeon->transition.start_val;
			dungeon->transition.end_val = 0;// ( dungeon->transition_dir % 2 == 0 )? -init_offset : init_offset;
			dungeon->transition.current_val = dungeon->transition.start_val;
		}	
		update_animation( &dungeon->transition, dungeon->app_info->delta_time );
		f64 t = dungeon->transition.accumulator / dungeon->transition.ms_per_frame;
		if( t > 1.0)
			t = 1.0;

		dungeon->transition.current_val = dungeon->transition.start_val + ( dungeon->transition.end_val - dungeon->transition.start_val ) * (f64)t;

		if( dungeon->transition_dir < 2 )
		{
			dungeon->rooms[dungeon->next_room_index]->y_offset = dungeon->transition.current_val;
			dungeon->rooms[dungeon->current_room_index]->y_offset = dungeon->transition.current_val - dungeon->transition.start_val ;
		}
		else
		{
			dungeon->rooms[dungeon->next_room_index]->x_offset = dungeon->transition.current_val ;
			dungeon->rooms[dungeon->current_room_index]->x_offset = dungeon->transition.current_val - dungeon->transition.start_val;
		}
		
		if( t >= 1.0 )
		{
			dungeon->current_room_index = dungeon->next_room_index;
			end_animation( &dungeon->transition );
		}
	}
	else 
		update_room( &dungeon->transition, &dungeon->next_room_index, &dungeon->transition_dir, dungeon->rooms[dungeon->current_room_index], lightmap, renderer );
}

i32 get_neighbour_count( Dungeon * dungeon, i32 index )
{
	return dungeon->layout[index - DUNGEON_WIDTH] + dungeon->layout[index + DUNGEON_WIDTH] + dungeon->layout[index + 1] + dungeon->layout[index - 1];
}


bool visit_cell( Dungeon * dungeon, i32 index )
{
	if( dungeon->room_count >= MAX_ROOMS )
		return false;
	if( dungeon->layout[index] != 0 || get_neighbour_count( dungeon, index ) > 1 ) //  || dungeon->room_count > MAX_ROOMS || rand() % 2 == 0 ) 
		return false;
	if( rand() % 2 == 0 )
		return false;
	dungeon->layout[index] = 1;
	dungeon->room_count++;
	i32 * i = calloc( 1, sizeof( i32 ) );
	*i = index;
	append_to_list( &dungeon->queue, i );
	return true;
}


u0 setup_dungeon( Dungeon * dungeon )
{	
	bool done = false;
	while( !done )
	{
		for( i32 i = 0; i < NUM_OF_POSSIBLE_ROOMS; i++ )
		{
			if( dungeon->rooms[i] != NULL )
				free_room( dungeon->rooms[i] );
			dungeon->rooms[i] = NULL;
		}
		for( i32 i = 0; i < NUM_OF_POSSIBLE_ROOMS; i++ )
			dungeon->layout[i] = 0;
		for( i32 i = 0; i < dungeon->queue.count; i++ )
			free( dungeon->queue.items[i] );
		if( dungeon->queue.items != NULL )
			free( dungeon->queue.items );
		for( i32 i = 0; i < dungeon->end_rooms.count; i++ )
			free( dungeon->end_rooms.items[i] );
		if( dungeon->end_rooms.items != NULL )
			free( dungeon->end_rooms.items );

		init_list( &dungeon->queue, sizeof( i32 * ) );
		init_list( &dungeon->end_rooms, sizeof( i32 * ) );
		
		dungeon->room_count = 0;

		i32 index = rand_in_range( ROOM_WIDTH, NUM_OF_POSSIBLE_ROOMS - ROOM_WIDTH + 1 );
		dungeon->start_room = index;
		dungeon->current_room_index = index;
		visit_cell( dungeon, index );
 		done = generate_dungeon_layout( dungeon );
	}

		for( i32 i = 0; i < dungeon->queue.count; i++ )
			free( dungeon->queue.items[i] );
		if( dungeon->queue.items != NULL )
			free( dungeon->queue.items );
		for( i32 i = 0; i < dungeon->end_rooms.count; i++ )
			free( dungeon->end_rooms.items[i] );
		if( dungeon->end_rooms.items != NULL )
			free( dungeon->end_rooms.items );

		init_list( &dungeon->queue, sizeof( i32 * ) );
		init_list( &dungeon->end_rooms, sizeof( i32 * ) );
		
		// actually genrate rooms;
		for( i32 i = 0; i < NUM_OF_POSSIBLE_ROOMS; i++ )
		{
			if( 0 < dungeon->layout[i] )
				dungeon->rooms[i] = generate_room( dungeon->player, dungeon->layout, i, DUNGEON_WIDTH, DUNGEON_HEIGHT, dungeon->app_info, dungeon->particles );
		}
		dungeon->current_room = dungeon->rooms[dungeon->start_room];	
	
return;
}

bool generate_dungeon_layout( Dungeon * dungeon )
{
	i32 *queue;
	i32 index;
	i32 x;
	while( dungeon->queue.index < dungeon->queue.count )
	{
		queue = (i32*)dungeon->queue.items[dungeon->queue.index++];
		index = *queue;
		x = index % DUNGEON_HEIGHT;
		bool branch_left = false;
		bool branch_right = false;
		bool branch_up = false;
		bool branch_down = false;
		if( x > 1 ) branch_left = visit_cell( dungeon, index - 1);
		if( x < DUNGEON_WIDTH - 1 ) branch_right = visit_cell( dungeon, index + 1);
		if( index > ( DUNGEON_WIDTH * 2 )  ) branch_up =  visit_cell( dungeon, index - DUNGEON_WIDTH );
		if( index < ( NUM_OF_POSSIBLE_ROOMS ) - ( DUNGEON_WIDTH * 2 )  ) branch_down = visit_cell( dungeon, index + DUNGEON_WIDTH );
		bool created =  branch_left || branch_right || branch_up || branch_down ;
		if( false == created )
		{
			i32 * i = calloc( 1, sizeof( i32 ) );
			*i = index;
			append_to_list( &dungeon->end_rooms, i );
		}
	}

	if( dungeon->room_count < MIN_ROOMS || dungeon->end_rooms.count < MIN_END_ROOMS )
	{
		return false;
	}

	return true;
}



u0 render_dungeon( Dungeon * dungeon, Textures * textures, SDL_Renderer * renderer )
{
	render_room( dungeon->rooms[dungeon->current_room_index], textures, renderer, dungeon->transition.animating );
	if( dungeon->transition.animating )
		render_room( dungeon->rooms[dungeon->next_room_index], textures, renderer, dungeon->transition.animating );
	return;
}
