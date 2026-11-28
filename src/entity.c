#include "include/entity.h"
#include "include/textures.h"

u0 free_entity_manager( Entity_manager * em )
{
	free(em->mask);// = calloc( ENTITY_LIMIT, sizeof( u32 )) ;
	free(em->type_id);// = calloc( ENTITY_LIMIT, sizeof( i32 ));
	free(em->movement);// = calloc( ENTITY_LIMIT, sizeof( Movement ));
	free(em->position);// = calloc( ENTITY_LIMIT, sizeof( Position));
	free(em->collision);// = calloc( ENTITY_LIMIT, sizeof( SDL_FRect ));
	free(em->visible );//= calloc( ENTITY_LIMIT, sizeof( Visible ));
	free(em->color);// = calloc( ENTITY_LIMIT, sizeof( Color ));
	free(em->target_color);// = calloc( ENTITY_LIMIT, sizeof( Color ));
	free(em->animation);// = calloc( ENTITY_LIMIT, sizeof( Animation ));
	free(em->attack);// = calloc( ENTITY_LIMIT, sizeof( Animation ));
	free(em->active);// = calloc( ENTITY_LIMIT, sizeof( bool ));
	return;
}

u0 init_entity_manager( Entity_manager * em )
{
	
	em->mask = calloc( ENTITY_LIMIT, sizeof( u32 )) ;
	em->type_id = calloc( ENTITY_LIMIT, sizeof( i32 ));
	em->movement = calloc( ENTITY_LIMIT, sizeof( Movement ));
	em->position = calloc( ENTITY_LIMIT, sizeof( Position));
	em->collision = calloc( ENTITY_LIMIT, sizeof( f32 ));
	em->visible = calloc( ENTITY_LIMIT, sizeof( Visible ));
	em->color = calloc( ENTITY_LIMIT, sizeof( Color ));
	em->target_color = calloc( ENTITY_LIMIT, sizeof( Color ));
	em->animation = calloc( ENTITY_LIMIT, sizeof( Animation ));
	em->attack = calloc( ENTITY_LIMIT, sizeof( Animation ));
	em->lighting = calloc( ENTITY_LIMIT, sizeof( Animation ));
	em->active = calloc( ENTITY_LIMIT, sizeof( bool ));
	
	for( i32 i = 0; i < ENTITY_LIMIT; i++  )
		em->mask[i] = COMP_NONE;

	em->temps[PROJECTILE_ID]  = (Template)
	{
		.mask = ( COMP_SOLID | COMP_VISIBLE | COMP_POSITION | COMP_MOVEMENT | COMP_ANIMATION | COMP_COLOR  | COMP_LIGHTSOURCE ),
		.type_id = PROJECTILE_ID,
		.position = (Position){ .pos = (SDL_FRect){0,0,10,10}, .center = (SDL_FPoint){5,5} },
		.collision = 5,
		.movement = (Movement)
		{ 
			.velocity = (SDL_FPoint){ 0,0 },
			.momentum = (SDL_FPoint){ 0,0 },
			.friction = 0,
			.max_speed = 600,
			.mass = 1,
			.direction = 0,
		},
		.color = (Color){ .r = 255, .g = 0, .b = 0, .a = 40 },
		.animation = (Animation){ .animating = true, .start_val = 100, .ms_per_frame = 0.016, .accumulator = 0 },
		//.lighting = (Animation){ .animating = true, .start_val = 100, .ms_per_frame = 0.016, .accumulator = 0 },
	};
	
	em->temps[PLAYER_ID]  = (Template)
	{	
		.mask = (COMP_SOLID | COMP_POSITION | COMP_MOVEMENT | COMP_VISIBLE | COMP_PLAYER | COMP_SPRITE | COMP_ATTACK ),
		.type_id = PLAYER_ID,
		.position  = (Position){ .pos = (SDL_FRect){ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, CELL_SIZE, CELL_SIZE }, .center = (SDL_FPoint){CELL_SIZE/2,CELL_SIZE/2}, },
		.collision = CELL_SIZE /2,
		.movement = (Movement)
		{ 
			.velocity = (SDL_FPoint){ 0,0 },
			.momentum = (SDL_FPoint){ 0,0 },
			.friction = 500,
			.max_speed = 200,
			.mass = 1,
			.direction = 0,
		},
		.visible = (Visible){ .type = SPRITE, .sprite_id = SPIDER_MAGE_F0, .flip = false, .angle = 0 },
		.attack = (Animation){ .animating = true, .ms_per_frame = 0.2, .accumulator = 0 },
	};	
	
	em->temps[TORCH_ID] = (Template)
	{
		.mask = ( COMP_POSITION | COMP_VISIBLE | COMP_COLOR | COMP_COLOR_CHANGE | COMP_LIGHTSOURCE | COMP_ANIMATION | COMP_SPRITE),
		.type_id = TORCH_ID,
		.position = (Position){ .pos = (SDL_FRect){ 0, 0, CELL_SIZE, CELL_SIZE}, .center = (SDL_FPoint){ CELL_SIZE / 2, CELL_SIZE / 2},},
		.color = (Color){ .r = 240, .g = 120, .b = 10, .a = 230 },
		.target_color = (Color){ .r = 240, .g = 120, .b = 10, .a = 230 },
		.visible = (Visible){ .sprite_id = TORCH_F0, .flip = false, .angle = 0 },
		.animation = (Animation){ .start_val = 0.025, .ms_per_frame = 0.015, .accumulator = 0 },
		.lighting = (Animation){ .start_val = 0.025, .ms_per_frame = 0.015, .accumulator = 0 },
	};

	em->temps[BOMB_ID] = (Template) 
	{
		.mask = (COMP_SOLID | COMP_POSITION | COMP_MOVEMENT | COMP_VISIBLE | COMP_SPRITE),
		.type_id = BOMB_ID,
		.position  = (Position){ .pos = (SDL_FRect){ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, CELL_SIZE, CELL_SIZE }, .center = (SDL_FPoint){CELL_SIZE /2,CELL_SIZE/2}, },
		.collision = CELL_SIZE /2,
		.movement = (Movement){ 
			.velocity = (SDL_FPoint){ 0,0 },
			.momentum = (SDL_FPoint){ 0,0 },
			.friction = 400,
			.max_speed = 400,
			.mass = 0.05,
			.direction = 0,
		},
		.visible = (Visible){ .type = SPRITE, .sprite_id = BOMB_F0, .flip = false, .angle = 0 },
	};

	em->temps[WALL_ID] = (Template) 
	{
		.mask = ( COMP_SOLID | COMP_POSITION |  COMP_VISIBLE | COMP_STATIC | COMP_SPRITE ),
		.type_id = WALL_ID,
		.position  = (Position){ .pos = (SDL_FRect){0,0, CELL_SIZE, CELL_SIZE }, .center = (SDL_FPoint){CELL_SIZE /2 ,CELL_SIZE/2}, },
		.collision = CELL_SIZE / 2,
		.visible = (Visible){ .type = TILE, .sprite_id = BRICK_WALL, .flip = false, .angle = 0 },
	};
	
	em->temps[DOORWAY_ID] = (Template) 
	{
		.mask = ( COMP_SOLID | COMP_POSITION | COMP_VISIBLE | COMP_STATIC | COMP_SPRITE ),
		.type_id = DOORWAY_ID,
		.position  = (Position){ .pos = (SDL_FRect){0,0, CELL_SIZE, CELL_SIZE }, .center = (SDL_FPoint){CELL_SIZE /2 ,CELL_SIZE/2}, },
		.collision = CELL_SIZE / 2,
		.visible = (Visible){ .type = SPRITE, .sprite_id = DOORWAY_OPEN, .flip = false, .angle = 0 },
	};

	em->temps[PARTICLE_ID] = (Template) 
	{
		.mask = ( COMP_POSITION | COMP_MOVEMENT | COMP_COLOR  | COMP_LIGHTSOURCE | COMP_ANIMATION ),
		.type_id = PARTICLE_ID,
		.position  = (Position){ .pos = (SDL_FRect){0,0, 1, 1 }, .center = (SDL_FPoint){ 0.5f , 0.5f }},
		.movement = (Movement)
		{ 
			.velocity = (SDL_FPoint){ 0,0 },
			.momentum = (SDL_FPoint){ 0,0 },
			.friction = 0,
			.max_speed = 100,
			.mass = 0,
			.direction = 0,
		},
		.animation = (Animation){ .animating = true, .start_val = 15, .ms_per_frame = 0.016, .accumulator = 0 },
		.lighting = (Animation){ .animating = true, .start_val = 15, .ms_per_frame = 0.016, .accumulator = 0 },
		.color = (Color){ .r = 240, .g = 120, .b = 10, .a = 10 },
//	.visible = (Visible){ .type = TILE, .sprite_id = BRICK_WALL, .flip = false, .angle = 0 },
	};


	em->temps[SPIDER_EATER_ID] = (Template)
	{
		.mask = ( COMP_SOLID | COMP_POSITION | COMP_VISIBLE | COMP_MOVEMENT | COMP_SPRITE ),
		.type_id = SPIDER_EATER_ID,
		.position  = (Position){ .pos = (SDL_FRect){0,0, CELL_SIZE, CELL_SIZE }, .center = (SDL_FPoint){  CELL_SIZE / 2 , CELL_SIZE /2 }},
		.collision = CELL_SIZE /2,
		.movement = (Movement)
		{ 
			.velocity = (SDL_FPoint){ 0,0 },
			.momentum = (SDL_FPoint){ 0,0 },
			.friction = 500,
			.max_speed = 200,
			.mass = 1,
			.direction = 0,
		},
		.visible = (Visible){ .type = SPRITE, .sprite_id = SPIDER_EATER_F1, .flip = false, .angle = 0 },
	};

	em->temps[SWORD_GUY_ID] = (Template)
	{
		.mask = ( COMP_SOLID | COMP_POSITION | COMP_VISIBLE | COMP_MOVEMENT | COMP_SPRITE  ),
		.type_id = SWORD_GUY_ID,
		.position  = (Position){ .pos = (SDL_FRect){0,0, CELL_SIZE, CELL_SIZE }, .center = (SDL_FPoint){  CELL_SIZE / 2 , CELL_SIZE /2 }},
		.collision = CELL_SIZE /2,
		.movement = (Movement)
		{ 
			.velocity = (SDL_FPoint){ 0,0 },
			.momentum = (SDL_FPoint){ 0,0 },
			.friction = 500,
			.max_speed = 200,
			.mass = 1,
			.direction = 0,
		},
		.visible = (Visible){ .type = SPRITE, .sprite_id = SWORD_GUY_ID, .flip = false, .angle = 0 },
	};

	em->temps[SPIDER_KING_ID] = (Template)
	{
		.mask = ( COMP_SOLID | COMP_POSITION | COMP_VISIBLE | COMP_MOVEMENT | COMP_SPRITE   ),
		.type_id = SPIDER_KING_ID,
		.position  = (Position){ .pos = (SDL_FRect){0,0, CELL_SIZE, CELL_SIZE }, .center = (SDL_FPoint){  CELL_SIZE / 2 , CELL_SIZE /2 }},
		.collision = CELL_SIZE /2,
		.movement = (Movement)
		{ 
			.velocity = (SDL_FPoint){ 0,0 },
			.momentum = (SDL_FPoint){ 0,0 },
			.friction = 500,
			.max_speed = 200,
			.mass = 1,
			.direction = 0,
		},
		.visible = (Visible){ .type = SPRITE, .sprite_id = SPIDER_KING_F0, .flip = false, .angle = 0 },
	};

	em->temps[FROG_KING_ID] = (Template)
	{
		.mask = ( COMP_SOLID | COMP_POSITION | COMP_VISIBLE | COMP_MOVEMENT | COMP_SPRITE   ),
		.type_id = FROG_KING_ID,
		.position  = (Position){ .pos = (SDL_FRect){0,0, CELL_SIZE, CELL_SIZE }, .center = (SDL_FPoint){  CELL_SIZE / 2 , CELL_SIZE /2 }},
		.collision = CELL_SIZE /2,
		.movement = (Movement)
		{ 
			.velocity = (SDL_FPoint){ 0,0 },
			.momentum = (SDL_FPoint){ 0,0 },
			.friction = 500,
			.max_speed = 200,
			.mass = 1,
			.direction = 0,
		},
		.visible = (Visible){ .type = SPRITE, .sprite_id = FROG_KING_F0, .flip = false, .angle = 0 },
	};

	return;
}


i32 get_id( Entity_manager * em )
{
	for( i32 i = 0; i < ENTITY_LIMIT; i++  )
		if( em->mask[i] == COMP_NONE )
			return i;
	return -1;
}

i32 create_entity( Entity_manager * em, i32 type_id, i32 x, i32 y, f32 direction, f32 rotation )
{
	i32 id = get_id( em );
	if( id == -1 || type_id >= ENTITY_TYPE_COUNT )
		return -1;
	Template temp = em->temps[type_id];
	em->mask[id]					= temp.mask;
	em->type_id[id]				= temp.type_id;
	em->movement[id]			= temp.movement;
	em->position[id]			= temp.position;
	em->collision[id] 		= temp.collision;
	em->visible[id]				= temp.visible;
	em->color[id]					= temp.color;
	em->target_color[id]	= temp.target_color;
	em->animation[id]			= temp.animation;	
	em->active[id]				= temp.active;	
	em->lighting[id]			= temp.lighting;	
	em->attack[id]				= temp.attack;	

	em->position[id].pos.x = x;
	em->position[id].pos.y = y;
	em->movement[id].direction = direction;
	em->visible[id].angle = rotation;
	return id;
}

i32 create_entity_particle( Entity_manager * em, i32 type_id, i32 x, i32 y, f32 direction, f32 rotation, Color color, f32 lifetime, i32 speed )
{
	i32 id = get_id( em );
	if( id == -1 || type_id >= ENTITY_TYPE_COUNT || type_id < 0 )
		return -1;
	Template temp = em->temps[type_id];
	em->mask[id]					= temp.mask;
	em->type_id[id]				= temp.type_id;
	em->movement[id]			= temp.movement;
	em->position[id]			= temp.position;
	em->collision[id] 		= temp.collision;
	em->visible[id]				= temp.visible;
	em->color[id]					= temp.color;
	em->target_color[id]	= temp.target_color;
	em->animation[id]			= temp.animation;	
	em->active[id]				= temp.active;	
	em->lighting[id]			= temp.lighting;	
	em->attack[id]				= temp.attack;	

	em->position[id].pos.x = x;
	em->position[id].pos.y = y;
	em->movement[id].direction = direction;
	em->movement[id].max_speed = speed;
	em->visible[id].angle = rotation;
	
	em->color[id] = color;
	em->animation[id].start_val = lifetime;
	return id;
}


bool is_touching_entities( Entity_manager * em ,i32 id0, i32 id1 )
{

	Circle hitcircle0 = { .center = (SDL_FPoint){ .x = em->position[id0].pos.x + em->position[id0].center.x, . y = em->position[id0].pos.y + em->position[id0].center.y}, .radius =  em->collision[id0] };
	Circle hitcircle1 = { .center = (SDL_FPoint){ .x = em->position[id1].pos.x + em->position[id1].center.x, . y = em->position[id1].pos.y + em->position[id1].center.y}, .radius =  em->collision[id1] };
	return is_circles_touching( &hitcircle0, &hitcircle1 );
}


u0 transfer_momentum( Entity_manager * em, i32 id0, i32 id1 )
{
	f32 rest = .5;
	f32 knockback = 0.3;
	
	SDL_FPoint p0 = { (em->position[id0].pos.x + em->position[id0].center.x) , (em->position[id0].pos.y +em->position[id0].center.y) };
	f64 p0_mass = em->movement[id0].mass;

	SDL_FPoint p1 = { (em->position[id1].pos.x + em->position[id1].center.x) , (em->position[id1].pos.y +em->position[id1].center.y) };
	f64 p1_mass = em->movement[id1].mass;
	
	f64 dx = p1.x - p0.x;
	f64 dy = p1.y - p0.y;
	f64 dist = sqrt( dx * dx + dy * dy );

	f64 nx = ( dist > 0.0001 )?(dx/dist): 1;
	f64 ny = ( dist > 0.0001 )?(dy/dist): 0;
	
	f64 rvx = em->movement[id1].velocity.x - em->movement[id0].velocity.x;
	f64 rvy = em->movement[id1].velocity.y - em->movement[id0].velocity.y;

	f64 velocity_along_normal = rvx * nx + rvy * ny;

	if( velocity_along_normal > 0 )
		return;

	f64 imulse_mag = -( 1.0 + rest ) * velocity_along_normal * knockback;
	imulse_mag /= (1.0 / p0_mass )	 + ( 1.0 / p1_mass );
	
	f64 imulse_x = imulse_mag * nx;
	f64 imulse_y = imulse_mag * ny;

	em->movement[id0].velocity.x -= imulse_x/ p0_mass;
	em->movement[id0].velocity.y -= imulse_y/ p0_mass;
	
	em->movement[id1].velocity.x += imulse_x/ p1_mass;
	em->movement[id1].velocity.y += imulse_y/ p1_mass;


	return;
}

u0 update_entity_attack_cooldown( Entity_manager * em, Int_list * room_entities, f32 delta_time )
{
	u32 required = ( COMP_ATTACK  );
	i32 id;
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		id = room_entities->items[i];
		if( ( em->mask[id] & required ) != required  )
			continue;
		if( em->attack[id].animating )
			continue;
		em->attack[id].accumulator += delta_time;
		if( em->attack[id].accumulator >= em->attack[id].ms_per_frame )
		{
			em->attack[id].animating = true;
			em->attack[id].accumulator -= em->attack[id].ms_per_frame;
		}
	}
	return;
}

SDL_FPoint push_entity_dir( f32 angle, f32 speed )
{
	SDL_FPoint dir = {0,0};
	f32 temp_angle = atan2(0,0);
	dir.x =  cos( temp_angle ) * speed ;
	dir.y =  sin( temp_angle ) * speed ;
	f32 len = sqrt( dir.x *dir.x + dir.y * dir.y);
	dir.x =  cos( angle ) * len ;
	dir.y =  sin( angle ) * len ;
	return dir;
}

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


u0 entity_collision( Entity_manager * em, Int_list * room_entities )
{
	u32 required = ( COMP_POSITION | COMP_MOVEMENT | COMP_SOLID  );
	i32 id0, id1;
	
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		
		id0 = room_entities->items[i];

		if( ( em->mask[id0] & required ) != required )// || em->type_id[id0] == PARTICLE_ID || em->type_id[id0] == PROJECTILE_ID )
			continue;
		
		for( i32 j = 0; j < room_entities->count; j++ )
		{
			id1 = room_entities->items[j];
			if( id0 == id1 )
				continue;
			if( ( em->mask[id1] & required ) != required )//|| em->type_id[id1] == PARTICLE_ID || em->type_id[id1] == PROJECTILE_ID  )
				continue;
			if( ( em->type_id[id0] == PLAYER_ID && em->type_id[id1] == PROJECTILE_ID ) || ( em->type_id[id0] == PROJECTILE_ID && em->type_id[id1] == PLAYER_ID ) )
				continue;
			if( !is_touching_entities( em, id0, id1) )
				continue;
			
			transfer_momentum( em, id0, id1 );	
			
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
			if( id0 == PLAYER_ID )
				continue;
			

			SDL_FRect p0 = { (em->position[id0].pos.x + em->position[id0].center.x) , (em->position[id0].pos.y +em->position[id0].center.y), 0,0  };
			SDL_FRect p1 = { (em->position[id1].pos.x + em->position[id1].center.x) , (em->position[id1].pos.y +em->position[id1].center.y), 0,0  };
			
			SDL_FPoint dir = push_entity_dir( find_angle_radians( &p1, &p0 ), 2 );
			em->movement[id0].velocity.x += dir.x;
			em->movement[id0].velocity.y += dir.y;
		}
	}
	return;
}


u0 entity_apply_momentum( Entity_manager * em, Int_list * room_entities, f32 delta_time )
{	
	u32 required = ( COMP_MOVEMENT | COMP_POSITION  );
	i32 id;
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		id = room_entities->items[i];
		if( ( em->mask[id] & required ) == required && em->type_id[id] != PROJECTILE_ID && em->type_id[id] != PARTICLE_ID )
		{
			em->movement[id].velocity.x += em->movement[id].momentum.x * delta_time;
			em->movement[id].velocity.y += em->movement[id].momentum.y * delta_time;
			f64 speed = sqrt( em->movement[id].velocity.x * em->movement[id].velocity.x + em->movement[id].velocity.y * em->movement[id].velocity.y );

			if( speed > 0.0 )
			{
				f64 speed_drop = em->movement[id].friction * delta_time;
				if( speed_drop >= speed )
				{
					em->movement[id].velocity.x = 0;
					em->movement[id].velocity.y = 0;
					speed = 0.0;
				}
				else
				{
					f64 scale = ( speed - speed_drop ) / speed;
					em->movement[id].velocity.x *= scale;
					em->movement[id].velocity.y *= scale;
					speed -= speed_drop;
				}
			}

			if( em->movement[id].max_speed > 0 && speed > em->movement[id].max_speed )
			{
				f64 clamp = em->movement[id].max_speed / speed;
				em->movement[id].velocity.x *= clamp;
				em->movement[id].velocity.y *= clamp;
			}

			em->position[id].pos.x += em->movement[id].velocity.x * delta_time;
			em->position[id].pos.y += em->movement[id].velocity.y * delta_time;
			
			em->movement[id].momentum.x = 0;
			em->movement[id].momentum.y = 0;
		}
	}
	return;
}


#define PLAYER_SPEED 800

u0 move_player( f64 input_x, f64 input_y, Entity_manager * em, i32 id )
{
	f64 len = sqrt( input_x * input_x + input_y * input_y );
	if( len > 0.0001 && em->movement[id].mass > 0 )
	{
		f64 dir_x = input_x / len;
		f64 dir_y = input_y / len;
		em->movement[id].momentum.x += ( dir_x * PLAYER_SPEED ) / em->movement[id].mass;
		em->movement[id].momentum.y += ( dir_y * PLAYER_SPEED ) / em->movement[id].mass;
	}
	return;
}


u0 update_player( Entity_manager * em, Int_list * room_entities )
{
	u32 required = ( COMP_PLAYER );
	i32 id;
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		id = room_entities->items[i];
		if( ( em->mask[id] & required ) == required  )
		{
			i32 numkeys;
			const bool * keys;
			keys = SDL_GetKeyboardState( &numkeys);
			f64 input_x = 0;
			f64 input_y = 0;
			
			if( numkeys > 0 )
			{
				if( keys[SDL_SCANCODE_D] ) input_x += 1.0;
				if( keys[SDL_SCANCODE_A] ) input_x -= 1.0;
				if( keys[SDL_SCANCODE_S] ) input_y += 1.0;
				if( keys[SDL_SCANCODE_W] ) input_y -= 1.0;
				
				if( input_x == 0 && input_y == 0 )
					return;
				move_player( input_x, input_y , em, id );
			}
		}

	}
	return;
}


u0 render_entities( SDL_Renderer * renderer, Entity_manager * em, Int_list * room_entities, Textures * textures, f32 x_offset, f32 y_offset )
{
	u32 required = ( COMP_VISIBLE | COMP_POSITION | COMP_SPRITE );
	i32 id; SDL_FRect dest;
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		id = room_entities->items[i];
		if( ( em->mask[id] & required ) != required  )
			continue;
		
		dest = em->position[id].pos;
		dest.x += x_offset;
		dest.y += y_offset;
		set_src_rect( &textures->src, em->visible[id].sprite_id );
		

		if( em->visible[id].type == SPRITE )
			SDL_RenderTextureRotated(renderer, textures->sprites, &textures->src, &dest, em->visible[id].angle, &em->position[id].center, em->visible[id].flip  );
		else
			SDL_RenderTextureRotated(renderer, textures->sheet, &textures->src, &dest, em->visible[id].angle, &em->position[id].center, em->visible[id].flip  );
	//	fill_circle( renderer, &(Circle){ .center = (SDL_FPoint){ .x = em->position[id].pos.x + em->position[id].center.x, .y = em->position[id].pos.y + em->position[id].center.y }, .radius = em->collision[id] } );
	}
	return;
}



/*
u0 append_entity(Entity_manager * em )
{
	for()
	return;
}

u0 push_entity_dir( Entity * e, f32 angle, f32 speed )
{
	SDL_FRect dir = {0,0,0,0};
	f32 temp_angle = atan2(0,0);
	dir.x =  cos( temp_angle ) * speed ;
	dir.y =  sin( temp_angle ) * speed ;
	f32 len = sqrt( dir.x *dir.x + dir.y * dir.y);
	dir.x =  cos( angle ) * len ;
	dir.y =  sin( angle ) * len ;
 	len = sqrt( dir.x *dir.x + dir.y * dir.y);
	dir.x = (( dir.x / len ) * speed ) ;
	dir.y = (( dir.y / len ) * speed ) ;
	add_rects( &e->velocity, &dir );
	return;
}
*/

/*
Entity * init_entity( i32 type, i32 sprite_id, i32 x, i32 y, i32 w, i32 h )
{
	Entity * e = calloc( 1, sizeof( Entity ) );
	e->type_id = type;
	e->sprite_id = sprite_id;
	
	init_rect( &e->pos, x, y, w, h );
	init_rect( &e->velocity, 0, 0, 0, 0 );
	init_rect( &e->momentum, 0, 0, 0, 0 );
	init_rect( &e->hitbox, e->pos.x + e->pos.w / 4, e->pos.y + e->pos.h / 4, e->pos.w - e->pos.w /3, e->pos.h - e->pos.h /3 );

	return e;
}


u0 entity_transpher_momentum( Entity * e0, Entity * e1, f32 rest, f32 knockback )
{

	SDL_FPoint p0 = { e0->hitbox.x + e0->hitbox.w / 2, e0->hitbox.y + e0->hitbox.h / 2 };
	SDL_FPoint p1 = { e1->hitbox.x + e1->hitbox.w / 2, e1->hitbox.y + e1->hitbox.h / 2 };

	f64 dx = p1.x - p0.x;
	f64 dy = p1.y - p0.y;
	f64 dist = sqrt( dx * dx + dy * dy );

	f64 nx = ( dist > 0.0001 )?(dx/dist): 1;
	f64 ny = ( dist > 0.0001 )?(dy/dist): 1;
	
	f64 rvx = e1->velocity.x - e0->velocity.x;
	f64 rvy = e1->velocity.y - e0->velocity.y;

	f64 velocity_along_normal = rvx * nx + rvy * ny;

	if( velocity_along_normal > 0)
		return;

	f64 imulse_mag = -( 1.0 + rest ) * velocity_along_normal * knockback;
	imulse_mag /= (1.0 / e0->mass )	 + ( 1.0 / e1->mass );
	
	f64 imulse_x = imulse_mag * nx;
	f64 imulse_y = imulse_mag * ny;

	e0->velocity.x -= imulse_x/ e0->mass;
	e0->velocity.y -= imulse_y/ e0->mass;

	e1->velocity.x += imulse_x/ e1->mass;
	e1->velocity.y += imulse_y/ e1->mass;

	return;
}


u0 entity_collision( Entity * e, SDL_FRect * object )
{
	if( is_touching( &e->hitbox, object )  )
	{
		f64 overlap_left   = (e->hitbox.x + e->hitbox.w) - object->x;         // Box hit left side of wall
		f64 overlap_right  = (object->x + object->w) - e->hitbox.x;         // Box hit right side of wall
		f64 overlap_top    = (e->hitbox.y + e->hitbox.h) - object->y;         // Box hit top side of wall
		f64 overlap_bottom = (object->y + object->h) - e->hitbox.y;         // Box hit bottom side of wall
		f64 min_x = (overlap_left < overlap_right) ? -overlap_left : overlap_right;
		f64 min_y = (overlap_top < overlap_bottom) ? -overlap_top : overlap_bottom;
		f64 add = 1;
		if( fabs( min_x ) < fabs( min_y ) )
		{
			if( min_x < 0 ) add *= -1;
			e->pos.x += min_x + add;
			e->velocity.x = 0;
			e->momentum.x =0;
		}
		else
		{
			if( min_y < 0 ) add *= -1;
			e->pos.y += min_y + add;
			e->velocity.y = 0;
			e->momentum.y =0;
		}
	}
	return;
}


u0 update_entity( Entity * e, f32 delta_time )
{	
	
	e->velocity.x += e->momentum.x * delta_time;
	e->velocity.y += e->momentum.y * delta_time;
	
	f64 speed = sqrt( e->velocity.x * e->velocity.x + e->velocity.y * e->velocity.y );
	if( speed > 0.0 )
	{
		f64 speed_drop = e->friction * delta_time;
		if( speed_drop >= speed )
		{
			e->velocity.x = 0;
			e->velocity.y = 0;
			speed = 0.0;
		}
		else
		{
			f64 scale = ( speed - speed_drop ) / speed;
			e->velocity.x *= scale;
			e->velocity.y *= scale;
			speed -= speed_drop;
		}
	}

	if( e->max_speed > 0 && speed > e->max_speed )
	{
		f64 clamp = e->max_speed / speed;
		e->velocity.x *= clamp;
		e->velocity.y *= clamp;
	}

	e->pos.x += e->velocity.x *delta_time;
	e->pos.y += e->velocity.y *delta_time;
	
	e->momentum.x = 0;
	e->momentum.y = 0;

	init_rect( &e->hitbox, e->pos.x + e->pos.w / 4, e->pos.y + e->pos.h / 4, e->pos.w - e->pos.w /3, e->pos.h - e->pos.h /3 );
	return;
}


u0 render_entity( SDL_Renderer * renderer, Entity * e, Textures * textures )
{
	set_src_rect( &textures->src, e->sprite_id );
	SDL_RenderTexture( renderer, textures->sprites, &textures->src, &e->pos );
//	SDL_RenderFillRect( renderer, &e->hitbox );
	return;
}
*/
