#ifndef MATH_H
#define MATH_H

#include "sys/global.h"

typedef struct
{
	f32 x, y;
	f32 angle;
}Vertex;

typedef struct
{
	Vertex a, b;
}Point;

#endif
