#include "include/update.h"


u0 update( State * state )
{
	update_pause( &state->ui );
	if( state->ui.paused )
		return;
	if( state->ui.checking_inventory )	
	{
		update_inventory( &state->inventory, &state->textures, &state->ui );
		return;
	}
	update_lighting( &state->lightmap, state->renderer );
	update_dungeon( &state->dungeon, &state->lightmap, state->renderer );
	update_hud( &state->ui, state->dungeon.current_room_index );
	
	return;
}
