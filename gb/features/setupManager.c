#include "common.h"


void debugSE(){
    NR10_REG = 0x15;
    NR11_REG = 0x80;
    NR12_REG = 0x94;
    NR13_REG = 0x67;
    NR14_REG = 0x86;
}


void characterDisplaySE(){
    NR21_REG = 0x81;
    NR22_REG = 0x91;
    NR23_REG = 0xCC;
    NR24_REG = 0xC6;
}


void setup_palettes() {
    set_bkg_palette(0, 7, fade_step_0);
    set_sprite_palette(0, 7, fade_step_0);
}


void setup_tile(){
    if (_cpu == CGB_TYPE) VBK_REG = 1;
    gb_decompress_bkg_data(0, tile_default_compressed);
    if (_cpu == CGB_TYPE) VBK_REG = 0;
}

void setup_interrupts() {
    disable_interrupts();
    add_VBL(vbl_interrupt_handler);

    set_interrupts(VBL_IFLAG | LCD_IFLAG);
    enable_interrupts();
}

void setup_tile_static(){

    getDataFromESP(1, DATA_TYPE_TILE);
    set_sprite_data(0,27,data_loaded);
    set_bkg_data(249, 1, &data_loaded[4 * 16]);
    set_bkg_data(250, 1, &data_loaded[6 * 16]);
    set_bkg_data(239, 10, data_loaded + (20 * BYTES_PER_TILE));


    set_sprite_tile(TYPEADLS,13);
    set_sprite_tile(2, 2);
    set_sprite_tile(3, 3);
    set_sprite_tile(arrow.ID, 4);
    set_sprite_tile(5, 5);
    set_sprite_tile(BALL_ANIM_SPRITE_ID, 14);


    set_sprite_prop(WIFI_SPRITE_ID, 1);
    set_sprite_prop(2, 1);
    set_sprite_prop(BALL_ANIM_SPRITE_ID, 1);
    set_sprite_prop(SESSION_SPRITE_ID, 1);
    set_sprite_prop(TYPEADLS, 3);


    set_sprite_tile(SESSION_SPRITE_ID, SESSION_SPRITE_TILE);
    set_sprite_data(SESSION_SPRITE_TILE, 1, &data_loaded[30 * 16]);


    if (_cpu == CGB_TYPE) VBK_REG = 1;
    get_bkg_data(33,26,text_loaded);
    if (_cpu == CGB_TYPE) VBK_REG = 0;
    set_sprite_data(32,26,text_loaded);

    move_sprite(TYPEADLS,blinker.x,blinker.y);
    move_sprite(BALL_ANIM_SPRITE_ID, 0, 0);
}


void fillPalette(uint8_t startX, uint8_t startY, uint8_t endX, uint8_t endY, uint8_t palette) {
    if (_cpu == CGB_TYPE) {

        VBK_REG = 1;
        for (uint8_t y = startY; y <= endY; y++) {
            for (uint8_t x = startX; x <= endX; x++) {
                set_bkg_tile_xy(x, y, palette);
                set_sprite_prop(arrow.ID, palette);

                set_sprite_prop(3, palette);
                set_sprite_prop(5, palette);
            }
        }
        VBK_REG = 0;
    }
}



void dakuTenSetup(){
    set_bkg_tile_xy(11,11,0x5F);
    set_bkg_tile_xy(12,11,0x60);
    set_bkg_tile_xy(12,12,0xD2);
    set_bkg_tile_xy(11,14,215);
    set_bkg_tile_xy(12,14,216);


    if (_cpu == CGB_TYPE) {
        VBK_REG = 1;
        set_bkg_tile_xy(11,11,BKG_ATTR_BANK1 | 1);
        set_bkg_tile_xy(12,11,BKG_ATTR_BANK1 | 1);
        set_bkg_tile_xy(12,12,BKG_ATTR_BANK1 | 1);
        set_bkg_tile_xy(11,14,BKG_ATTR_BANK1 | 1);
        set_bkg_tile_xy(12,14,BKG_ATTR_BANK1 | 1);
        VBK_REG = 0;
    }
}
