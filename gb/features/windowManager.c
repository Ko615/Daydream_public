#include "common.h"


void drawWindow(const uint8_t Startx, const uint8_t Starty, const uint8_t Endx, const uint8_t Endy) {

    uint8_t palette = ((currentScreen == SESSION || currentScreen == MENU) && !isVotingStarted) ? 5 : 6;

    fillPalette(Startx, Starty, Endx, Endy, palette);


    set_bkg_tile_xy(Startx, Starty, 239);
    set_bkg_tile_xy(Endx, Starty, 240);
    set_bkg_tile_xy(Endx, Endy, 241);
    set_bkg_tile_xy(Startx, Endy, 242);


    for (uint8_t x = Startx + 1; x < Endx; x++) {
        set_bkg_tile_xy(x, Starty, 243);
        set_bkg_tile_xy(x, Endy, 244);
    }


    for (uint8_t y = Starty + 1; y < Endy; y++) {
        set_bkg_tile_xy(Startx, y, 245);
        set_bkg_tile_xy(Endx, y, 246);
    }


    clearWindowArea(Startx + 1, Starty + 1, Endx - 1, Endy - 1);
}


void drawLongMsgWindow() {
    setup_tile();
    drawWindow(0, 3, 19, 16);
}


void drawtalkWindow() {

    uint8_t palette = (currentScreen == SESSION && !isVotingStarted) ? 5 : 6;

    fillPalette(0, 8, 7, 10, palette);
    fillPalette(0, 10, 19, 16, palette);


    set_bkg_tile_xy(0, 8, 239);
    set_bkg_tile_xy(7, 8, 240);
    set_bkg_tile_xy(19, 10, 240);
    set_bkg_tile_xy(19, 16, 241);
    set_bkg_tile_xy(0, 16, 242);


    for (uint8_t x = 1; x < 7; x++) {
        set_bkg_tile_xy(x, 8, 243);
        set_bkg_tile_xy(x, 9, 0);
        set_bkg_tile_xy(x, 10, 243);
    }


    for (uint8_t x = 8; x < 19; x++) {
        set_bkg_tile_xy(x, 10, 243);
    }


    for (uint8_t x = 1; x < 19; x++) {
        set_bkg_tile_xy(x, 16, 244);
    }


    for (uint8_t y = 11; y < 16; y++) {
        set_bkg_tile_xy(0, y, 245);
        set_bkg_tile_xy(19, y, 246);
    }
    set_bkg_tile_xy(0, 9, 245);
    set_bkg_tile_xy(7, 9, 246);


    set_bkg_tile_xy(0, 10, 247);
    set_bkg_tile_xy(7, 10, 248);


    clearWindowArea(1, 11, 18, 14);
}
