#include <gb/gb.h>
#include <gb/cgb.h>
#include "tiles.h"
#include "maps.h"
#include "player.h"

void main(void) {
    DISPLAY_OFF;

    load_tiles();
    set_bkg_tiles(0, 0, MAP_W, MAP_H, level_map);

    SHOW_BKG;

    player_init();

    SHOW_SPRITES;

    DISPLAY_ON;

    while(1) {
        player_update();
        wait_vbl_done();
    }
}
