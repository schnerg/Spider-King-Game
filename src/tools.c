#include "include/tools.h"


i32 rand_in_range( i32 min, i32 max )
{
	return ( rand() % ( max - min + 1 ) ) + min;
}

f32 random_float( f32 min, f32 max )
{
	return min + ((f32)rand() / (f32)RAND_MAX) * (max - min);
}

