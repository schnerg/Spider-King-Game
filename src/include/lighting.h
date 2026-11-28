#ifndef LIGHTING_H
#define LIGHTING_H

#include <SDL3/SDL.h>
//#include <SDL3_image/SDL_image.h>
#include "sys/global.h"
#include "entity.h"
#include "list.h"
#include "app_info.h"
#include "colors.h"
#include "tools.h"
#include "textures.h"


typedef struct
{
	SDL_Texture * lightmap;
	SDL_Texture * light_glow;
}LightMap;


/*
typedef struct
{
	Lightsource source;
	f32 r, g, b;
	f32 target_r, target_g, target_b, target_brightness;
	f32 speed;
	f32 update_speed;
	f32 timer;
}FireLight;

*/


//u0 render_light_rgb( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer, u8 r, u8 g, u8 b );
//u0 render_light_rgb( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer, u8 r, u8 g, u8 b );

//u0 render_light( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer );

u0 init_lighting( LightMap * lightmap, SDL_Renderer * renderer );

u0 upate_firelight( Entity_manager * em, Int_list * room_entities, f32 delta_time );
//u0 init_lightsource( Lightsource * lightsource, i32 x, i32 y, i32 brightness, u32 color );
//u0 change_lightsource_color( Lightsource * lightsource, u32 color );

u0 update_lighting( LightMap * lightmap, SDL_Renderer * renderer );
u0 render_lightsource( Entity_manager * em, Int_list * entity_ids, LightMap * lightmap, SDL_Renderer * renderer, f32 x_offset, f32 y_offset );
//u0 render_lighting( LightMap * lightmap, SDL_Renderer * renderer );
u0 render_light_map( LightMap * lightmap, SDL_Renderer * renderer );

/*
u0 render_firelight( LightMap * lightmap, FireLight * firelight, SDL_Renderer * renderer );
u0 upate_firelight( FireLight * firelight, f32 delta_time );
u0 init_firelight( FireLight * firelight, i32 x, i32 y, u32 color, f32 change_speed, f32 update_speed  );
*/
#endif
