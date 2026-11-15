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
	
	//u64 current_time, last_time = SDL_GetTicks();
	u64 current_time;
	u64 last_time = SDL_GetPerformanceCounter();
	u64 freq = SDL_GetPerformanceFrequency();

	u64 last_fps_time = SDL_GetTicks();
	
	init( &state );
	while( state.app_info.running )
	{
		current_time = SDL_GetPerformanceCounter();
		state.app_info.delta_time = (f64)(current_time - last_time) / (f64)freq;
		last_time = current_time;
		tick( &state );
		fps_count++;
		u64 current_ms = SDL_GetTicks();	
		if( current_ms > last_fps_time + 1000 )
		{
			last_fps_time = current_ms;
			state.app_info.fps = fps_count;
			fps_count = 0;
		}
	}
	quit( &state );
	return 0;
}
