#include "include/particles.h"


SDL_FPoint get_dir( f32 angle, f32 speed )
{
	SDL_FPoint dir = {0,0};
	f32 temp_angle = atan2(dir.x,dir.y);
	
	dir.x =  cos( temp_angle ) * speed ;
	dir.y =  sin( temp_angle ) * speed ;

	f32 len = sqrt( dir.x *dir.x + dir.y * dir.y);
	dir.x =  cos( angle ) * len  ;
	dir.y =  sin( angle ) * len  ;
	
 	//len = sqrt( dir.x *dir.x + dir.y * dir.y);
	//dir.x = (( dir.x / len ) * speed ) ;
	//dir.y = (( dir.y / len ) * speed ) ;
	return dir;
}


u0 update_projectile( Entity_manager * em, Int_list * room_entities, f32 delta_time )
{
	//u32 required = ( COMP_POSITION );
	i32 id;
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		id = room_entities->items[i];

		if( em->mask[id] != COMP_NONE && (em->type_id[id] == PROJECTILE_ID || em->type_id[id] == PARTICLE_ID ) )
		{
			if( em->movement[id].momentum.x == 0 && em->movement[id].momentum.y == 0 )
				em->movement[id].momentum = get_dir( em->movement[id].direction, em->movement[id].max_speed );
			em->movement[id].velocity = em->movement[id].momentum;
			em->position[id].pos.x += em->movement[id].momentum.x * delta_time ;//* em->animation[id].accumulator;
			em->position[id].pos.y += em->movement[id].momentum.y* delta_time ;//* em->animation[id].accumulator;

			em->animation[id].accumulator += delta_time;
			while( em->animation[id].accumulator >= em->animation[id].ms_per_frame )
			{
				em->animation[id].start_val--;
				em->animation[id].accumulator -= em->animation[id].ms_per_frame;
				if( em->animation[id].start_val < 0 )
				{
					remove_item( room_entities, i );
				 	em->mask[id] = COMP_NONE ;
					i--;
					break;
				}
			}
		}
	}
	return;
}



/*
u0 reset_pariticles( Particles * particles )
{
	for( i32 i = 0; i < PARTICLE_LIMIT; i++ )
		particles->particles[i].on = false;
	return;
}

u0 init_particles( Particles * particles )
{
	particles->index = 0;
	for( i32 i = 0; i < PARTICLE_LIMIT; i++ )
		particles->particles[i].on = false;
	return;
}

u0 setx(SDL_FPoint * v,f32 value)
{
	v->x = value;
	return;
}


f32 getx(SDL_FPoint * v)
{
	return v->x;
}

u0 sety(SDL_FPoint * v,f32  value)
{
	v->y = value;
	return;
}


f32 gety(SDL_FPoint * v)
{
	return v->y;
}


u0 create_vector( SDL_FPoint * v, f32 x, f32 y )
{
	setx( v, x );
	sety( v, y );
	return;
}

f32 get_angle( SDL_FPoint * v );
f32 get_lenth( SDL_FPoint * v );


u0 set_angle( SDL_FPoint * v, f32 angle)
{
	int lenth = get_lenth( v );
	v->x = cos( angle ) * lenth;
	v->y = sin( angle ) * lenth;
	return;
}


f32 get_angle( SDL_FPoint * v )
{
	return atan2( v->y, v->x );
}


u0 set_lenth( SDL_FPoint * v, f32 lenth )
{
	f32 angle = get_angle( v );
	v->x = cos( angle ) * lenth;
	v->y = sin( angle ) * lenth;
	return;
}

f32 get_lenth( SDL_FPoint * v )
{
	return sqrt( v->x * v->x + v->y * v->y );	
}



SDL_FPoint * add_vectors( SDL_FPoint * v0, SDL_FPoint* v1 )
{
	SDL_FPoint * temp = calloc( 1, sizeof( SDL_FPoint ) );
	create_vector( temp, v0->x +v1->x, v0->y + v1->y );
	return temp; 
}
SDL_FPoint * sub_vectors( SDL_FPoint * v0, SDL_FPoint * v1 )
{
	SDL_FPoint * temp = calloc( 1, sizeof( SDL_FPoint ) );
	create_vector( temp, v0->x -v1->x, v0->y - v1->y );
	return temp; 
}
SDL_FPoint * multiply_vectors(SDL_FPoint * v0,f32 value)
{
	SDL_FPoint * temp = calloc( 1, sizeof( SDL_FPoint ) );
	create_vector( temp, v0->x * value, v0->y * value );
	return temp; 
}

SDL_FPoint * divide_vectors( SDL_FPoint * v0, f32 value )
{
	SDL_FPoint * temp = calloc( 1, sizeof( SDL_FPoint ) );
	create_vector( temp, v0->x / value, v0->y / value );
	return temp; 
}

u0 add_to_vector( SDL_FPoint * v0, SDL_FPoint * v1 )
{
	v0->x += v1->x;
	v0->y += v1->y;
	return;
}


u0 sub_from( SDL_FPoint * v0, SDL_FPoint *v1 )
{
	v0->x -= v1->x;
	v0->y -= v1->y;
	return;
}

u0 mul_by(SDL_FPoint * v0, f32 value)
{
	v0->x *= value; 
	v0->y *= value;
	return;
}

u0 div_by( SDL_FPoint * v0, f32 value )
{
	v0->x /= value; 
	v0->y /= value;
	return;
}

//Particles
//u0 create_particle_ex( Particle * p, f32 x, f32 y, f32 speed, f32 dir, f32 gravity, i32 life_time, bool on )

u0 create_particle_ex(Particle * p, f32 x, f32 y, f32 speed, f32 dir,f32 mass, f32 gravity, i32 life_time, bool on, bool solid,  f32 brightness, u32 color )
{
	create_vector( &p->position, x, y );	
	create_vector( &p->momentum, 0, 0 );
	p->mass = mass;	
	
	set_lenth( &p->momentum, speed );
	set_angle( &p->momentum, dir);
	
	create_vector( &p->gravity, 0 ,gravity );	
	p->on = on;
	p->solid = solid;
	p->angle = dir;
	p->life_time = life_time;
	p->accumulator = 0;
	//init_lightsource( &p->lightsource, x, y, brightness, color );
	return;
}

u0 create_particle(Particle * p, f32 x, f32 y, f32 speed, f32 dir, f32 gravity)
{
	create_vector( &p->position, x, y );	
	create_vector( &p->velocity, 0, 0 );
	set_lenth( &p->velocity, speed );
	set_angle( &p->velocity, dir );
	create_vector( &p->gravity, 0, gravity );	
	return;
}

u0 accelerate_particle(Particle * p, SDL_FPoint * v )
{
	add_to_vector( &p->velocity, v );
	return;
}

u0 update_particle_ex( Particle * p, f32 delta_time, LightMap * lightmap, SDL_Renderer * renderer )
{
	f32 vx, vy;
	if( p->on )
	{	
		//render_light( lightmap, &p->lightsource, renderer );
		p->accumulator += delta_time;
		if( p->accumulator > FRAME_LENGTH)
		{
			//add_to_vector( &p->position, &p->velocity );
			add_to_vector( &p->momentum, &p->gravity );
			vx = (p->momentum.x * p->accumulator);// p->mass;
			vy = (p->momentum.y * p->accumulator);//p->mass;
			p->position.x += vx; * p->accumulator;
			p->position.y += vy ;* p->accumulator;
			p->life_time--;
			//p->lightsource.x = p->position.x;
			//p->lightsource.y = p->position.y;
		//	render_light( lightmap, &p->lightsource, renderer );
			if( p->life_time < 0 )
				p->on = false;
			p->accumulator -= FRAME_LENGTH;
		}
	}
	return;
}
u0 update_Particle( Particle * p )
{
	add_to_vector( &p->position, &p->velocity );
	add_to_vector( &p->velocity, &p->gravity );
	return;
}
*/
