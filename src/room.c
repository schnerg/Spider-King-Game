#include "include/room.h"


u0 free_room( Room * room )
{
	for( i32 i = 0; i < 4; i++ )
		if( NULL != room->doors[i] )
			free( room->doors[i] );
	free( room );
	return;
}


Room * generate_room( Player * player, i8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height )
{
	Room * room = calloc( 1, sizeof( Room ) );
	room->player = player;
	room->x_offset = 0;
	room->y_offset = 0;
	i32 num_of_possible_rooms = dungeon_width * dungeon_height;
	// check if needs doorway	
	for( i32 i = 0; i < 4; i++ )
		room->doors[i] = NULL;
	
	// check left
	if( index > 1 && layout[index - 1] != 0 )
		room->doors[DOOR_LEFT] = init_doorway( index - 1, 0, ( ROOM_HEIGHT / 2 ) * CELL_SIZE );

	// check right 
	if( index < num_of_possible_rooms  && layout[index + 1] != 0 )
		room->doors[DOOR_RIGHT] = init_doorway( index + 1,  ( ROOM_WIDTH - 1 ) * CELL_SIZE , ( ROOM_HEIGHT / 2 ) * CELL_SIZE );

	// check down 
	if( index < num_of_possible_rooms - dungeon_width && layout[index + dungeon_width] != 0 )
		room->doors[DOOR_DOWN] = init_doorway( index + dungeon_width, ( ROOM_WIDTH / 2 ) * CELL_SIZE,  ( ROOM_HEIGHT - 1 ) * CELL_SIZE );

	// check up
	if( index > dungeon_width && layout[index - dungeon_width] != 0 )
		room->doors[DOOR_UP] = init_doorway( index - dungeon_width, ( ROOM_WIDTH / 2 ) * CELL_SIZE, 0 );



	//generate walls && floors; TILES
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			if( 0 == x && 0 == y ) // top left corner;
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL );
			else if(  ROOM_WIDTH - 1 == x && 0 == y ) // top left corner;
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL );
			else if( 0 == x && ROOM_HEIGHT - 1 == y ) // bottom left corner
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL );
			else if( 0 == x && ROOM_HEIGHT - 1 == y ) // bottom left corner
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL );
			else if( ROOM_WIDTH - 1 == x && ROOM_HEIGHT - 1 == y ) // bottom left corner
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL );

			// random walls
			else if( 0 == x ) // left wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL );
			else if( ROOM_WIDTH - 1  == x ) // right wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL );
			else if( 0  == y ) // top wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL);
			else if( ROOM_HEIGHT - 1  == y )//bottom wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL );
			else // random floor tiles
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], rand_in_range( STONE_FLOOR_F0, STONE_FLOOR_F1 ) );
		}
	}
	return room;
}


u0 render_room( Room * room, Textures * textures, SDL_Renderer * renderer )
{
	SDL_SetRenderDrawColor( renderer, 0, 0, 0, 255 );
	SDL_FRect dest = { 0, 0, CELL_SIZE, CELL_SIZE };
	i32 id;
	for( i32 y = 0; y < ROOM_HEIGHT; y++ )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			id = room->tiles[y * ROOM_WIDTH + x].id;
			set_src_rect( &textures->src, id );
			init_rect( &dest,( x * CELL_SIZE )+ room->x_offset,( y * CELL_SIZE) + room->y_offset, CELL_SIZE, CELL_SIZE );
			if( EMPTY_TILE == id )
				SDL_RenderFillRect( renderer, &dest );
			else
				SDL_RenderTexture( renderer, textures->sheet, &textures->src, &dest );
		}
	}
	// render_doors()
	for( i32 i = 0; i < 4; i++ )
	{
		if( NULL != room->doors[i] )
		{
			init_rect( &dest, room->doors[i]->pos.x + room->x_offset, room->doors[i]->pos.y + room->y_offset, CELL_SIZE, CELL_SIZE );
			if( room->doors[i]->open )
			{
				set_src_rect( &textures->src, DOORWAY_OPEN );
				SDL_RenderTexture( renderer, textures->sprites, &textures->src, &dest );
			}
			else if( !room->doors[i]->open )
			{
				set_src_rect( &textures->src, DOORWAY_CLOSED );
				SDL_RenderTexture( renderer, textures->sprites, &textures->src, &dest );
			}
		}
	}
	return;
}


u0 update_room( Animation * animation, i32 * next_room, i32 * dir, Room * room )
{
	if( !animation->animating )
	{
		for( i32 i = 0; i < 4; i++ )
		{
			if( NULL != room->doors[i] )
				if( is_touching( &room->player->pos, &room->doors[i]->pos ) )
				{
					start_animation( animation, true, 1000 / ROOM_TRANSITION_FRAMES );
					*next_room = room->doors[i]->room_index;
					*dir = i;

					if( i == DOOR_UP )
						init_rect( &room->player->pos, room->player->pos.x, ( ( ROOM_HEIGHT * CELL_SIZE ) - CELL_SIZE) - CELL_SIZE, CELL_SIZE, CELL_SIZE );
					if( i == DOOR_DOWN )
						init_rect( &room->player->pos, room->player->pos.x, CELL_SIZE + 1, CELL_SIZE, CELL_SIZE );
					if( i == DOOR_LEFT )
						init_rect( &room->player->pos,( ( ROOM_WIDTH * CELL_SIZE) - CELL_SIZE )- CELL_SIZE, room->player->pos.y, CELL_SIZE, CELL_SIZE );
					if( i == DOOR_RIGHT )
						init_rect( &room->player->pos, CELL_SIZE + 1, room->player->pos.y, CELL_SIZE, CELL_SIZE );
						
					break;
				}
		}
	}
	return;
}
