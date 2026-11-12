#include "include/entity.h"


u0 init_entity( Entity * e, i32 id, i32 type, i32 sprite_id, bool active, bool solid, bool object, i32 x, i32 y, i32 w, i32 h )
{
	e->id = id;
	e->type = type;
	e->sprite_id = sprite_id;
	e->active = active;
	e->object = object;
	e->solid = solid;
	init_rect( &e->pos, x, y, w, h );
	init_rect( &e->hitbox, x, y, w, h );
	e->state = 0;
	return;
}

u0 update_entity( Entity * e )
{
	init_rect( &e->hitbox, e->pos.x, e->pos.y, e->pos.w, e->pos.h );
	return;
}


u0 render_entity( SDL_Renderer * renderer, Entity * e, Textures * textures )
{
	set_src_rect( &textures->src, e->sprite_id );
	SDL_RenderTexture( renderer, textures->sprites, &textures->src, &e->pos );
	return;
}
