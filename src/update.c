#include "include/update.h"


u0 update( State * state )
{
	update_lighting( &state->lightmap, state->renderer );
	/*
	for( i32 y = 0; y < DUNGEON_HEIGHT; y++ )
	{
		for( i32 x = 0; x < DUNGEON_WIDTH; x++ )
		{
			i32 index = y * DUNGEON_WIDTH + x;
			if( 0 == state->dungeon.layout[index] )
				printf(".");
			else if( index == state->dungeon.current_room_index )
				printf("@");
			else
				printf("#");
		}
		printf( "\n" );
	}
*/
	update_dungeon( &state->dungeon, &state->lightmap, state->renderer );

	if( !state->dungeon.transition.animating )	
	{
		for( i32 i = 0; i < PARTICLE_LIMIT; i++ )
		{
			if( state->particles.particles[i].on )
				update_particle_ex( &state->particles.particles[i], state->app_info.delta_time, &state->lightmap, state->renderer );
		}
	}
	else
 		reset_pariticles( &state->particles );
	return;
}
