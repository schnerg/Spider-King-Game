#include "include/main.h"


i32 main( i32 argc, char * argv[] )
{
	State state;
	init( &state );

	while( !state.done )
	{
		events( &state );
		render( &state );
	}
	quit( &state );
	return 0;
}
