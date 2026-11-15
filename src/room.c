#include "include/room.h"


u0 free_room( Room * room )
{
	for( i32 i = 0; i < 4; i++ )
		if( NULL != room->doors[i] )
			free( room->doors[i] );
	free( room->entity_ids.items );
	free( room );
	return;
}


Room * generate_room( u8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height , App_info * app_info, Entity_manager * em  )
{	
	Room * room = calloc( 1, sizeof( Room ) );
	room->app_info = app_info;
	room->x_offset = 0;
	room->y_offset = 0;
	i32 num_of_possible_rooms = dungeon_width * dungeon_height;


	room->em = em;
	init_int_list( &room->entity_ids );
	
	append_to_int_list( &room->entity_ids, PLAYER_ID );

	append_to_int_list( &room->entity_ids, create_entity( em, BOMB_ID, (ROOM_WIDTH  * CELL_SIZE )/ 2 + 50,( ROOM_HEIGHT * CELL_SIZE) /2 + 50,0, 0 ) );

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


	i32 tile_type = BRICK_WALL; i32 torch_count = 0; f32 rotation = 0;
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			//generate walls && floors; TILES
			if( (0 == x && 0 == y) || (  ROOM_WIDTH - 1 == x && 0 == y ) || ( 0 == x && ROOM_HEIGHT - 1 == y ) || ( ROOM_WIDTH - 1 == x && ROOM_HEIGHT - 1 == y )  ) 
			{
				if( 0 == x && 0 == y ) tile_type = BRICK_WALL; // top left corner;
				else if(  ROOM_WIDTH - 1 == x && 0 == y ) tile_type = BRICK_WALL;// top left corner;
				else if( 0 == x && ROOM_HEIGHT - 1 == y )tile_type = BRICK_WALL; // bottom left corner
				else if( ROOM_WIDTH - 1 == x && ROOM_HEIGHT - 1 == y ) tile_type = BRICK_WALL;// bottom left corner
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], tile_type, 0,true );
			}
			// random walls
			else if( 0 == x || ROOM_WIDTH - 1 == x || 0 == y || ROOM_HEIGHT - 1 == y ) // left wall
			{
				if( x == 0 ) rotation = 270;
				else if( ROOM_WIDTH - 1  == x ) rotation = 90 ;// right wall
				else if( 0  == y ) rotation = 0; // top wall
				else if( ROOM_HEIGHT - 1  == y ) rotation =180;//bottom wall
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL , rotation,true);
				rotation = 0;
			}	
			else // random floor tiles
				init_tile( &room->tiles[ y * ROOM_WIDTH + x], rand_in_range( STONE_FLOOR_F0, STONE_FLOOR_F3 ), 0,false );
			//init_torchest
			if( ( x == (ROOM_WIDTH / 4 ) && y == 0 )|| ( x == (ROOM_WIDTH / 4 ) && y == ROOM_HEIGHT - 1 ) || ( x == (ROOM_WIDTH / 4 ) * 3 - 1 && y == 0 ) || ( x == (ROOM_WIDTH / 4 ) * 3 - 1 && y == ROOM_HEIGHT - 1  ) ) 
			{
				if( torch_count > 1) rotation = 180;
					append_to_int_list( &room->entity_ids, create_entity( em, TORCH_ID, ( x * CELL_SIZE ),( y * CELL_SIZE) ,0, rotation ) );
				torch_count++;
			}
		}
	}
	return room;
}

u0 render_room( Room * room, Textures * textures, SDL_Renderer * renderer, bool transitioning )
{
	
	SDL_SetRenderDrawColor( renderer, 0, 0, 0, 255 );
	SDL_FRect dest = { 0, 0, CELL_SIZE, CELL_SIZE };
	SDL_FPoint center = { (CELL_SIZE/2), (CELL_SIZE/2)};
	for( i32 y = 0; y < ROOM_HEIGHT; y++ )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			i32 id = room->tiles[y * ROOM_WIDTH + x].id;
			set_src_rect( &textures->src, id );
			init_rect( &dest,( x * CELL_SIZE )+ room->x_offset,( y * CELL_SIZE) + room->y_offset, CELL_SIZE, CELL_SIZE );
			SDL_RenderTextureRotated( renderer, textures->sheet, &textures->src, &dest, room->tiles[y * ROOM_WIDTH +x].angle,&center, false );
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
		}
	}
	
	if( !transitioning )
		render_entities( renderer, room->em, &room->entity_ids, textures );
	return;
}

/*

u0 particles_collision( Room * room, i32 i )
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
		create_particle_ex( &room->particles->particles[room->particles->index++], room->particles->particles[i].position.x , room->particles->particles[i].position.y, rand_in_range(3, 10), random_float( angle -1.5f, angle + 1.5f ), 0, 0, rand_in_range( 50, 100 ), true, false, rand_in_range( 1, 15), rgba_to_hex( rand_in_range( 0, 255 ), rand_in_range(0,255), rand_in_range(0, 255), 255)  );
	}
	return;
}
*/


u0 entity_collision_with_tile( Entity_manager * em, Int_list * room_entities, Tile * tiles )
{
	u32 required = ( COMP_SOLID | COMP_MOVEMENT | COMP_POSITION );
	i32 id;
	SDL_FRect dest;
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		id = room_entities->items[i];
		if( ( em->mask[id] & required ) != required  )
			continue;

		for( i32 row = 0; row < ROOM_HEIGHT; row++)
		{
			for( i32 col = 0; col < ROOM_WIDTH; col++)
			{
				if( !tiles[row * ROOM_WIDTH + col].solid )
					continue;
				init_rect( &dest, col * CELL_SIZE, row * CELL_SIZE, CELL_SIZE, CELL_SIZE );
				if(  !is_entity_touching_rect( em, id, &dest ) )
					continue;
				f64 overlap_left   = ((em->position[id].pos.x + em->collision[id].x) + em->collision[id].w) - dest.x;         // Box hit left side of wall
				f64 overlap_right  = (dest.x + dest.w) - (em->position[id].pos.x +  em->collision[id].x);         // Box hit right side of wall
				f64 overlap_top    = ((em->position[id].pos.y + em->collision[id].y )+ em->collision[id].h) - dest.y;         // Box hit top side of wall
				f64 overlap_bottom = (dest.y + dest.h) - (em->position[id].pos.y + em->collision[id].y);         // Box hit bottom side of wall
																																																				 //
				f64 min_x = (overlap_left < overlap_right) ? -overlap_left-1 : overlap_right +1;
				f64 min_y = (overlap_top < overlap_bottom) ? -overlap_top-1: overlap_bottom +1;

				f64 add = 0;
				if( fabs( min_x ) < fabs( min_y ) )
				{
					//add = -(em->collision[id].x + 1);
					if( min_x < 0 ) add *= -1;
					em->position[id].pos.x += min_x + add;
					em->movement[id].velocity.x = 0;
					em->movement[id].momentum.x =0;
				}
				else
				{
					//add = -(em->collision[id].y + 1);
					if( min_y < 0 ) add *= -1;
					em->position[id].pos.y += min_y + add;
					em->movement[id].velocity.y = 0;
					em->movement[id].momentum.y =0;
				}
			}
		}

	}
	return;
}




u0 update_room( Animation * animation, i32 * next_room,  i32 * dir, Room * room, LightMap * lightmap, SDL_Renderer * renderer )
{
	update_projectile( room->em, &room->entity_ids, room->app_info->delta_time );
	upate_firelight( room->em, &room->entity_ids, room->app_info->delta_time );
	render_lightsource( room->em, &room->entity_ids, lightmap, renderer );
	
	update_player( room->em, &room->entity_ids );
	entity_collision( room->em, &room->entity_ids );
	entity_apply_momentum( room->em, &room->entity_ids, room->app_info->delta_time );


	for( i32 i = 0; i < 4; i++ )
	{
		if( NULL != room->doors[i] )
			if( is_touching( &room->em->position[0].pos, &room->doors[i]->pos ) )
			{
				start_animation( animation, true, 1 );
				*next_room = room->doors[i]->room_index;
				*dir = i;
				SDL_FPoint stop = { 0, 0};
				room->em->movement[0].velocity = stop;
				room->em->movement[0].momentum = stop;
				if( i == DOOR_UP )
					init_rect( &room->em->position[0].pos, room->em->position[0].pos.x, ( ( ( ROOM_HEIGHT * CELL_SIZE ) - CELL_SIZE ) - CELL_SIZE) -10, CELL_SIZE, CELL_SIZE );
				if( i == DOOR_DOWN )
					init_rect( &room->em->position[0].pos, room->em->position[0].pos.x, CELL_SIZE + 1, CELL_SIZE, CELL_SIZE );
				if( i == DOOR_LEFT )
					init_rect( &room->em->position[0].pos,(( ( ROOM_WIDTH * CELL_SIZE) - CELL_SIZE )- CELL_SIZE) -10, room->em->position[0].pos.y, CELL_SIZE, CELL_SIZE );
				if( i == DOOR_RIGHT )
					init_rect( &room->em->position[0].pos, CELL_SIZE + 1, room->em->position[0].pos.y, CELL_SIZE, CELL_SIZE );
				break;
			}
	}

	entity_collision_with_tile(  room->em, &room->entity_ids, room->tiles );
	//update_entity_pos(  room->em, &room->entity_ids );
	return;
}
