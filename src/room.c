#include "include/room.h"


u0 free_room( Room * room )
{
	for( i32 i = 0; i < 4; i++ )
		if( NULL != room->doors[i] )
			free( room->doors[i] );
	free( room );
	return;
}


Room * generate_room( i8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height )
{
	Room * room = calloc( 1, sizeof( Room ) );
	i32 num_of_possible_rooms = dungeon_width * dungeon_height;
	// check if needs doorway	
	for( i32 i = 0; i < 4; i++ )
		room->doors[i] = NULL;
	
	// check left
	if( index > 1 && layout[index - 1] != 0 )
		room->doors[DOOR_LEFT] = init_doorway( 0, ( ROOM_HEIGHT / 2 ) * CELL_SIZE );

	// check right 
	if( index < num_of_possible_rooms  && layout[index + 1] != 0 )
		room->doors[DOOR_RIGHT] = init_doorway( ( ROOM_WIDTH - 1 ) * CELL_SIZE , ( ROOM_HEIGHT / 2 ) * CELL_SIZE );



	// check down 
	if( index < num_of_possible_rooms - dungeon_width && layout[index + dungeon_width] != 0 )
		room->doors[DOOR_DOWN] = init_doorway( ( ROOM_WIDTH / 2 ) * CELL_SIZE,  ( ROOM_HEIGHT - 1 ) * CELL_SIZE );

	// check up
	if( index > dungeon_width && layout[index - dungeon_width] != 0 )
		room->doors[DOOR_UP] = init_doorway( ( ROOM_WIDTH / 2 ) * CELL_SIZE, 0 );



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
			init_rect( &dest, x * CELL_SIZE, y * CELL_SIZE, CELL_SIZE, CELL_SIZE );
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
			if( room->doors[i]->open )
			{
				set_src_rect( &textures->src, DOORWAY_OPEN );
				SDL_RenderTexture( renderer, textures->sprites, &textures->src, &room->doors[i]->pos );
			}
			else if( !room->doors[i]->open )
			{
				set_src_rect( &textures->src, DOORWAY_CLOSED );
				SDL_RenderTexture( renderer, textures->sprites, &textures->src, &room->doors[i]->pos );
			}
		}
	}
	return;
}


u0 update_room()
{
	return;
}
