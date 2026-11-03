#ifndef APP_INFO_H
#define APP_INFO_H

#include "sys/global.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 640

typedef struct
{	
	i32 FPS;
	f64 delta_time;
	bool running;
}App_info;

u0 init_app_info( App_info * app_info );

#endif
