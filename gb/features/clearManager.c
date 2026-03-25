#include "common.h"


void clsBLK(){

    blinkAnimEnabled = false;
    blinkAnimState = 0;
    blinkWaitCounter = 0;
    blinkWaitTarget = 0;
    blinkAnimCounter = 0;

    move_sprite(3, 0, 0);
    clearWindowArea(0, 1, 19, 16);
    hideTextSprites();
    move_sprite(arrow.ID, 0, 0);
    move_sprite(SESSION_SPRITE_ID, 0, 0);
    endTextX = 0;
    endTextY = 0;
    fillPalette(0,1,19,16,0);
    move_sprite(9, 0, 0);


    isDakutenResetSuppressed = false;
    preservedHeaderSprCount = 0;
    lastSprAddr_text = 0;
}


void clearWindowArea(uint8_t startX, uint8_t startY, uint8_t endX, uint8_t endY) {
    for (uint8_t y = startY; y <= endY; y++) {
        for (uint8_t x = startX; x <= endX; x++) {
            set_bkg_tile_xy(x, y, 0);
        }
    }
}


void hideTextSprites() {

    for (uint8_t i =TXTSPRFRM ; i < 40; i++) {
        move_sprite(i, 0, 0);
    }
}


void hideKANA(){
    for (uint8_t j = 0; j < 2; j++) {
        for (uint8_t i = 0; i < 3; i++) {
            set_bkg_tile_xy(14 + i, 8 + j, 0x00);
        }
    }
}


void clearSpriteArea(uint8_t areaX, uint8_t areaY, uint8_t areaWidth, uint8_t areaHeight) {

    uint8_t endTileX = areaX + areaWidth - 1;
    uint8_t endTileY = areaY + areaHeight - 1;
    uint8_t leftBound  = (areaX * 8) + 8;
    uint8_t rightBound = (endTileX * 8) + 15;

    uint8_t topBound   = (areaY * 8) + 14;
    uint8_t bottomBound= (endTileY * 8) + 21;




    for (uint8_t i = TXTSPRFRM; i < 40; i++) {
        uint8_t spriteX = shadow_OAM[i].x;
        uint8_t spriteY = shadow_OAM[i].y;

        if ((spriteX >= leftBound) && (spriteX <= rightBound) &&
            (spriteY >= topBound)  && (spriteY <= bottomBound)) {
            move_sprite(i, 0, 0);
        }
    }
}


void clearScreenArea(uint8_t startX, uint8_t startY, uint8_t endX, uint8_t endY, uint8_t palette) {

    clearWindowArea(startX, startY, endX, endY);


    uint8_t areaWidth = endX - startX + 1;
    uint8_t areaHeight = endY - startY + 1;
    clearSpriteArea(startX, startY, areaWidth, areaHeight);


    if (palette != 255) {
        uint8_t original_vbk = VBK_REG;
        VBK_REG = 1;
        for (uint8_t y = startY; y <= endY; y++) {
            for (uint8_t x = startX; x <= endX; x++) {
                set_bkg_tile_xy(x, y, palette);
            }
        }
        VBK_REG = original_vbk;
    }
}
