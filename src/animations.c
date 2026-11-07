#include "include/animations.h"

u0 start_animation( Animation * animation, const bool animating, const f32 ms_per_frame )
{
	animation->animating = animating;
	animation->accumulator = 0;
	animation->ms_per_frame = ms_per_frame;
	animation->frame_count = 0;
	return;
}

bool update_animation( Animation * animation, const f64 delta_time )
{
	animation->accumulator += delta_time;
	if( animation->accumulator + delta_time > animation->ms_per_frame )
	{
		animation->accumulator -= animation->ms_per_frame + delta_time;
		animation->frame_count++;
		return true;
	}
	return false;
}

u0 end_animation( Animation * animation )
{
	animation->animating = false;
	return;
}
