#include "include/room.h"


u0 free_room( Room * room )
{
	for( i32 i = 0; i < 4; i++ )
		if( NULL != room->doors[i] )
			free( room->doors[i] );
	free( room );
	return;
}


Room * generate_room( Player * player, i8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height , App_info * app_info)
{
	
	Room * room = calloc( 1, sizeof( Room ) );
	room->player = player;
	room->app_info = app_info;
	room->x_offset = 0;
	room->y_offset = 0;
	i32 num_of_possible_rooms = dungeon_width * dungeon_height;
	init_lightsource( &room->torch, ( ( ROOM_WIDTH * CELL_SIZE )  / 2), ( ( ROOM_HEIGHT * CELL_SIZE ) / 2), 1000 );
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
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], rand_in_range( STONE_FLOOR_F0, STONE_FLOOR_F3 ) );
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

f64 diff( f64 i0, f64 i1 )
{
	return i0 - i1;
}


u0 room_collision( Room * room )
{
	SDL_FRect dest;
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			//init_rect( &dest, , , CELL_SIZE, CELL_SIZE );
			init_rect( &dest, x * CELL_SIZE , y * CELL_SIZE, CELL_SIZE, CELL_SIZE );	

			if( x == 0 && is_touching( &room->player->pos, &dest ) )
				room->player->pos.x -= diff( room->player->pos.x, dest.x + dest.h + 1);
			
			if( y == 0 && is_touching( &room->player->pos, &dest ) )
				room->player->pos.y -= diff( room->player->pos.y, dest.y + dest.h + 1 );
		
			if( x == ROOM_WIDTH - 1 && is_touching( &room->player->pos, &dest ) )
				room->player->pos.x -= diff( room->player->pos.x, dest.x - dest.w );
		
			if( y == ROOM_HEIGHT - 1 && is_touching( &room->player->pos, &dest ) )
				room->player->pos.y -= diff( room->player->pos.y, dest.y - dest.h  );
		}
	}
	return ;
}


u0 update_room( Animation * animation, i32 * next_room,  i32 * dir, Room * room, Textures * textures, LightMap * lightmap, SDL_Renderer * renderer )
{
	//update_light sources
	SDL_SetTextureBlendMode( textures->light_glow, SDL_BLENDMODE_ADD );
	SDL_FRect light_dest = { room->torch.x - room->torch.brightness / 2, room->torch.y - room->torch.brightness / 2, room->torch.brightness, room->torch.brightness };
	SDL_RenderTexture( renderer, textures->light_glow, NULL, &light_dest );

	for( i32 i = 0; i < 4; i++ )
	{
		if( NULL != room->doors[i] )
			if( is_touching( &room->player->pos, &room->doors[i]->pos ) )
			{
				start_animation( animation, true, 1000 / ROOM_TRANSITION_FRAMES );
				*next_room = room->doors[i]->room_index;
				*dir = i;

				if( i == DOOR_UP )
					init_rect( &room->player->pos, room->player->pos.x, ( ( ( ROOM_HEIGHT * CELL_SIZE ) - CELL_SIZE ) - CELL_SIZE) -10, CELL_SIZE, CELL_SIZE );
				if( i == DOOR_DOWN )
					init_rect( &room->player->pos, room->player->pos.x, CELL_SIZE + 1, CELL_SIZE, CELL_SIZE );
				if( i == DOOR_LEFT )
					init_rect( &room->player->pos,(( ( ROOM_WIDTH * CELL_SIZE) - CELL_SIZE )- CELL_SIZE) -10, room->player->pos.y, CELL_SIZE, CELL_SIZE );
				if( i == DOOR_RIGHT )
					init_rect( &room->player->pos, CELL_SIZE + 1, room->player->pos.y, CELL_SIZE, CELL_SIZE );
					
				break;
			}
	}
	room_collision( room );
	update_player( room->player, room->app_info );
	return;
}
