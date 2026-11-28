#include "include/update.h"


u0 update( State * state )
{
	update_lighting( &state->lightmap, state->renderer );
	update_pause( &state->ui );
	if( state->ui.paused )	
		return;

	update_dungeon( &state->dungeon );
	update_hud( &state->ui, state->dungeon.current_room_index );
	
	return;
}
