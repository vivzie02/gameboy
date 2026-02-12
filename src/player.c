#include "player.h"
#include "maps.h"
#include "sprites/Forward.h"
#include "sprites/Left.h"
#include "sprites/Right.h"

UINT8 px = 50;
UINT8 py = 42;

static INT8 move_dx = 0;
static INT8 move_dy = 0;
static UINT8 move_phase = 0;   // 0 = idle, 1 = step1, 2 = step2
static UINT8 move_delay = 0;
UINT8 animation_frame = 0; // Placeholder for animation frame logic
static UINT8 current_direction = 0; // 0=down, 1=up, 2=left, 3=right


void player_init(void) {
    SPRITES_8x16;
    // Load all direction tiles
    set_sprite_data(0, 8, Forward_tiles);
    // set_sprite_data(6, 6, Backward_tiles);
    set_sprite_data(8, 8, Left_tiles);
    set_sprite_data(16, 8, Right_tiles);
    
    set_sprite_palette(0, 1, Forward_palettes);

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
    
    // Handle walking animation phase
    if (move_phase > 0) {
        move_phase++;
        
        // Cycle through animation frames: 1,2,1,0
        if (move_phase == 1) animation_frame = 1;
        else if (move_phase == 2) animation_frame = 2;
        else if (move_phase == 3) animation_frame = 1;
        else if (move_phase >= 4) {
            move_phase = 0;
            animation_frame = 0; // Back to idle
        }
    }
    
    // Handle input (only if not already moving)
    if (move_phase == 0) {
        if (keys & J_LEFT) {
            dx = -16;
            current_direction = 2;
        }
        else if (keys & J_RIGHT) {
            dx = 16;
            current_direction = 3;
        }
        else if (keys & J_UP) {
            dx = 0;  // Change to vertical movement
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
    }
    
    // Update sprite based on direction and animation
    const metasprite_t* const* metasprites;
    UINT8 sprite_offset = 0;
    UINT8 frame_to_show = animation_frame;
    
    // For directions with only 2 animation frames, mod appropriately
    switch(current_direction) {
        case 0: // Down
            metasprites = Forward_metasprites;
            sprite_offset = 0;
            // Forward has 3 frames (0,1,2)
            if (frame_to_show > 2) frame_to_show = 0;
            break;
            
        case 1: // Up - You need to add Backward sprites!
            // For now, just use Forward as placeholder
            metasprites = Forward_metasprites;
            sprite_offset = 0;
            if (frame_to_show > 2) frame_to_show = 0;
            break;
            
        case 2: // Left
            metasprites = Left_metasprites;
            sprite_offset = 4;  // Start after Forward tiles
            // Left has 2 frames (0,1)
            if (frame_to_show > 1) frame_to_show = 1;
            break;
            
        case 3: // Right
            metasprites = Right_metasprites;
            sprite_offset = 8;  // Start after Left tiles
            // Right has 2 frames (0,1)
            if (frame_to_show > 1) frame_to_show = 1;
            break;
    }
    
    // Draw the sprite
    move_metasprite_ex(metasprites[frame_to_show], 0, 0, 0, px, py);
}