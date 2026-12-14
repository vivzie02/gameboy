#include "player.h"
#include "maps.h"
#include "sprites/Forward.h"
#include "sprites/Left.h"
#include "sprites/Backward.h"

UINT8 px = 50;
UINT8 py = 42;

static INT8 move_dx = 0;
static INT8 move_dy = 0;
static UINT8 current_direction = 0; // 0=down, 1=up, 2=left, 3=right
static UINT8 animation_frame = 0;
static UINT8 move_phase = 1; // 0 = step, 1 = idle, 2 = step2, 3 = step3


void player_init(void) {
    SPRITES_8x16;
    // Load all direction tiles
    set_sprite_data(0, 6, Forward_tiles);
    set_sprite_data(6, 10, Backward_tiles);
    set_sprite_data(16, 6, Left_tiles);
    
    set_sprite_palette(0, 1, Forward_palettes);
    set_sprite_palette(1, 1, Backward_palettes);
    set_sprite_palette(2, 1, Left_palettes);

    move_metasprite_ex(Forward_metasprites[0], 0, 0, 0, px, py);
    SHOW_SPRITES;
}

UINT8 check_collision(UINT8 x, UINT8 y) {
    UINT8 tile_x = x >> 3;
    UINT8 tile_y = y >> 3;
    UINT8 tile = level_map[tile_y * MAP_W + tile_x];
    return is_solid(tile);
}

void player_update(void) {
    UINT8 keys = joypad();
    INT8 dx = 0, dy = 0;

    if (keys & J_LEFT) {
        dx = -16;
        current_direction = 2;
    }
    else if (keys & J_RIGHT) {
        dx = 16;
        current_direction = 3;
    }
    else if (keys & J_UP) {
        dx = 0; 
        dy = -16;
        current_direction = 1;
    }
    else if (keys & J_DOWN) {
        dx = 0;
        dy = 16;
        current_direction = 0;
    }
    
    // Move if possible
    if (dx != 0 || dy != 0) {
        UINT8 can_move = 1;
        
        if (dx != 0 && check_collision(px + dx, py)) can_move = 0;
        if (dy != 0 && check_collision(px, py + dy)) can_move = 0;
        
        if (can_move) {
            px += dx;
            py += dy;
            move_phase = 1; // Start animation
        }
    }
    
    // Update sprite based on direction and animation
    const metasprite_t* const* metasprites;
    
    switch(current_direction) {
        case 0: // Down
            metasprites = Forward_metasprites;

            // Draw the sprite
            move_metasprite_ex(metasprites[animation_frame], 0, 0, 0, px, py);
            break;
            
        case 1: // Up - You need to add Backward sprites!
            // For now, just use Forward as placeholder
            metasprites = Backward_metasprites;

            // Draw the sprite
            move_metasprite_ex(metasprites[animation_frame], 0, 0, 0, px, py);
            break;
            
        case 2: // Left
            metasprites = Left_metasprites;

            // Draw the sprite
            move_metasprite_ex(metasprites[animation_frame], 0, 0, 0, px, py);
            break;
            
        case 3: // Right
            metasprites = Left_metasprites;

            // Draw the sprite
            move_metasprite_ex(metasprites[animation_frame], 0, 0, S_FLIPX, px, py);
            break;
    }
}