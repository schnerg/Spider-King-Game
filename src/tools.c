#include "include/tools.h"


i32 rand_in_range( i32 min, i32 max )
{
	return ( rand() % ( max - min + 1 ) ) + min;
}


