#ifndef TEXT_H
#define TEXT_H

#include <SDL3/SDL.h>
//#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "sys/global.h"
#include "colors.h"

#define PARAGRAPH_FONT_SIZE 16.0f


typedef struct
{
	TTF_Font * paragraph;
}Fonts;


typedef struct
{
	SDL_Texture * font_texture;
	u32 color;
}Text;

u0 init_ttf( Fonts * fonts );
u0 quit_ttf( Fonts * fonts );

//u0 init_text( Text * text, f32 font_size, char * message, u32 color,  SDL_Renderer * renderer )
u0 free_text( Text * text );
u0 init_text( Text * text, char * message, u32 color, TTF_Font * font, SDL_Renderer * renderer );
u0 render_message( Text * text, f32 x, f32 y, SDL_Renderer * renderer, SDL_Texture * target );

#endif
