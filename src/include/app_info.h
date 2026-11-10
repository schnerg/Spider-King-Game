#ifndef APP_INFO_H
#define APP_INFO_H

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "strings.h"
#include "colors.h"

// aspect ration 16:9
#define FPS 60
#define FRAME_LENGTH 1000 / FPS

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 360
#define CELL_SIZE 32

typedef struct
{	
	bool show_fps;
	i32 fps;
	f64 delta_time;
	bool running;
}App_info;

u0 print_app_info( SDL_Renderer * renderer, App_info * app_info );
u0 init_app_info( App_info * app_info );

#endif
