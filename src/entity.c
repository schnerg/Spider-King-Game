#include "include/entity.h"

SDL_FRect get_dir( f32 angle, i32 speed )
{
	SDL_FRect dir = {0,0,0,0};
	f32 temp_angle = atan2( 0, 0 );
	dir.x = cos( temp_angle ) * speed;
	dir.y = sin( temp_angle ) * speed;
	i32 length = sqrt( dir.x * dir.x + dir.y * dir.y );
	dir.x = cos( angle ) * length;
	dir.y = sin( angle ) * length;
	return dir;
}



u0 push_entity_dir( Entity * e, f32 angle, i32 speed )
{
	SDL_FRect dir = {0,0,0,0};
	f32 temp_angle = atan2( 0, 0 );
	dir.x = cos( temp_angle ) * speed;
	dir.y = sin( temp_angle ) * speed;
	i32 length = sqrt( dir.x * dir.x + dir.y * dir.y );
	dir.x = cos( angle ) * length;
	dir.y = sin( angle ) * length;
	add_rects( &e->pos, &dir );
	return;
}


Entity * init_entity( i32 id, i32 type, i32 sprite_id, bool active, bool solid, bool object, i32 x, i32 y, i32 w, i32 h )
{
	Entity * e = calloc( 1, sizeof( Entity ) );
	e->id = id;
	e->type = type;
	e->sprite_id = sprite_id;
	e->active = active;
	e->object = object;
	e->solid = solid;
	init_rect( &e->pos, x, y, w, h );
	init_rect( &e->hitbox, e->pos.x + e->pos.w / 4, e->pos.y + e->pos.h / 4, e->pos.w - e->pos.w /3, e->pos.h - e->pos.h /3 );
	e->state = 0;
	return e;
}


//u0 entity_colision( Entity * e, SDL_FRect object, i32 speed )
u0 entity_collision( Entity * e, SDL_FRect * object )
{
	SDL_FRect p0, p1;
	if( is_touching( &e->hitbox, object )  )
	{
		init_rect( &p0, e->hitbox.x + (e->hitbox.w /2), e->hitbox.y + ( e->hitbox.h / 2 ), 0, 0  );
		init_rect( &p1, object->x + (object->w / 2 ), object->y + (object->h/ 2), 0, 0  );
		f32 angle = find_angle_radians( &p1, &p0 );
		push_entity_dir( e, angle, 1 );
	}
	return;
}

u0 update_entity( Entity * e )
{
	init_rect( &e->hitbox, e->pos.x + e->pos.w / 4, e->pos.y + e->pos.h / 4, e->pos.w - e->pos.w /3, e->pos.h - e->pos.h /3 );
	return;
}


u0 render_entity( SDL_Renderer * renderer, Entity * e, Textures * textures )
{
	set_src_rect( &textures->src, e->sprite_id );
	SDL_RenderTexture( renderer, textures->sprites, &textures->src, &e->pos );
//	SDL_RenderFillRect( renderer, &e->hitbox );
	return;
}
