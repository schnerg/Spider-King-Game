#include "include/main.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

typedef struct {
    State state;
    i32 fps_count;
    u64 last_time;
    u64 freq;
    u64 last_fps_time;
} LoopContext;

u0 tick( State * state )
{
    events( state );
    update( state );
    render( state );
    return;
}

static u0 main_loop( void * arg )
{
    LoopContext * ctx = (LoopContext *)arg;

    u64 current_time = SDL_GetPerformanceCounter();
    ctx->state.app_info.delta_time = (f64)(current_time - ctx->last_time) / (f64)ctx->freq;
    ctx->last_time = current_time;

    tick( &ctx->state );

    ctx->fps_count++;
    u64 current_ms = SDL_GetTicks();
    if( current_ms > ctx->last_fps_time + 1000 )
    {
        ctx->last_fps_time = current_ms;
        ctx->state.app_info.fps = ctx->fps_count;
        ctx->fps_count = 0;
    }

#ifdef __EMSCRIPTEN__
    if( !ctx->state.app_info.running )
    {
        emscripten_cancel_main_loop();
        quit( &ctx->state );
    }
#endif
}

i32 main( u0 )
{
    static LoopContext ctx = {0};

    ctx.last_time = SDL_GetPerformanceCounter();
    ctx.freq = SDL_GetPerformanceFrequency();
    ctx.last_fps_time = SDL_GetTicks();

    init( &ctx.state );

#ifdef __EMSCRIPTEN__
    // 0 = sync to browser's requestAnimationFrame (usually 60/120Hz)
    // 1 = simulate infinite loop (stops main() from exiting prematurely)
    emscripten_set_main_loop_arg( main_loop, &ctx, 0, 1 );
#else
    while( ctx.state.app_info.running )
    {
        main_loop( &ctx );
    }
    quit( &ctx.state );
#endif

    return 0;
}
/*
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

*/
