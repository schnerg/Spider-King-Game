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
	

	//init_lightsource( &room->torchs[0], , ( ( ROOM_HEIGHT * CELL_SIZE ) / 2), 400 );
	//init_lightsource( &room->torchs[1], ( ( ROOM_WIDTH * CELL_SIZE )  / 2), ( ( ROOM_HEIGHT * CELL_SIZE ) / 2), 400 );

	//i32 num_of_enemies = rand_in_range( 1, ROOM_ENEMY_LIMIT );
	for( i32 i = 0; i < ROOM_ENTITY_LIMIT; i++ )
		room->entities[i].active = false;
	room->entity_count = 0;
	init_entity( &room->entities[room->entity_count], room->entity_count, BOMB_ID, SPIDER_EATER_F1, true, true, true, SCREEN_WIDTH /2 , SCREEN_HEIGHT/2, CELL_SIZE, CELL_SIZE );
	room->entity_count++;

	// check if needs doorway	
	for( i32 i = 0; i < 4; i++ )
		room->doors[i] = NULL;
	
	// check left
	if( index > 1 && layout[index - 1] != 0 )
		room->doors[DOOR_LEFT] = init_doorway( index - 1, 0, ( ROOM_HEIGHT / 2 ) * CELL_SIZE, 270);

	// check right 
	if( index < num_of_possible_rooms  && layout[index + 1] != 0 )
		room->doors[DOOR_RIGHT] = init_doorway( index + 1,  ( ROOM_WIDTH - 1 ) * CELL_SIZE , ( ROOM_HEIGHT / 2 ) * CELL_SIZE , 90);

	// check down 
	if( index < num_of_possible_rooms - dungeon_width && layout[index + dungeon_width] != 0 )
		room->doors[DOOR_DOWN] = init_doorway( index + dungeon_width, ( ROOM_WIDTH / 2 ) * CELL_SIZE,  ( ROOM_HEIGHT - 1 ) * CELL_SIZE, 180);

	// check up
	if( index > dungeon_width && layout[index - dungeon_width] != 0 )
		room->doors[DOOR_UP] = init_doorway( index - dungeon_width, ( ROOM_WIDTH / 2 ) * CELL_SIZE, 0, 0 );

	//init_torches
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			if( x == (ROOM_WIDTH / 4 ) && y == 0 )
				init_firelight( &room->torchs[0], ( x * CELL_SIZE ) + (CELL_SIZE / 2),( y * CELL_SIZE) + (CELL_SIZE / 2), FIRE_YELLOW_ORANGE, 0.2f, TORCH_UPDATE_SPEED );
			if( x == (ROOM_WIDTH / 4 ) && y == ROOM_HEIGHT - 1  )
				init_firelight( &room->torchs[2], ( x * CELL_SIZE ) + (CELL_SIZE / 2),( y * CELL_SIZE) + (CELL_SIZE / 2), FIRE_YELLOW_ORANGE, 0.2f, TORCH_UPDATE_SPEED );
			if( x == (ROOM_WIDTH / 4 ) * 3 - 1 && y == 0 )
				init_firelight( &room->torchs[1], ( x * CELL_SIZE ) + (CELL_SIZE / 2 ),( y * CELL_SIZE) + (CELL_SIZE / 2), FIRE_YELLOW_ORANGE, 0.2f, TORCH_UPDATE_SPEED );
			if( x == (ROOM_WIDTH / 4 ) * 3 - 1 && y == ROOM_HEIGHT - 1  )
				init_firelight( &room->torchs[3], ( x * CELL_SIZE ) + (CELL_SIZE / 2 ),( y * CELL_SIZE) + (CELL_SIZE / 2), FIRE_YELLOW_ORANGE, 0.2f, TORCH_UPDATE_SPEED );
		}
	}

	//generate walls && floors; TILES
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			if( 0 == x && 0 == y ) // top left corner;
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL, 0,true );
			else if(  ROOM_WIDTH - 1 == x && 0 == y ) // top left corner;
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL, 0,true );
			else if( 0 == x && ROOM_HEIGHT - 1 == y ) // bottom left corner
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL, 0,true);
			else if( 0 == x && ROOM_HEIGHT - 1 == y ) // bottom left cornej
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL, 0,true );
			else if( ROOM_WIDTH - 1 == x && ROOM_HEIGHT - 1 == y ) // bottom left corner
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL, 0,true );

			// random walls
			else if( 0 == x ) // left wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL, 270,true );
			else if( ROOM_WIDTH - 1  == x ) // right wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL , 90,true);
			else if( 0  == y ) // top wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL, 0,true);
			else if( ROOM_HEIGHT - 1  == y )//bottom wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL , 180,true);
			else // random floor tiles
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], rand_in_range( STONE_FLOOR_F0, STONE_FLOOR_F3 ), 0,false );
		}
	}

	return room;
}


u0 render_room( Room * room, Textures * textures, SDL_Renderer * renderer )
{
	SDL_SetRenderDrawColor( renderer, 0, 0, 0, 255 );
	SDL_FRect dest = { 0, 0, CELL_SIZE, CELL_SIZE };
	SDL_FPoint center = { (CELL_SIZE/2), (CELL_SIZE/2)};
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
				SDL_RenderTextureRotated( renderer, textures->sheet, &textures->src, &dest, room->tiles[y * ROOM_WIDTH +x].angle,&center, false );
				//SDL_RenderTexture( renderer, textures->sheet, &textures->src, &dest );
		}
	}
	// render_doors()
	for( i32 i = 0; i < 4; i++ )
	{
		if( NULL != room->doors[i] )
		{
			init_rect( &dest, room->doors[i]->pos.x + room->x_offset, room->doors[i]->pos.y + room->y_offset, CELL_SIZE, CELL_SIZE );
			if( room->doors[i]->open )
				set_src_rect( &textures->src, DOORWAY_OPEN );
			else if( !room->doors[i]->open )
				set_src_rect( &textures->src, DOORWAY_CLOSED );
			SDL_RenderTextureRotated( renderer, textures->sprites, &textures->src, &dest, room->doors[i]->angle, &center, false );
			//SDL_RenderTexture( renderer, textures->sprites, &textures->src, &dest );
		}
	}
	for( i32 i = 0; i < 4; i++ )
	{
		init_rect( &dest, room->torchs[i].source.x - (CELL_SIZE / 2 ) + room->x_offset, room->torchs[i].source.y - ( CELL_SIZE / 2 )+ room->y_offset, CELL_SIZE, CELL_SIZE );
		set_src_rect( &textures->src, TORCH_F0 );
		SDL_RenderTexture( renderer, textures->sprites, &textures->src, &dest );
	}
	render_entity( renderer, &room->entities[0], textures );
	return;
}

f64 diff( f64 i0, f64 i1 )
{
	return i0 - i1;
}

u0 particles_collision( Room * room, i32 i, f32 angle )
{
	if( angle > 0.0 )
		angle += M_PI;
	else
		angle -= M_PI;
	room->particles->particles[i].on = false;//position.y -= diff( room->particles->particles[i].position.y, dest.y - dest.h )	;				
	for( i32 count = 0; count < 10; count++ )
	{
		if( room->particles->index >= PARTICLE_LIMIT )
			room->particles->index = 0;
		create_particle_ex( &room->particles->particles[room->particles->index++], room->particles->particles[i].position.x , room->particles->particles[i].position.y, rand_in_range(3, 10), random_float( angle -1.5f, angle + 1.5f ), 0, rand_in_range( 3, 10 ), true, false, rand_in_range( 1, 15), rgba_to_hex( rand_in_range( 0, 255 ), rand_in_range(0,255), rand_in_range(0, 255), 255)  );
	}
	return;
}

u0 entity_room_collision( Room * room, i32 id )
{
	// if touching player
	if( room->entities[id].object )
	{
		// player
		entity_collision( &room->entities[id], &room->player->hitbox );
	}
	
	SDL_FRect dest;
	for( i32 row = 0; row < ROOM_HEIGHT	; row++ )
	{
		for( i32 col = 0; col < ROOM_WIDTH; col++ )
		{
			init_rect( &dest, col * CELL_SIZE , row * CELL_SIZE, CELL_SIZE, CELL_SIZE );	
			if( room->tiles[row * ROOM_WIDTH + col].solid && is_touching( &room->entities[id].pos, &dest ) )
				entity_collision( &room->entities[id], &dest );
		}
	}

	SDL_FRect velosity = {0,0,0,0};// for paricles;
	for( i32 i = 0; i < PARTICLE_LIMIT; i++ )
	{
		if( room->particles->particles[i].solid && room->entities[id].solid && is_particle_touching( &room->entities[id].pos, (i32)room->particles->particles[i].position.x, (i32)room->particles->particles[i].position.y ) )
		{	
			velosity = get_dir( room->particles->particles[i].angle, 1 );
			add_rects( &room->entities[id].pos, &velosity );
			particles_collision( room, i, room->particles->particles[i].angle );
		}
	}
	return;
}


u0 room_collision( Room * room )
{
	SDL_FRect dest;
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			init_rect( &dest, x * CELL_SIZE , y * CELL_SIZE, CELL_SIZE+1, CELL_SIZE +1 );	
			if( room->tiles[y * ROOM_WIDTH +x].solid )
			{
				for( i32 i = 0; i < PARTICLE_LIMIT; i++ )
				{
						if( room->particles->particles[i].on && room->particles->particles[i].solid && is_particle_touching( &dest, (i32)room->particles->particles[i].position.x, (i32)room->particles->particles[i].position.y ) )
						{
							f32 angle = room->particles->particles[i].angle;
							if( angle > 0.0 )
								angle += M_PI;
							else
								angle -= M_PI;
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
				SDL_FRect p0, p1;
				if( room->tiles[y * ROOM_WIDTH +x].solid && is_touching( &room->player->hitbox, &dest  ))
				{
					init_rect( &p0, room->player->hitbox.x + (room->player->hitbox.w /2), room->player->hitbox.y + ( room->player->hitbox.h / 2 ), 0, 0  );
					init_rect( &p1, dest.x + (dest.w / 2 ), dest.y + (dest.h/ 2), 0, 0  );
					f32 angle = find_angle_radians( &p1, &p0 );
					dest = get_dir( angle, 1 );
					add_rects( &room->player->pos, &dest );
				}
			}
		}

	for( i32 i = 0; i < room->entity_count; i++ )
		if( room->entities[i].active )
			entity_room_collision( room, i );

	return;
}




u0 update_room( Animation * animation, i32 * next_room,  i32 * dir, Room * room, LightMap * lightmap, SDL_Renderer * renderer )
{

	for( i32 i = 0; i < 4; i++ )
	{
		upate_firelight( &room->torchs[i], room->app_info->delta_time );
		render_firelight( lightmap, &room->torchs[i], renderer );
	}
	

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
	for( i32 i = 0; i < room->entity_count; i++ )
		update_entity( &room->entities[i] );
	room_collision( room );
	update_player( room->player, room->app_info );
	return;
}
