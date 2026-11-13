#ifndef INVENTORY_H
#define INVENTORY_H

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "textures.h"
#include "ui.h"
#include "colors.h"

#define INVENTORY_WIDTH 8
#define INVENTORY_HEIGHT 5
#define INVENTORY_SIZE INVENTORY_WIDTH * INVENTORY_HEIGHT

typedef struct
{
	i32 type;
	i32 count;
	i32 capacity;
}Inventory_item;

typedef struct
{
	Inventory_item items[INVENTORY_SIZE];
	i32 count;
}Inventory;

u0 init_inventory( Inventory * inv );
u0 update_inventory( Inventory * inv, Textures * textures, UI * ui );
u0 render_inventory( UI * ui );

#endif
