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
	if( index > 1 && layout[index - 1] != 0 )
		room->doors[DOOR_LEFT] = calloc( 1, sizeof( Doorway ) );
	if( index < num_of_possible_rooms - 1 && layout[index + 1] != 0 )
		room->doors[DOOR_RIGHT] = calloc( 1, sizeof( Doorway ) );
	if( index < num_of_possible_rooms - 1 - dungeon_width && layout[index + dungeon_width] != 0 )
		room->doors[DOOR_DOWN] = calloc( 1, sizeof( Doorway ) );
	if( index > dungeon_width && layout[index - dungeon_width] != 0 )
		room->doors[DOOR_UP] = calloc( 1, sizeof( Doorway ) );
	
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
			else // all other tiles
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], EMPTY_TILE );
		}
	}
	return room;
}




u0 render_room( Room * room, Textures * textures, SDL_Renderer * renderer )
{
	SDL_SetRenderDrawColor( renderer, 0, 0, 0, 255 );
	SDL_FRect dest = { 0, 0, TILE_SIZE, TILE_SIZE };
	i32 id;
	for( i32 y = 0; y < ROOM_HEIGHT; y++ )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			id = room->tiles[y * ROOM_WIDTH + x].id;
			set_src_rect( &textures->src, id );
			init_rect( &dest, x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE );
			if( EMPTY_TILE == id )
				SDL_RenderFillRect( renderer, &dest );
			else
				SDL_RenderTexture( renderer, textures->sheet, &textures->src, &dest );
		}
	}
	return;
}


u0 update_room()
{
	return;
}
