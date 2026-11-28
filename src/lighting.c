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


u0 upate_firelight( Entity_manager * em, Int_list * room_entities, f32 delta_time )
{
	u32 required = ( COMP_COLOR | COMP_ANIMATION | COMP_COLOR_CHANGE );
	i32 id;
	for( i32 i = 0; i < room_entities->count; i++ )
	{
		id = room_entities->items[i];
		if( ( em->mask[id] & required ) == required && em->type_id[id] == TORCH_ID )
		{
			em->lighting[id].accumulator += delta_time;
			if( em->lighting[id].accumulator > em->lighting[id].ms_per_frame)
			{
				if( rand() % 100 < 25 )// 25 % chance of changing colors
				{
					f32 heat = random_float( 0.0, 1.0f );
					heat *= heat;
					em->target_color[id].r = random_float( 230.0f, 255.0f );
					em->target_color[id].g  = 40.f + ( heat * 150.0f); 
					em->target_color[id].b = ( heat > 0.75f )?  ( heat * 45.0f ): 0.0f;
					em->target_color[id].a = 240.0f + ( heat * 40.0f) ;
					em->animation[id].start_val = random_float( 0.016f, 0.033f);
				}
				em->color[id].r	+= ( em->target_color[id].r - em->color[id].r ) * em->animation[id].start_val;
				em->color[id].g	+= ( em->target_color[id].g - em->color[id].g ) * em->animation[id].start_val;
				em->color[id].b	+= ( em->target_color[id].b - em->color[id].b ) * em->animation[id].start_val;
				em->color[id].a	+= ( em->target_color[id].a - em->color[id].a ) * em->animation[id].start_val;
				em->lighting[id].accumulator -= em->lighting[id].ms_per_frame;
			}

		
		}
	}
	return;
}

u0 init_lighting( LightMap * lightmap, SDL_Renderer * renderer )
{
	lightmap->lightmap = SDL_CreateTexture( renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREEN_WIDTH, SCREEN_HEIGHT );
	lightmap->light_glow = load_texture( "assets/light.png", renderer );
	SDL_SetTextureScaleMode( lightmap->lightmap, SDL_SCALEMODE_NEAREST);
	SDL_SetTextureScaleMode( lightmap->light_glow, SDL_SCALEMODE_NEAREST);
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



u0 render_lightsource( Entity_manager * em, Int_list * entity_ids, LightMap * lightmap, SDL_Renderer * renderer, f32 x_offset, f32 y_offset )
{
	u32 required = ( COMP_LIGHTSOURCE | COMP_POSITION | COMP_COLOR );
	i32 id;
	for( i32 i = 0; i < entity_ids->count; i++ )
	{
		id = entity_ids->items[i];
		if( ( em->mask[id] & required ) == required  )
		{
			SDL_SetRenderTarget( renderer, lightmap->lightmap );
			SDL_SetTextureColorMod( lightmap->light_glow, (u8)(em->color[id].r),  (u8)(em->color[id].g), (u8)(em->color[id].b) );
			SDL_SetTextureBlendMode( lightmap->light_glow, SDL_BLENDMODE_ADD );
			SDL_FRect dest = { (x_offset + em->position[id].pos.x) - em->color[id].a ,(y_offset+ em->position[id].pos.y) - em->color[id].a, em->color[id].a * 2.0f, em->color[id].a * 2.0f };
			SDL_RenderTexture( renderer, lightmap->light_glow, NULL, &dest );
			SDL_SetRenderTarget( renderer, NULL );
		}
	}
	return;
}


u0 render_light_map( LightMap * lightmap, SDL_Renderer * renderer )
{
	SDL_SetRenderTarget( renderer, NULL );
	SDL_RenderTexture( renderer, lightmap->lightmap, NULL, NULL );
	return;
}
