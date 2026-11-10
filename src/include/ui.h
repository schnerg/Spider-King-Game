#ifndef UI_H
#define UI_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "sys/global.h"
#include "app_info.h"
#include "dungeon.h"
#include "colors.h"
#include "tools.h"
#include "collision.h"


typedef struct
{
	SDL_Renderer * renderer;
	u8 * layout;
	bool paused;
	SDL_Texture * pause;
	SDL_Texture * hud;
}UI;


u0 init_ui( UI * ui, u8 * layout, SDL_Renderer * renderer );
u0 free_ui( UI * ui );
u0 update_hud( UI * ui, i32 current_room );
u0 update_pause( UI * ui );
u0 render_pause( UI * ui );
u0 render_hud( UI * ui );
#endif
