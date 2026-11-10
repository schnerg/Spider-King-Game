#include "include/app_info.h"


u0 print_app_info( SDL_Renderer * renderer, App_info * app_info )
{
	SDL_SetRenderDrawColor( renderer, 255, 255, 255, 255 );
	SDL_RenderDebugTextFormat( renderer, 0.0f, 0.0f, "%i", app_info->fps );
	return;
}


u0 init_app_info( App_info * app_info )
{
	app_info->show_fps = true;
	app_info->running = true;
	return;
}
