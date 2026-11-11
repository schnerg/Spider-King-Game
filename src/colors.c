#include "include/colors.h"



SDL_Color hex_to_SDL_Color( u32 color )
{
	return (SDL_Color){ (u8)(color>>24), (u8)(color>>16), (u8)(color>>8), (u8)(color) };
}


u32 rgba_to_hex( u8 red, u8 green, u8 blue, u8 alpha )
{
	u32 color = ((u32) red << 24 ) | ((u32) green << 16 ) | ((u32) blue << 8 ) | ((u32) alpha );
	return color;
}


u0 SDL_SetRenderDrawColorHex( SDL_Renderer * renderer, u32 color )
{
	SDL_SetRenderDrawColor( renderer, (u8)(color >> 24 ), (u8)(color >> 16 ), (u8)(color >> 8), (u8)(color) );
	return;
}
