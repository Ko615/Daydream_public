#include "common.h"


void commentSelect(){
    currentSelection = 0;
    clsBLK();
    setup_tile();

    drawHeader(uitexts(5), 0, TILE_MODE_STATIC);

    updateArrowPosition(16, 40);

    drawWindow(0,2,19,5);
    drawWindow(0,6,19,9);
    drawWindow(0,10,19,13);
    drawWindow(0,14,19,16);

    isDakutenResetSuppressed = true;
    sprADDR = 0;


    drawTextJP(2,3,getRowPtr(2), 1, TILE_MODE_STATIC);
    drawTextJP(2,7,getRowPtr(3), 1, TILE_MODE_STATIC);
    drawTextJP(2,11,getRowPtr(4), 1, TILE_MODE_STATIC);
    drawTextJP(2,15,uitexts(29), 1, TILE_MODE_STATIC);
    isDakutenResetSuppressed = false;

}
