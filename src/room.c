#include "include/room.h"
#include "include/app_info.h"


u0 free_room( Room * room )
{
	for( i32 i = 0; i < 4; i++ )
		if( NULL != room->doors[i] )
			free( room->doors[i] );
	free( room->entity_ids.items );
	free( room );
	return;
}


Room * generate_boss_room( u8 * layout, i32 index, i32 dungeon_width, i32 dungeon_height , App_info * app_info, Entity_manager * em  )
{	
	Room * room = calloc( 1, sizeof( Room ) );
	room->app_info = app_info;
	room->x_offset = 0;
	room->y_offset = 0;
	i32 num_of_possible_rooms = dungeon_width * dungeon_height;

	room->em = em;
	init_int_list( &room->entity_ids );
	
	append_to_int_list( &room->entity_ids, PLAYER_ID );
	
	append_to_int_list( &room->entity_ids, create_entity( em, rand_in_range( SPIDER_KING_ID, FROG_KING_ID ), (ROOM_WIDTH  * CELL_SIZE )/ 2 + 50,( ROOM_HEIGHT * CELL_SIZE) /2 + 50,0, 0 ) );
	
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

	i32 torch_count = 0; f32 rotation = 0;
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			// random walls
			if( 0 == x || ROOM_WIDTH - 1 == x || 0 == y || ROOM_HEIGHT - 1 == y ) // left wall
			{
				if( x == 0 ) rotation = 270;
				else if( ROOM_WIDTH - 1  == x ) rotation = 90 ;// right wall
				else if( 0  == y ) rotation = 0; // top wall
				else if( ROOM_HEIGHT - 1  == y ) rotation =180;//bottom wall
				//init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL , rotation,true);
				append_to_int_list( &room->entity_ids, create_entity( em, WALL_ID, ( x * CELL_SIZE ),( y * CELL_SIZE) ,0, rotation ) );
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

	i32 enemy_num = rand_in_range( 1, 5 );
	for( i32 i = 0; i < enemy_num; i++ )	
		append_to_int_list( &room->entity_ids, create_entity( em, rand_in_range( SPIDER_EATER_ID, SWORD_GUY_ID ), rand_in_range( CELL_SIZE +1, SCREEN_WIDTH - ((CELL_SIZE + 1 ) * 2 ) ),rand_in_range( CELL_SIZE +1, SCREEN_WIDTH - ((CELL_SIZE + 1) * 2) ),0, 0 ) );
	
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


	i32 torch_count = 0; f32 rotation = 0;
	for( i32 y = 0; y < ROOM_HEIGHT; y++  )
	{
		for( i32 x = 0; x < ROOM_WIDTH; x++ )
		{
			// random walls
			if( 0 == x || ROOM_WIDTH - 1 == x || 0 == y || ROOM_HEIGHT - 1 == y ) // left wall
			{
				if( x == 0 ) rotation = 270;
				else if( ROOM_WIDTH - 1  == x ) rotation = 90 ;// right wall
				else if( 0  == y ) rotation = 0; // top wall
				else if( ROOM_HEIGHT - 1  == y ) rotation =180;//bottom wall
				//init_tile( &room->tiles[ y * ROOM_WIDTH + x], BRICK_WALL , rotation,true);
				append_to_int_list( &room->entity_ids, create_entity( em, WALL_ID, ( x * CELL_SIZE ),( y * CELL_SIZE) ,0, rotation ) );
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



u0 render_room( Room * room, Textures * textures, SDL_Renderer * renderer, LightMap * lightmap )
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

	
	render_entities( renderer, room->em, &room->entity_ids, textures, room->x_offset, room->y_offset );
	
	render_lightsource( room->em, &room->entity_ids, lightmap, renderer , room->x_offset, room->y_offset);
	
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
	return;
}

/*
u0 projectile_collition( Entity_manager * em, Int_list * room_entities, i32 id )
{
	f32 direction = em->movement[id].direction;
	if( direction > 0.0 )
		direction += M_PI;
	else
		direction -= M_PI;
	for( i32 count = 0; count < 10; count++ )
		append_to_int_list( room_entities, create_entity_particle( em, PARTICLE_ID, em->position[id].pos.x, em->position[id].pos.y, random_float( direction -1.5f, direction + 1.5f ), 0, (Color){ rand_in_range(0, 255), rand_in_range(0,255), rand_in_range(0,255), rand_in_range(10,20)}, rand_in_range(10, 15) , rand_in_range( 200, 400 ) ) );
	return;
}
*/

u0 entity_collision_with_static_entity( Entity_manager * em, Int_list * room_entities )
{
	u32 moveable_required = ( COMP_SOLID | COMP_MOVEMENT | COMP_POSITION );
	u32 statc_required = ( COMP_SOLID | COMP_POSITION | COMP_STATIC );
	
	i32 id0, id1;
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		id0 = room_entities->items[i];
		if( ( em->mask[id0] & statc_required ) != statc_required )
			continue;
		for( i32 j = 0; j < room_entities->count; j++ )
		{
			id1 = room_entities->items[j];
			if( id0 == id1 || ( em->mask[id1] & moveable_required ) != moveable_required || !is_touching_entities( em, id0, id1 )  )
				continue;
			
			if( em->type_id[id1] == PROJECTILE_ID )
			{
				remove_item( room_entities, j );
				projectile_collition( em, room_entities, id1 );
				em->mask[id1] = COMP_NONE;
				if( j < i )
					i--;
				j--;
				continue;
			}

			f64 overlap_left   = ((em->position[id1].pos.x + em->position[id1].center.x) + em->collision[id1]) - (em->position[id0].pos.x);

			f64 overlap_right  = ((em->position[id0].pos.x) + em->position[id0].pos.w) - (em->position[id1].pos.x + em->position[id1].center.x) + em->collision[id1];
			
			f64 overlap_top    = ((em->position[id1].pos.y + em->position[id1].center.y) + em->collision[id1]) - (em->position[id0].pos.y);
		
			f64 overlap_bottom = ((em->position[id0].pos.y) + em->position[id0].pos.h) - (em->position[id1].pos.y + em->position[id1].center.y) + em->collision[id1];
	
			f64 min_x = (overlap_left < overlap_right) ? -overlap_left - 1 : overlap_right  + 1;
			f64 min_y = (overlap_top < overlap_bottom) ? -overlap_top  - 1 : overlap_bottom + 1;

			f64 add = 0;
			if( fabs( min_x ) < fabs( min_y ) )
			{
				if( min_x < 0 ) add *= -1;
				em->position[id1].pos.x += min_x + add;
				em->movement[id1].velocity.x = 0;
				em->movement[id1].momentum.x =0;
			}
			else
			{
				if( min_y < 0 ) add *= -1;
				em->position[id1].pos.y += min_y + add;
				em->movement[id1].velocity.y = 0;
				em->movement[id1].momentum.y =0;
			}
		}
	}
	return;
}



u0 update_room( Animation * animation, i32 * next_room,  i32 * dir, Room * room )
{
	update_projectile( room->em, &room->entity_ids, room->app_info->delta_time );
	update_player( room->em, &room->entity_ids );
	upate_firelight( room->em, &room->entity_ids, room->app_info->delta_time );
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
	entity_collision_with_static_entity(  room->em, &room->entity_ids );
	update_entity_attack_cooldown(  room->em, &room->entity_ids, room->app_info->delta_time );
	return;
}
