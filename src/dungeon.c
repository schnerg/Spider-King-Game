#include "include/dungeon.h"

u0 generate_dungeon_layout( Dungeon * dungeon );

u0 init_dungeon( Dungeon * dungeon, Player * player, App_info * app_info, Particles * particles )
{
	for( i32 i = 0; i < NUM_OF_POSSIBLE_ROOMS; i++ )
		dungeon->rooms[i] = NULL;
	dungeon->player = player;
	dungeon->app_info = app_info;
	dungeon->particles = particles;
	start_animation( &dungeon->transition, false, 1000 / ROOM_TRANSITION_FRAMES );
	return;
}

u0 update_dungeon( Dungeon * dungeon, LightMap * lightmap, SDL_Renderer * renderer )
{
	if( dungeon->transition.animating )
	{	
		f64 offset = ( dungeon->transition_dir < 2 )? ( ( ROOM_HEIGHT * CELL_SIZE ) - CELL_SIZE ) / ROOM_TRANSITION_FRAMES  : ( ( ROOM_WIDTH * CELL_SIZE ) - CELL_SIZE ) / ROOM_TRANSITION_FRAMES ;
		offset = ( dungeon->transition_dir % 2 == 0 )? offset: -offset;
		
		i32 init_offset = ( dungeon->transition_dir < 2 )? ( ROOM_HEIGHT 	* CELL_SIZE ) - CELL_SIZE: ( ROOM_WIDTH * CELL_SIZE ) - CELL_SIZE; 
		init_offset = ( dungeon->transition_dir % 2 == 0 )? -init_offset : init_offset;

		if( dungeon->transition.frame_count == 0 )
		{
			if( dungeon->transition_dir < 2 )
				dungeon->rooms[dungeon->next_room_index]->y_offset = init_offset;
			else
				dungeon->rooms[dungeon->next_room_index]->x_offset = init_offset ;
		}
		if( update_animation( &dungeon->transition, dungeon->app_info->delta_time ) ) 
		{	
			if( 2 > dungeon->transition_dir )
			{
				dungeon->rooms[dungeon->current_room_index]->y_offset += offset;
				dungeon->rooms[dungeon->next_room_index]->y_offset += offset;	
			}	
			else
			{
				dungeon->rooms[dungeon->current_room_index]->x_offset += offset;
				dungeon->rooms[dungeon->next_room_index]->x_offset += offset;	
			}
			if( dungeon->transition.frame_count > ROOM_TRANSITION_FRAMES )
			{
				dungeon->rooms[dungeon->next_room_index]->x_offset = 0;
				dungeon->rooms[dungeon->next_room_index]->y_offset = 0;
				dungeon->current_room_index = dungeon->next_room_index;
				end_animation( &dungeon->transition );
			}
		}
	}
	else 
		update_room( &dungeon->transition, &dungeon->next_room_index, &dungeon->transition_dir, dungeon->rooms[dungeon->current_room_index], lightmap, renderer );
}

i32 get_neighbour_count( Dungeon * dungeon, i32 index )
{
	i32 count = 0;

	// check left;
	if( index > 1 && dungeon->layout[index - 1] != 0 )
		count++;
	// check right
	if( index < NUM_OF_POSSIBLE_ROOMS - 1 && dungeon->layout[index + 1] != 0 )
		count++;
	// check below	
	if( index < NUM_OF_POSSIBLE_ROOMS - 1 - DUNGEON_WIDTH && dungeon->layout[index + DUNGEON_WIDTH] != 0 )
		count++;

	if( index > DUNGEON_WIDTH && dungeon->layout[index - DUNGEON_WIDTH] != 0 )
		count++;
	return count;
}


bool visit_cell( Dungeon * dungeon, i32 index )
{
	if( dungeon->layout[index] != 0 || get_neighbour_count( dungeon, index ) > 1 || dungeon->room_count > MAX_ROOMS || rand_in_range( 1, 2) == 1 )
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

	for( i32 i = 0; i < NUM_OF_POSSIBLE_ROOMS; i++ )
		if( dungeon->rooms[i] != NULL )
			free_room( dungeon->rooms[i] );
		 
	for( i32 i = 0; i < NUM_OF_POSSIBLE_ROOMS; i++ )
		dungeon->layout[i] = 0;
	for( i32 i = 0; i < dungeon->queue.count; i++ )
		free( dungeon->queue.items[i] );
	for( i32 i = 0; i < dungeon->end_rooms.count; i++ )
		free( dungeon->end_rooms.items[i] );

	init_list( &dungeon->queue, sizeof( i32 * ) );
	init_list( &dungeon->end_rooms, sizeof( i32 * ) );
	
	dungeon->room_count = 0;

	i32 index = rand_in_range( 0, NUM_OF_POSSIBLE_ROOMS - 1 );
	dungeon->start_room = index;
	dungeon->current_room_index = index;
	visit_cell( dungeon, index );
	generate_dungeon_layout( dungeon );
	return;
}

u0 generate_dungeon_layout( Dungeon * dungeon )
{
	i32 * queue;
	i32 index;
	i32 x;
	bool created;
	while( dungeon->queue.index < dungeon->queue.count )
	{
		queue = dungeon->queue.items[dungeon->queue.index++];
		index = *queue;
		
		x = index % DUNGEON_HEIGHT;

		created = false;

		if( x > 1 )
			created = (created == true)? true: visit_cell( dungeon, index - 1);

		if( x < DUNGEON_WIDTH - 1 )
			created = (created == true)? true: visit_cell( dungeon, index + 1);

		if( index > ( DUNGEON_WIDTH * 2 ) )
			created = (created == true)? true: visit_cell( dungeon, index - DUNGEON_WIDTH );
		
		if( index < ( NUM_OF_POSSIBLE_ROOMS - 1 ) - ( DUNGEON_WIDTH * 2 )  )
			created = (created == true)? true: visit_cell( dungeon, index + DUNGEON_WIDTH );

		if( false == created )
		{
			i32 * i = calloc( 1, sizeof( i32 ) );
			*i = index;
			append_to_list( &dungeon->end_rooms, i );
		}
	}

	if( dungeon->room_count < MIN_ROOMS )
	{
		setup_dungeon( dungeon );
		return;
	}
/*	
	for( i32 y = 0; y < DUNGEON_HEIGHT; y++ )
	{
		for( i32 x = 0; x < DUNGEON_WIDTH; x++ )
		{
			index = y * DUNGEON_WIDTH + x;
			if( 0 == dungeon->layout[index] )
				printf(".");
			else if( index == dungeon->start_room )
				printf("@");
			else
				printf("#");
		}
		printf( "\n" );
	}
*/
	for( i32 i = 0; i < dungeon->queue.count; i++ )
		free( dungeon->queue.items[i] );
	for( i32 i = 0; i < dungeon->end_rooms.count; i++ )
		free( dungeon->end_rooms.items[i] );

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

u0 render_dungeon( Dungeon * dungeon, Textures * textures, SDL_Renderer * renderer )
{
	render_room( dungeon->rooms[dungeon->current_room_index], textures, renderer );
	if( dungeon->transition.animating )
		render_room( dungeon->rooms[dungeon->next_room_index], textures, renderer );
	return;
}
