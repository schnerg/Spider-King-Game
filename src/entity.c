#include "include/entity.h"
//#define GRAVITY 9.81


u0 push_entity_dir( Entity * e, f32 angle, f32 speed )
{
	SDL_FRect dir = {0,0,0,0};
	f32 temp_angle = atan2(0,0);
	dir.x =  cos( temp_angle ) * speed ;
	dir.y =  sin( temp_angle ) * speed ;
	f32 len = sqrt( dir.x *dir.x + dir.y * dir.y);
	dir.x =  cos( angle ) * len ;
	dir.y =  sin( angle ) * len ;
 	len = sqrt( dir.x *dir.x + dir.y * dir.y);
	dir.x = (( dir.x / len ) * speed ) ;
	dir.y = (( dir.y / len ) * speed ) ;
	add_rects( &e->velocity, &dir );
	return;
}


Entity * init_entity( i32 id, i32 type, i32 sprite_id, bool active, bool solid, bool object, i32 x, i32 y, i32 w, i32 h, f32 weight, f32 friction )
{
	Entity * e = calloc( 1, sizeof( Entity ) );
	e->id = id;
	e->type = type;
	e->sprite_id = sprite_id;
	e->active = active;
	e->object = object;
	e->solid = solid;
	init_rect( &e->pos, x, y, w, h );
	init_rect( &e->velocity, 0, 0, 0, 0 );
	init_rect( &e->momentum, 0, 0, 0, 0 );
	e->mass = weight;
	e->max_speed = 200;
	e->friction = friction;
	init_rect( &e->hitbox, e->pos.x + e->pos.w / 4, e->pos.y + e->pos.h / 4, e->pos.w - e->pos.w /3, e->pos.h - e->pos.h /3 );
	e->state = 0;
	return e;
}


u0 entity_transpher_momentum( Entity * e0, Entity * e1, f32 rest, f32 knockback )
{

	SDL_FPoint p0 = { e0->hitbox.x + e0->hitbox.w / 2, e0->hitbox.y + e0->hitbox.h / 2 };
	SDL_FPoint p1 = { e1->hitbox.x + e1->hitbox.w / 2, e1->hitbox.y + e1->hitbox.h / 2 };

	f64 dx = p1.x - p0.x;
	f64 dy = p1.y - p0.y;
	f64 dist = sqrt( dx * dx + dy * dy );

	f64 nx = ( dist > 0.0001 )?(dx/dist): 1;
	f64 ny = ( dist > 0.0001 )?(dy/dist): 1;
	
	f64 rvx = e1->velocity.x - e0->velocity.x;
	f64 rvy = e1->velocity.y - e0->velocity.y;

	f64 velocity_along_normal = rvx * nx + rvy * ny;

	if( velocity_along_normal > 0)
		return;

	f64 imulse_mag = -( 1.0 + rest ) * velocity_along_normal * knockback;
	imulse_mag /= (1.0 / e0->mass )	 + ( 1.0 / e1->mass );
	
	f64 imulse_x = imulse_mag * nx;
	f64 imulse_y = imulse_mag * ny;

	e0->velocity.x -= imulse_x/ e0->mass;
	e0->velocity.y -= imulse_y/ e0->mass;

	e1->velocity.x += imulse_x/ e1->mass;
	e1->velocity.y += imulse_y/ e1->mass;

	return;
}


u0 entity_collision( Entity * e, SDL_FRect * object )
{
	if( is_touching( &e->hitbox, object )  )
	{
		f64 overlap_left   = (e->hitbox.x + e->hitbox.w) - object->x;         // Box hit left side of wall
		f64 overlap_right  = (object->x + object->w) - e->hitbox.x;         // Box hit right side of wall
		f64 overlap_top    = (e->hitbox.y + e->hitbox.h) - object->y;         // Box hit top side of wall
		f64 overlap_bottom = (object->y + object->h) - e->hitbox.y;         // Box hit bottom side of wall
		f64 min_x = (overlap_left < overlap_right) ? -overlap_left : overlap_right;
		f64 min_y = (overlap_top < overlap_bottom) ? -overlap_top : overlap_bottom;
		i32 add = 1;
		if( fabs( min_x ) < fabs( min_y ) )
		{
			if( min_x < 0 ) add *= -1;
			e->pos.x += min_x + add;
			e->velocity.x = 0;
			e->momentum.x =0;
		}
		else
		{
			if( min_y < 0 ) add *= -1;
			e->pos.y += min_y + add;
			e->velocity.y = 0;
			e->momentum.y =0;
		}
	}
	return;
}

u0 update_entity( Entity * e, f32 delta_time )
{	
	
	e->velocity.x += e->momentum.x * delta_time;
	e->velocity.y += e->momentum.y * delta_time;
	
	f64 speed = sqrt( e->velocity.x * e->velocity.x + e->velocity.y * e->velocity.y );
	if( speed > 0.0 )
	{
		f64 speed_drop = e->friction * delta_time;
		if( speed_drop >= speed )
		{
			e->velocity.x = 0;
			e->velocity.y = 0;
			speed = 0.0;
		}
		else
		{
			f64 scale = ( speed - speed_drop ) / speed;
			e->velocity.x *= scale;
			e->velocity.y *= scale;
			speed -= speed_drop;
		}
	}

	if( e->max_speed > 0 && speed > e->max_speed )
	{
		f64 clamp = e->max_speed / speed;
		e->velocity.x *= clamp;
		e->velocity.y *= clamp;
	}

	e->pos.x += e->velocity.x *delta_time;
	e->pos.y += e->velocity.y *delta_time;
	
	e->momentum.x = 0;
	e->momentum.y = 0;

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
