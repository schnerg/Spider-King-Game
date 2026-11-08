#ifndef APP_INFO_H
#define APP_INFO_H

#include "sys/global.h"

// aspect ration 16:9
#define FPS 60
#define FRAME_LENGTH 1000 / FPS

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 360
#define CELL_SIZE 32

typedef struct
{	
	i32 fps;
	f64 delta_time;
	bool running;
}App_info;

u0 init_app_info( App_info * app_info );

#endif
