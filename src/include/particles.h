#ifndef PARTICLES_H 
#define PARTICLES_H 

#include <math.h> 
#include <SDL3/SDL.h> 
#include "sys/global.h"
#include "entity.h"

#define PARTICLE_DIR_RIGHT 0.f
#define PARTICLE_DIR_DOWN 1.5708
#define PARTICLE_DIR_LEFT 3.14159
#define PARTICLE_DIR_UP 4.71239



//u0 update_particle_pos( Entity_manager * em, Int_list * room_entities, f32 delta_time );
u0 update_projectile( Entity_manager * em, Int_list * room_entities, f32 delta_time );

	//#include "lighting.h"

/*
#define PARTICLE_LIMIT 100
#define PARTICLE_MASS 5


typedef struct
{

	SDL_FPoint position;	
	SDL_FPoint momentum;
	
	//SDL_FPoint gravity;
	//Lightsource lightsource;
	f32 accumulator;
	f32 angle;
	f32 mass;
	bool solid;
	bool on;
	i32 life_time;

}Particle;

typedef struct
{
	Particle particles[PARTICLE_LIMIT];
	i32 index;
}Particles;


//SDL_FPoints
//u0 create_vector( SDL_FPoint * v, f32 x, f32 y );
//u0 set_angle( SDL_FPoint * v, f32 angle );
//u0 set_lenth( SDL_FPoint * v, f32 lenth );

//partivels
u0 create_particle( Particle * p, f32 x, f32 y, f32 speed, f32 dir, f32 gravity );
u0 create_particle_ex(Particle * p, f32 x, f32 y, f32 speed, f32 dir, f32 gravity, f32 mass, i32 life_time, bool on, bool solid, f32 brightness, u32 color );
u0 update_particle( Particle * p );
//u0 update_particle_ex( Particle * p, f32 delta_time );
u0 update_particle_ex( Particle * p, f32 delta_time, LightMap * lightmap, SDL_Renderer * renderer );
u0 accelerate_particle( Particle * p, SDL_FPoint * v );


u0 reset_pariticles( Particles * particles );
u0 init_particles( Particles * particls );
*/
#endif
