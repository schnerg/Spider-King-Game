#include "include/room.h"


u0 free_room( Room * room )
{
	for( i32 i = 0; i < 4; i++ )
		if( NULL != room->doors[i] )
			free( room->doors[i] );
	free( room );
	return;
}


Room * generate_room( Player * player, u8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height , App_info * app_info, Particles * particles)
{
	
	Room * room = calloc( 1, sizeof( Room ) );
	room->player = player;
	room->particles = particles;
	room->app_info = app_info;
	room->x_offset = 0;
	room->y_offset = 0;
	i32 num_of_possible_rooms = dungeon_width * dungeon_height;
	
	init_lightsource( &room->room_light, ( ( ROOM_WIDTH * CELL_SIZE )  / 2), ( ( ROOM_HEIGHT * CELL_SIZE ) / 2), 400, FIRE_YELLOW_ORANGE );

	//init_lightsource( &room->torchs[0], , ( ( ROOM_HEIGHT * CELL_SIZE ) / 2), 400 );
	//init_lightsource( &room->torchs[1], ( ( ROOM_WIDTH * CELL_SIZE )  / 2), ( ( ROOM_HEIGHT * CELL_SIZE ) / 2), 400 );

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

	//init_torches
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			if( x == (ROOM_WIDTH / 4 ) && y == 0 )
				init_lightsource( &room->torchs[0], ( x * CELL_SIZE ) + (CELL_SIZE / 2),( y * CELL_SIZE) + (CELL_SIZE / 2), TORCH_BRIGHTNESS, FIRE_YELLOW_ORANGE );
			if( x == (ROOM_WIDTH / 4 ) && y == ROOM_HEIGHT - 1  )
				init_lightsource( &room->torchs[2], ( x * CELL_SIZE ) + (CELL_SIZE / 2),( y * CELL_SIZE) + (CELL_SIZE / 2), TORCH_BRIGHTNESS, FIRE_YELLOW_ORANGE);
			if( x == (ROOM_WIDTH / 4 ) * 3 - 1 && y == 0 )
				init_lightsource( &room->torchs[1], ( x * CELL_SIZE ) + (CELL_SIZE / 2 ),( y * CELL_SIZE) + (CELL_SIZE / 2) , TORCH_BRIGHTNESS, FIRE_YELLOW_ORANGE);
			if( x == (ROOM_WIDTH / 4 ) * 3 - 1 && y == ROOM_HEIGHT - 1  )
				init_lightsource( &room->torchs[3], ( x * CELL_SIZE ) + (CELL_SIZE / 2 ),( y * CELL_SIZE) + (CELL_SIZE / 2) , TORCH_BRIGHTNESS, FIRE_YELLOW_ORANGE);
		}
	}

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
	for( i32 i = 0; i < 4; i++ )
	{
		init_rect( &dest, room->torchs[i].x - (CELL_SIZE / 2 ) + room->x_offset, room->torchs[i].y - ( CELL_SIZE / 2 )+ room->y_offset, CELL_SIZE, CELL_SIZE );
		set_src_rect( &textures->src, TORCH_F0 );
		SDL_RenderTexture( renderer, textures->sprites, &textures->src, &dest );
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
			init_rect( &dest, x * CELL_SIZE , y * CELL_SIZE, CELL_SIZE+1, CELL_SIZE +1 );	

				//particles
			if( x == 0 || y == 0 || x == ROOM_WIDTH - 1 || y == ROOM_HEIGHT - 1 )
			{
				for( i32 i = 0; i < PARTICLE_LIMIT; i++ )
				{
					if( room->particles->particles[i].on && room->particles->particles[i].tangible && is_particle_touching( &dest, (i32)room->particles->particles[i].position.x, (i32)room->particles->particles[i].position.y ) )
					{
						f32 angle;
						if( y == 0 )
						{
							room->particles->particles[i].position.y -= diff( room->particles->particles[i].position.y, dest.y + dest.h + 1 );						
							angle = PARTICLE_DIR_DOWN;
						}
						else if( x == 0 )
						{
							room->particles->particles[i].position.x -= diff( room->particles->particles[i].position.x, dest.x + dest.w +1 );	
							angle = PARTICLE_DIR_RIGHT;
						}
						else if( x == ROOM_WIDTH - 1)
						{
							room->particles->particles[i].position.x -= diff( room->particles->particles[i].position.x, dest.x - 1 )	;				
							angle = PARTICLE_DIR_LEFT;
						}
						else if( y == ROOM_HEIGHT - 1 )
						{
							room->particles->particles[i].position.y -= diff( room->particles->particles[i].position.y, dest.y - 1 )	;			
							angle = PARTICLE_DIR_UP;
						}
						room->particles->particles[i].on = false;//position.y -= diff( room->particles->particles[i].position.y, dest.y - dest.h )	;				
						for( i32 count = 0; count < 10; count++ )
						{
							if( room->particles->index >= PARTICLE_LIMIT )
								room->particles->index = 0;
							create_particle_ex( &room->particles->particles[room->particles->index++], room->particles->particles[i].position.x , room->particles->particles[i].position.y, rand_in_range(3, 10), random_float( angle -1.5f, angle + 1.5f ), 0, rand_in_range( 3, 10 ), true, false, rand_in_range( 1, 15), rgba_to_hex( rand_in_range( 0, 255 ), rand_in_range(0,255), rand_in_range(0, 255), 255)  );
						}	
					}
				}
			}
			init_rect( &dest, x * CELL_SIZE , y * CELL_SIZE, CELL_SIZE, CELL_SIZE );	
			// player 
			if( x == 0 && is_touching( &room->player->pos, &dest ) )
				room->player->pos.x -= diff( room->player->pos.x, dest.x + dest.w + 1);
			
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



void crossfade_step( u8 *r, u8 *g, u8 *b, i32 speed )
{
	i32 temp_r = *r;
	i32 temp_g = *g;
	i32 temp_b = *b;

	if ( temp_r > 0 && temp_b == 0 ) 
	{
			temp_r -= speed;
			temp_g += speed;
	} 
	else if ( temp_g > 0 && temp_r == 0 )
	{
			temp_g -= speed;
			temp_b += speed;
	} 
	else
	{
			temp_b -= speed;
			temp_r += speed;
	}

	*r = (temp_r < 0) ? 0 : ((temp_r > 255) ? 255 : temp_r);
	*g = (temp_g < 0) ? 0 : ((temp_g > 255) ? 255 : temp_g);
	*b = (temp_b < 0) ? 0 : ((temp_b > 255) ? 255 : temp_b);
	return;
}



u0 update_room( Animation * animation, i32 * next_room,  i32 * dir, Room * room, LightMap * lightmap, SDL_Renderer * renderer )
{
	
	//render_light_rgb( lightmap, &room->room_light, renderer, 255, 255, 255 );
	static u8 r = 0, g = 255, b = 0;
	static i32 speed = 60;

	static i32 timer = 0;	
	timer -= room->app_info->delta_time;
	if( timer < 0)
	{
		timer = 1000 / speed;
		crossfade_step( &r, &g, &b, 2);
		//printf( "r:%u b:%u g:%u\n", r, b, g );
		change_lightsource_color( &room->torchs[0], rgba_to_hex( r, g, b, 255) );
		change_lightsource_color( &room->torchs[1], rgba_to_hex( b, r, g, 255) );
		change_lightsource_color( &room->torchs[2], rgba_to_hex( g, b, r, 255) );
		change_lightsource_color( &room->torchs[3], rgba_to_hex( g, r, b, 255) );
	}
	for( i32 i = 0; i < 4; i++ )
	{
	//	change_lightsource_color( &room->torchs[i], rgba_to_hex( r, g, b, 255) );
		render_light( lightmap, &room->torchs[i], renderer );
	}
		Lightsource player = { room->player->pos.x + (room->player->pos.w /2) , room->player->pos.y + (room->player->pos.h) - room->player->pos.h/3, 50, rgba_to_hex( r, b, g, 255) };
		//Lightsource player = { room->player->pos.x + (room->player->pos.w /2) , room->player->pos.y + (room->player->pos.h) - room->player->pos.h/3, 50, rgba_to_hex( r, g, b, 255) };
		render_light( lightmap, &player, renderer );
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
