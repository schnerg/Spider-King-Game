#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#define ROOM_TRANSITION_FRAMES 60

#include "sys/global.h"

typedef struct
{
	f32 ms_per_frame;
	f64 accumulator;
	i32 frame_count;
	
	f32 start_val;
	f32 end_val;
	f32 current_val;
	
	bool animating;
}Animation;

u0 start_animation( Animation * animation, const bool animating, const f32 ms_per_frame );
bool update_animation( Animation * animation, const f64 delta_time );
u0 end_animation( Animation * animation );

#endif

