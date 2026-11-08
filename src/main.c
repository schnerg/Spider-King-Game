#include "include/main.h"


u0 tick( State * state )
{
	events( state );
	update( state );
	render( state );
	return;
}


//i32 main( i32 argc, char * argv[] )
i32 main( u0 )
{	
	State state;
	i32 fps_count = 0;	
	u64 current_time, last_time = SDL_GetTicks();
	init( &state );
	while( state.app_info.running )
	{
		current_time = SDL_GetTicks();
		tick( &state );
		fps_count++;
		state.app_info.delta_time =  SDL_GetTicks() - current_time;
		if( current_time > last_time + 1000 )
		{
			last_time = current_time;
			state.app_info.fps = fps_count;
			fps_count = 0;
		}
	}
	quit( &state );
	return 0;
}
