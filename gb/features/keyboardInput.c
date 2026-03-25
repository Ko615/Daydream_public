#include "common.h"


typedef struct {
    uint8_t max_chars;
    uint8_t chars_per_line;
    uint8_t start_x;
    uint8_t start_y;
} ScreenConfig;


static const ScreenConfig* getScreenConfig(void) {
    static const ScreenConfig configs[] = {
        [PLAYER_NAME_INPUT] = {6, 6, 1, 4},
        [VOTE_NAME_INPUT] = {3, 3, 1, 4},
        [SESSION_TALK] = {54, 18, 1, 2},
        [SELECTEDSSID] = {26, 13, 6, 3}
    };


    if (currentScreen < sizeof(configs) / sizeof(configs[0])) {
        return &configs[currentScreen];
    }


    static const ScreenConfig default_config = {26, 13, 6, 3};
    return &default_config;
}



static const uint8_t kana_ranges[][3] = {
    {109, 113, 1},
    {114, 118, 1},
    {119, 120, 1},
    {122, 124, 1},
    {130, 134, 3},
    {164, 168, 1},
    {169, 173, 1},
    {174, 175, 1},
    {177, 179, 1},
    {185, 189, 3},
};

static bool charInKanaRange(uint8_t c, uint8_t flag) {
    uint8_t i;
    for (i = 0; i < 10; i++) {
        if (c >= kana_ranges[i][0] && c <= kana_ranges[i][1] && (kana_ranges[i][2] & flag)) {
            return true;
        }
    }
    return false;
}

static bool canAddDakuten(uint8_t prevChar) {
    return charInKanaRange(prevChar, 1);
}

static bool canAddHandakuten(uint8_t prevChar) {
    return charInKanaRange(prevChar, 2);
}


static void getDisplayCoordinates(uint8_t idx, uint8_t *displayX, uint8_t *displayY) {
    const ScreenConfig* cfg = getScreenConfig();
    *displayX = cfg->start_x + idx % cfg->chars_per_line;
    *displayY = cfg->start_y + idx / cfg->chars_per_line;
}


static void drawKeyboardInputChar(uint8_t x, uint8_t y, uint8_t code) {
    uint8_t drawCode = code;
    if (drawCode == 215) drawCode = 11;
    if (drawCode == 216) drawCode = 10;
    set_bkg_tile_xy(x, y, drawCode);
    if (_cpu == CGB_TYPE) {
        VBK_REG = 1;
        set_bkg_tile_xy(x, y, 3 | BKG_ATTR_BANK1);
        VBK_REG = 0;
    }
}


static void redrawKeyboardInputBuffer(void) {
    const ScreenConfig* cfg = getScreenConfig();


    for (uint8_t i = 0; i < cfg->max_chars; i++) {
        uint8_t x, y;
        getDisplayCoordinates(i, &x, &y);
        set_bkg_tile_xy(x, y, 0);
    }


    for (uint8_t i = TXTSPRFRM; i < TXTSPRTO; i++) {
        move_sprite(i, 0, 0);
    }
    sprADDR = 0;
    lastSprAddr_keyboard = 0;

    uint8_t src = 0;
    uint8_t disp = 0;
    while (src < keyIdx && disp < cfg->max_chars) {
        uint8_t ch = keyboardInput[src];
        if (ch == 254 || ch == 255) {
            src++;
            continue;
        }

        uint8_t x, y;
        getDisplayCoordinates(disp, &x, &y);
        drawKeyboardInputChar(x, y, ch);


        if ((src + 1) < keyIdx && (keyboardInput[src + 1] == 254 || keyboardInput[src + 1] == 255)) {
            uint8_t modifier = keyboardInput[src + 1];
            sprADDR = lastSprAddr_keyboard;
            drawTextMod(x * 8, y * 8, modifier, 3);
            lastSprAddr_keyboard = sprADDR;
            src++;
        }

        src++;
        disp++;
    }
    displayIdx = disp;
}


 void handleCharacterInput(void) {
    unsigned char inputChar = getText(arrow.row, arrow.col, KEYWDTH, keyboard_language);
    if (arrow.row == 12) {
        switch (arrow.col) {
            case 0:keyboard_language = HIRAGANA; break;
            case 1:keyboard_language = KATAKANA; break;
            case 2:keyboard_language = ALPHABET; break;
            case 3:keyboard_language = NUMERIC; break;
            case 5: {

                const ScreenConfig* cfg = getScreenConfig();
                if (displayIdx >= cfg->max_chars || keyIdx >= sizeof(keyboardInput) - 1) {
                    return;
                }

                keyboardInput[keyIdx] = 214;
                keyIdx++;
                displayIdx++;

                uint8_t displayX, displayY;
                getDisplayCoordinates(displayIdx - 1, &displayX, &displayY);
                char singleChar[2] = {214, '\0'};
                drawTextJP(displayX, displayY, singleChar, 3, TILE_MODE_STATIC);

                updateBlinkerPosition();
                return;
            }
            case 6:handleInputConfirmation(); break;
        }

        if(arrow.col < 4) {
            clearWindowArea(1, 7, 18, 15);
            drawKeyboardSegment(keyboard_language);
            move_sprite(arrow.ID, arrow.x, arrow.y);
        }
        return;
    }



    const ScreenConfig* cfg = getScreenConfig();
    if(displayIdx >= cfg->max_chars){
        if ((keyboard_language == HIRAGANA || keyboard_language == KATAKANA) &&
            (inputChar == 0xF5 || inputChar == 0xF6)) {

        } else {
            return;
        }
    }

    if (inputChar != 0) {
        if ((keyboard_language == HIRAGANA || keyboard_language == KATAKANA) &&
            (inputChar == 0xF5 || inputChar == 0xF6)) {

            if (keyIdx > 0) {

                uint8_t targetIdx = keyIdx - 1;

                if(keyboardInput[keyIdx-1]==254 || keyboardInput[keyIdx-1]==255){
                    if (keyIdx < 2) return;
                    targetIdx = keyIdx - 2;
                    keyIdx--;
                }


                uint8_t prevChar = keyboardInput[targetIdx];
                bool canAdd = false;

                if (inputChar == 0xF5) {

                    canAdd = canAddDakuten(prevChar);
                } else if (inputChar == 0xF6) {

                    canAdd = canAddHandakuten(prevChar);
                }


                if (!canAdd) {
                    return;
                }


                uint8_t modifier = (inputChar == 0xF5) ? 254 : 255;
                keyboardInput[keyIdx] = modifier;
                keyIdx++;




                redrawKeyboardInputBuffer();

                return;
            }
        } else {
            keyboardInput[keyIdx] = inputChar;
            keyIdx++;
            displayIdx++;
        }



        uint8_t displayX, displayY;
        getDisplayCoordinates(displayIdx - 1, &displayX, &displayY);




        drawKeyboardInputChar(displayX, displayY, inputChar);


        updateBlinkerPosition();
    }else{
        keyboardInput[keyIdx] = 0;


        uint8_t displayX, displayY;
        getDisplayCoordinates(displayIdx, &displayX, &displayY);


        char blankChar[2] = {' ', '\0'};
        drawTextJP(displayX, displayY, blankChar, 3, TILE_MODE_STATIC);

        updateBlinkerPosition();

    }
}


void updateKeyboardCursor(uint8_t js) {

     int8_t newRow = arrow.row;
     int8_t newCol = arrow.col;


         if (js & J_UP) {
             newCol--;
             while (newCol >= 0 && get_bkg_tile_xy(newRow + 2 ,newCol + 8) == 0){
                 newCol--;
             }

         }
         if (js & J_DOWN) {
             newCol++;
             while (newCol <= KEYHGT && get_bkg_tile_xy(newRow + 2 ,newCol + 8) == 0){
                 newCol++;
             }
         }
         if (js & J_LEFT) {
             newRow--;
             while (newRow >= 0  && get_bkg_tile_xy(newRow +2 ,newCol + 8) == 0){
                 newRow--;
             }
         }
         if (js & J_RIGHT) {
                 newRow++;
             while (newRow <= KEYWDTH + 2  && get_bkg_tile_xy(newRow + 2 ,newCol + 8) == 0){
                 newRow++;
             }
         }



     if(newCol >= 0 && newCol <= KEYHGT && newRow >= 0 && newRow <= KEYWDTH + 2 ) {
         arrow.row = newRow;
         arrow.col = newCol;
     }


     arrow.y = KEYSTY + 8 * arrow.col;
     arrow.x = KEYSTX + 8 * arrow.row;

     move_sprite(arrow.ID, arrow.x, arrow.y);
 }


static void exitKeyboard(enum ScreenState target, bool withFade) {
    isOnKeyBoard = false;
    blinker.x = 0;
    blinker.y = 0;
    move_sprite(TYPEADLS, 0, 0);
    if (withFade) {
        fadeOut(4, 0);
        fadeIn(4, 0);
    }
    switchScreen(target);
}


void handleBackspaceOrCancel(void) {
    debugSE();

    if (keyIdx == 0) {
        if (currentScreen == SELECTEDSSID) {
            exitKeyboard(SSID_LIST, false);
        } else if (currentScreen == SESSION_TALK && !isVotingStarted) {
            exitKeyboard(SESSION, true);
        }
    } else {


        uint8_t charsToDelete = 1;
        uint8_t deleteStartIdx = keyIdx - 1;
        bool isDakutenDelete = false;


        if (keyIdx > 0) {
            uint8_t lastChar = keyboardInput[keyIdx - 1];
            if (lastChar == 254 || lastChar == 255) {

                if (keyIdx > 1) {
                    charsToDelete = 2;
                    deleteStartIdx = keyIdx - 2;
                    isDakutenDelete = true;
                }
            }
        }

        keyIdx = deleteStartIdx;



        if (isDakutenDelete || charsToDelete == 1) {
            displayIdx--;
        }


        for (uint8_t i = 0; i < charsToDelete; i++) {
            if (keyIdx + i < sizeof(keyboardInput)) {
                keyboardInput[keyIdx + i] = '\0';
            }
        }


        redrawKeyboardInputBuffer();



        const ScreenConfig* cfg = getScreenConfig();


        blinker.x = (cfg->start_x + 1 + (displayIdx % cfg->chars_per_line)) * 8;
        blinker.y = (cfg->start_y + (displayIdx / cfg->chars_per_line)) * 8 + 16;


        if(displayIdx >= cfg->max_chars) {
            BlinkerEnabled = false;
            move_sprite(TYPEADLS, 0, 0);
        } else {
            BlinkerEnabled = true;
            move_sprite(TYPEADLS, blinker.x, blinker.y);
        }
        waitpadup();
    }
}


void handleInputConfirmation(void) {
    debugSE();


    bool keepKeyboard = ((currentScreen == PLAYER_NAME_INPUT || currentScreen == SELECTEDSSID) && keyIdx == 0);
    if (!keepKeyboard) {
        blinker.x = 0;
        blinker.y = 0;
        move_sprite(TYPEADLS, blinker.x, blinker.y);
        isOnKeyBoard = false;
    }


    if (currentScreen == SESSION_TALK) {

        timeCounter++;
        for (uint8_t i = 0; i < sizeof(debateInput) && i < keyIdx; i++) {
            debateInput[i] = keyboardInput[i];
        }

        if (keyIdx < sizeof(debateInput)) {
            debateInput[keyIdx] = '\0';
        }

        keyBoardToESP(keyboardInput);

    } else if (currentScreen == VOTE_NAME_INPUT) {

        for (uint8_t i = 0; i < sizeof(votedNameBuf) && i < keyIdx; i++) {
            votedNameBuf[i] = keyboardInput[i];
        }

        if (keyIdx < sizeof(votedNameBuf)) {
            votedNameBuf[keyIdx] = '\0';
        }


        if (strcmp((const char*)votedNameBuf, (const char*)uitexts(12)) == 0 ||
            strcmp((const char*)votedNameBuf, (const char*)uitexts(13)) == 0 ||
            strcmp((const char*)votedNameBuf, (const char*)uitexts(14)) == 0 ||
            strcmp((const char*)votedNameBuf, (const char*)uitexts(15)) == 0 ||
            strcmp((const char*)votedNameBuf, (const char*)uitexts(16)) == 0 ||
            strcmp((const char*)votedNameBuf, (const char*)playerName) == 0) {

            fadeOut(4, 0);
            fadeIn(4, 0);
            voteTimeCounter = timeCounter;
            timeCounter++;
            switchScreen(GREETING);
        } else {

            drawTextJP(1, 5, uitexts(10), 3, TILE_MODE_STATIC);


            isOnKeyBoard = true;
        }
    } else if (currentScreen == PLAYER_NAME_INPUT || currentScreen == SELECTEDSSID) {

        if (keyIdx == 0) {
            drawTextJP(1, 5, uitexts(8), 3, TILE_MODE_STATIC);
        } else {
            keyBoardToESP(keyboardInput);
        }
    } else {

        keyBoardToESP(keyboardInput);
    }
}


void updateBlinkerPosition(void) {
    const ScreenConfig* cfg = getScreenConfig();


    if (blinker.x >= (cfg->start_x + cfg->chars_per_line) * 8) {
        blinker.x = (cfg->start_x + 1) * 8;
        blinker.y += 8;
    } else {
        blinker.x += 8;
    }


    if(displayIdx >= cfg->max_chars) {
        BlinkerEnabled = false;
        move_sprite(TYPEADLS, 0, 0);
    } else {
        BlinkerEnabled = true;
        move_sprite(TYPEADLS, blinker.x, blinker.y);
    }
}


void keyBoardOpr(uint8_t js){
    if (!isOnKeyBoard) return;


    if (js & (J_UP | J_DOWN | J_LEFT | J_RIGHT)) {
        updateKeyboardCursor(js);
        delay(100);
    }


    if (js & J_A) {
        debugSE();
        handleCharacterInput();
    }


    if (js & J_B) {
        handleBackspaceOrCancel();
    }


    if (js & J_START) {
        handleInputConfirmation();
    }
}
