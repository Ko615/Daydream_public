#include "common.h"


void drawKeyboardMap(uint8_t x, uint8_t y, uint8_t width, uint8_t height, uint8_t offset, const unsigned char* map, uint8_t language) {
    for (uint8_t j = 0; j < height; j++) {
        for (uint8_t i = 0; i < width; i++) {
            uint8_t tile = map[j * width + i];

            if (tile) {

                if (j == language && i > 11) {
                    set_bkg_tile_xy(x + i, y + j, 0x00);
                } else if(i > 11){
                    set_bkg_tile_xy(x + i, y + j, tile);
                } else {
                    set_bkg_tile_xy(x + i, y + j, tile + offset);
                }


                VBK_REG = 1;

                set_bkg_tile_xy(x + i, y + j, BKG_ATTR_BANK1 | 1);
                VBK_REG = 0;
            }
        }
    }
}


void drawKeyboardSegment(uint8_t language) {
    setup_tile();
    wait_vbl_done();


    drawWindow(0, 6, 19, 16);
    isOnKeyBoard = false;
    uint8_t offset = 0;
    const unsigned char* map = NULL;
    bool needDakuTen = false;

    switch (language) {
        case HIRAGANA:
            map = gl_keyboard_kana;
            offset = 0;
            needDakuTen = true;
            break;
        case KATAKANA:
            map = gl_keyboard_kana;
            offset = KATAKANA_OFFSET;
            needDakuTen = true;
            break;
        case ALPHABET:
            map = gl_keyboarABC;
            offset = 0;
            break;
        case NUMERIC:
            map = gl_keyboard;
            offset = 0;
            break;
    }

    if (map) {
        drawKeyboardMap(2, 8, 16, 7, offset, map, language);
    }
    if (needDakuTen) {
        dakuTenSetup();
    }
    if(!checkKeyBoardPhase){
        hideKANA();
    }

    if(setLang == 1){
        set_bkg_tiles(14, 13, 4, 2, gl_keyboard_entr);
        if (_cpu == CGB_TYPE) {
            static const unsigned char entr_attr[8] = {
                BKG_ATTR_BANK1|1, BKG_ATTR_BANK1|1, BKG_ATTR_BANK1|1, BKG_ATTR_BANK1|1,
                BKG_ATTR_BANK1|1, BKG_ATTR_BANK1|1, BKG_ATTR_BANK1|1, BKG_ATTR_BANK1|1
            };
            VBK_REG = 1;
            set_bkg_tiles(14, 13, 4, 2, entr_attr);
            VBK_REG = 0;
        }
    }
    isOnKeyBoard = true;
}


void drawKeyBoard(uint8_t language){
    clearWindowArea(1, 7, 18, 15);


    keyboard_language = language;
    drawKeyboardSegment(keyboard_language);




    arrow.row = 0;
    arrow.col = 0;
    move_sprite(arrow.ID, KEYSTX, KEYSTY);
    waitpadup();
}


void keyBoardToESP(unsigned char* input){
    if(currentScreen==SELECTEDSSID){

        clearScreenArea(1, 5, 18, 5, 255);

        startBallAnimation();

        sendConnectingInfo(input);
        isOnKeyBoard=false;
        isKeyInputBanned=true;

        currentScreen = VERIFYINGSSID;

    }else if(currentScreen==PLAYER_NAME_INPUT){

        strcpy(playerName, input);
        clearScreenArea(1, 5, 18, 5, 255);


        startBallAnimation();

        isOnKeyBoard=false;
        isKeyInputBanned=true;

        currentScreen = VERIFYING_USERNAME;


        callAPIFromESP(input, "NAME");

    }else if(currentScreen == SESSION || currentScreen == SESSION_TALK){
        if (isVotingStarted) {
            isKeyInputBanned = true;


            uint8_t inputLen = strlen((const char*)input);
            uint8_t copyLen = (inputLen < sizeof(debateInput)) ? inputLen : (sizeof(debateInput) - 1);
            for (uint8_t i = 0; i < copyLen; i++) {
                debateInput[i] = input[i];
            }
            debateInput[copyLen] = '\0';
            isDebateInputDisplayed = false;

            if (currentScreen == SESSION_TALK) {
                clearScreenArea(1, 5, 18, 5, 255);
                isKeyInputBanned = false;
                fadeOut(4, 0);
                fadeIn(4, 0);
                switchScreen(SESSION);
            }


        } else {

            if(currentScreen == SESSION){


                isKeyInputBanned=true;
            } else if(currentScreen == SESSION_TALK){

                isKeyInputBanned=true;
                clearScreenArea(1, 5, 18, 5, 255);

                startBallAnimation();
                delay(1000);
                isKeyInputBanned = false;

                fadeOut(4, 0);
                fadeIn(4, 0);
                switchScreen(SESSION);
            }


            callAPIFromESP(input, "TALK");
        }

        isOnKeyBoard=false;

    }


    clearKeyboardInput();

}
