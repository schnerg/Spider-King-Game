#include "include/lighting.h"


u0 rgba_colors_shifter( u8 *r, u8 *g, u8 *b, i32 speed )
{
	i32 temp_r = *r;
	i32 temp_g = *g;
	i32 temp_b = *b;

	if ( temp_r > 0 && temp_b == 0 ) 
	{
			temp_r -= speed;
			temp_g += speed;
	} 
	else if ( temp_g > 0 && temp_r == 0 )
	{
			temp_g -= speed;
			temp_b += speed;
	} 
	else
	{
			temp_b -= speed;
			temp_r += speed;
	}
	*r = (temp_r < 0) ? 0 : ((temp_r > 255) ? 255 : temp_r);
	*g = (temp_g < 0) ? 0 : ((temp_g > 255) ? 255 : temp_g);
	*b = (temp_b < 0) ? 0 : ((temp_b > 255) ? 255 : temp_b);
	return;
}




//u0 init_lightsource( Lightsource * lightsource, i32 x, i32 y, i32 brightness )
//u0 render_light_rgb( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer, u8 r, u8 g, u8 b );


u0 change_lightsource_color( Lightsource * lightsource, u32 color )
{
	lightsource->color = color;
	return;
}


u0 init_lightsource( Lightsource * lightsource, i32 x, i32 y, i32 brightness, u32 color )
{
	lightsource->x = x;
	lightsource->y = y;
	lightsource->brightness = brightness;
	lightsource->color = color;
	return;
}

u0 init_firelight( FireLight * firelight, i32 x, i32 y, u32 color, f32 change_speed, f32 update_speed  )
{
	init_lightsource( &firelight->source, x, y, 230, color );
	firelight->speed = change_speed;
	firelight->timer = 0;//1000 / update_speed;
	firelight->update_speed = 1 / update_speed;

	firelight->r = 240;
	firelight->g = 120;
	firelight->b = 10;
	firelight->target_r = firelight->r;
	firelight->target_g = firelight->g;
	firelight->target_b = firelight->b;
	firelight->target_brightness = 230;
	return;
}

u0 upate_firelight( FireLight * firelight, f32 delta_time )
{
	firelight->timer += delta_time;
	
	if( firelight->timer > firelight->update_speed )
	{
		if( rand() % 100 < 25 )// 25 % chance of changing colors
		{
			f32 heat = random_float( 0.0, 1.0f );
			heat *= heat;
			firelight->target_r = random_float( 230.0f, 255.0f );
			firelight->target_g = 40.f + ( heat * 150.0f); 
			firelight->target_b = ( heat > 0.75f )?  ( heat * 45.0f ): 0.0f;
			firelight->target_brightness = 240.0f + ( heat * 40.0f) ;
			firelight->speed = random_float( 0.016f, 0.033f);
		}
		firelight->r += ( firelight->target_r - firelight->r ) * firelight->speed;
		firelight->g += ( firelight->target_g - firelight->g ) * firelight->speed;
		firelight->b += ( firelight->target_b - firelight->b ) * firelight->speed;
		firelight->source.brightness += ( firelight->target_brightness - firelight->source.brightness ) * firelight->speed;
		firelight->timer -= firelight->update_speed;
	}
	return;
}


u0 init_lighting( LightMap * lightmap, SDL_Renderer * renderer )
{
	lightmap->lightmap = SDL_CreateTexture( renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT );
	lightmap->light_glow = load_texture( "src/include/assets/light.png", renderer );
	SDL_SetTextureBlendMode( lightmap->lightmap, SDL_BLENDMODE_MOD );
	return;
}


u0 update_lighting( LightMap * lightmap, SDL_Renderer * renderer )
{
	SDL_SetRenderTarget( renderer, lightmap->lightmap );
	SDL_SetRenderDrawColor( renderer, 40, 40, 60, 255 );
	SDL_RenderClear( renderer );
	SDL_SetRenderTarget( renderer, NULL );
	return;
}

//u0 render_light_color( LightMap * lightmap, Lightsource * lightsource, SDL_FColor * color )

//u0 render_light_rgb( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer, u8 r, u8 g, u8 b );
u0 render_light( LightMap * lightmap, Lightsource * lightsource, SDL_Renderer * renderer )
{
	SDL_SetRenderTarget( renderer, lightmap->lightmap );
	SDL_SetTextureColorMod( lightmap->light_glow, (u8)(lightsource->color>>24), (u8)(lightsource->color>>16), (u8)(lightsource->color>>8) );
	SDL_SetTextureBlendMode( lightmap->light_glow, SDL_BLENDMODE_ADD );
	SDL_FRect dest = { lightsource->x - lightsource->brightness, lightsource->y - lightsource->brightness, lightsource->brightness *2.0f, lightsource->brightness *2.0f };
	SDL_RenderTexture( renderer, lightmap->light_glow, NULL, &dest );
	SDL_SetRenderTarget( renderer, NULL );
	return;
}

u0 render_firelight( LightMap * lightmap, FireLight * firelight, SDL_Renderer * renderer )
{
	change_lightsource_color( &firelight->source, rgba_to_hex( (u8)firelight->r, (u8)firelight->g, (u8)firelight->b, 255 ) );
	render_light( lightmap, &firelight->source, renderer );
	return;
}

u0 render_light_map( LightMap * lightmap, SDL_Renderer * renderer )
{
	SDL_SetRenderTarget( renderer, NULL );
	SDL_RenderTexture( renderer, lightmap->lightmap, NULL, NULL );
	return;
}
