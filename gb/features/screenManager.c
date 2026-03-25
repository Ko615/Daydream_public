#include "common.h"

static void drawNameInput(uint8_t textId);
void drawLongMsg(void);
void drawMenu(void);


static void formatTwoDigitPair(char *buf, uint8_t a, uint8_t b, char sep) {
    buf[0] = '0' + a / 10;
    buf[1] = '0' + a % 10;
    buf[2] = sep;
    buf[3] = '0' + b / 10;
    buf[4] = '0' + b % 10;
    buf[5] = '\0';
}

void clearKeyboardInput(void) {
    keyIdx = 0;
    displayIdx = 0;
    memset(keyboardInput, 0, sizeof(keyboardInput));
}


void switchScreen(enum ScreenState newScreen) {

    if (newScreen == SESSION && currentScreen != SESSION && currentScreen != SESSION_TALK && currentScreen != SELECT_TALK) {
        drawSessionCallCount = 0;

        memset(debateInput, 0, sizeof(debateInput));
        isDebateInputDisplayed = false;
    }

    currentScreen = newScreen;



    static const uint8_t screenUnlockKb[] = {
        0,
        0,
        0,
        0,
        0,
        1,
        1,
        0,
        0,
        1,
        0,
        0,
        1,
        1,
        1,
        0,
        0,
        0,
        0,
    };
    if (screenUnlockKb[currentScreen]) isKeyInputBanned = false;

    switch (currentScreen) {
        case OPENING:
            drawOpening();
            break;
        case LANGUAGE_SELECT:
            drawLanguageSelect();
            break;
        case SSID_LIST:
            drawSsidList();
            break;
        case SELECTEDSSID:
            drawSelectedSSID();
            break;
        case VERIFYINGSSID:
            break;
        case PLAYER_NAME_INPUT:
            fadeIn(4, 0);
            drawNameInput(9);
            break;
        case VERIFYING_USERNAME:
            break;
        case GREETING:
            drawGreeting();
            break;
        case MEMORY_SELECT:
            drawCharacterSelect();
            break;
        case ENDING:
            drawEnding();
            break;
        case STAFF_ROLL:
            loadAndPlayMusic(3);
            displayStaffRoll();
            break;
        case SESSION:
            drawSession();
            break;
        case SESSION_TALK:
            clearKeyboardInput();
            displayTalkScreen();
            fadeIn(4, 0);
            break;
        case SELECT_TALK:
            setCount = 0;
            hideTextSprites();
            commentSelect();
            if(greeting_status >= 300){
                fadeIn(4, 0);
            }
            break;
        case MEMORY_INFORMATION:
            drawMemoryInformation();
            break;
        case VOTE_NAME_INPUT:
            drawNameInput(11);
            fadeIn(4, 0);
            break;
        case MENU:
            drawMenu();
            break;
        case WIFI_DISCONNECTED:
            drawWifiDisconnected();
            break;
    }


}

void drawLongMsg(){
    changeSelectMsg();
}

void drawMenu(){

    if (isMenuFlug == 0) {
        drawLongMsg();
    } else if (isMenuFlug == 1) {
        drawHeader(uitexts(5), 0, TILE_MODE_STATIC);
        static const char *const logItems[] = {
            uitexts(20),
            uitexts(21),
            uitexts(22),
            uitexts(23)
        };

        uint8_t adjustedCount = (logNumbersCount > 0) ? logNumbersCount - 1 : 0;
        uint8_t displayCount = (adjustedCount < 4) ? adjustedCount : 4;
        displayMenu(3, 7, (const char**)logItems, displayCount, TILE_MODE_NORMAL);
    } else if (isMenuFlug == 2) {
        drawCharacterSelect();
    } if (isMenuFlug == 3){

        setup_tile();

        fillPalette(0, 0, 19, 17, 0);
        clearScreenArea(0, 0, 19, 17, 255);
        clearSpriteArea(0, 0, 19, 17);
        move_sprite(WIFI_SPRITE_ID, 0, 0);
        clsBLK();

        drawWindow(2,4,17,13);

        drawTextJP(3, 5, uitexts(35), 1, TILE_MODE_STATIC);
        drawTextJP(3, 7, uitexts(36), 1, TILE_MODE_STATIC);
        drawTextJP(3, 8, uitexts(37), 1, TILE_MODE_STATIC);
        drawTextJP(7, 10, uitexts(18), 1, TILE_MODE_STATIC);
        drawTextJP(7, 11, uitexts(19), 1, TILE_MODE_STATIC);

        updateArrowPosition(56, 96);
    }
    waitpadup();
}


void drawMemoryInformation() {
    clsBLK();
    drawHeader(uitexts(4), 0, TILE_MODE_NORMAL);


    if (shouldRestoreText && savedText[0] != 0) {
        displayPagedText(savedText, TILE_MODE_NORMAL);
        shouldRestoreText = false;
        memset(savedText, 0, sizeof(savedText));
        return;
    }

    if (isFirstMemoryCall) {


        int8_t diff[5];
        memoryNumbersCount = 0;


        static const uint8_t baseValues[] = {5, 12, 19, 26, 33};
        static const uint8_t additionalValues[] = {38, 39, 40, 41};
        static const uint8_t fallbackValues[] = {2, 3, 4, 5};

        for (uint8_t i = 0; i < 5; i++) {
            diff[i] = characterNumbers[i] - initialCharacterNumbers[i];
            if (diff[i] > 0) {

                for (uint8_t j = 0; j < diff[i]; j++) {
                    uint8_t displayValue = baseValues[i] + initialCharacterNumbers[i] + (j + 1);
                    memoryNumbers[memoryNumbersCount++] = displayValue;
                }
            }


            if (i != 4) {
                uint8_t maxValue = 7;

                if (characterNumbers[i] == maxValue && initialCharacterNumbers[i] < maxValue) {
                    memoryNumbers[memoryNumbersCount++] = additionalValues[i];
                } else {
                    memoryNumbers[memoryNumbersCount++] = fallbackValues[i];
                }
            }
        }


        currentMemoryIndex = 0;
        isFirstMemoryCall = 0;


        for (uint8_t i = 0; i < 5; i++) {
            initialCharacterNumbers[i] = characterNumbers[i];
        }


        if (memoryNumbersCount > 0) {

            uint16_t idx = (uint16_t)memoryNumbers[currentMemoryIndex];
            getTextFromESP(idx, 0);
            displayPagedText(text_loaded, TILE_MODE_NORMAL);
        }
    } else {

        if (currentMemoryIndex + 1 < memoryNumbersCount) {

            currentMemoryIndex++;

            uint16_t idx = (uint16_t)memoryNumbers[currentMemoryIndex];
            getTextFromESP(idx, 0);
            displayPagedText(text_loaded, TILE_MODE_NORMAL);
        }
    }
}


void drawOpening() {
    wait_vbl_done();
    clearWindowArea(0, 0, 19, 17);
    if (_cpu == CGB_TYPE) {
        fillPalette(0, 0, 19, 17, 2);
    }
    setup_tile();
    setup_tile_static();


    getDataFromESP(11, DATA_TYPE_TILE);
    set_bkg_data(220, 15, data_loaded);
    getDataFromESP(8, DATA_TYPE_MAP);
    getTextFromESP(514, 0);
    set_bkg_tiles(7, 4, 6, 6, data_loaded);
    drawTextJP(2, 11, text_loaded, 2, TILE_MODE_STATIC);


    getDataFromESP(8, DATA_TYPE_TILE);
    set_bkg_data(0, 73, data_loaded);
    getDataFromESP(9, DATA_TYPE_TILE);
    set_bkg_data(73, 73, data_loaded);
    getDataFromESP(10, DATA_TYPE_TILE);
    set_bkg_data(146, 74, data_loaded);


    getTextFromESP(1, 1);


    loadAndPlayMusic(4);

    fadeOut(4, 0);


    getDataFromESP(1, DATA_TYPE_MAP);
    if (_cpu == CGB_TYPE) {
        fillPalette(0, 0, 19, 17, 4);
    }

    set_bkg_tiles(0, 0, 20, 18, data_loaded);


    const uint8_t startTiles[] = {50, 51, 32, 49, 51};
    for (uint8_t i = 0; i < 5; i++) {
        set_sprite_tile(14 + i, startTiles[i]);
        set_sprite_prop(14 + i, 0);
        move_sprite(14 + i, 16 + i * 8, 128);
    }

    openingBlinkEnabled = true;
    fadeIn(4, 0);
}


void drawGreeting(void) {
    clsBLK();


    if (greeting_status == 83) {
        clearWindowArea(0, 0, 19, 0);
    }else if(greeting_status == 91){
        loadAndPlayMusic(2);
    }

    drawHeader(uitexts(4), 0, TILE_MODE_NORMAL);

    if(needTimeUpdateFade){
        fadeIn(6, 1);
        needTimeUpdateFade = false;
    }


    if (shouldRestoreText && savedText[0] != 0) {
        displayPagedText(savedText, TILE_MODE_NORMAL);
        shouldRestoreText = false;
        return;
    }

    getTextFromESP(greeting_status, 0);


    if (greeting_status == 318) {
        uint8_t *p = text_loaded;
        while (*p != '\0') {
            if (p[0] == 88 && p[1] == 88 && p[2] == 88) {
                uint8_t *src = votedNameBuf;
                while (*src != '\0') {
                    *p++ = *src++;
                }
                *p = '\0';
                break;
            }
            p++;
        }
    }

    displayPagedText(text_loaded, TILE_MODE_NORMAL);
    memset(text_loaded, 0, sizeof(text_loaded));
}


void drawLanguageSelect(void) {
    clearWindowArea(0, 0, 19, 17);
    fillPalette(0,0,19,17,0);

    setup_tile();

    static const char *languageMenuItems[] = {
        (const char*)uitexts(30),
        (const char*)uitexts(31)
    };

    displayMenu(7, 7, languageMenuItems, 2, TILE_MODE_NORMAL);

    fadeIn(4, 0);
    waitpadup();
}


void drawSession() {
    drawSessionCallCount++;

    clsBLK();

    if(isVotingStarted == false){
        drawHeader(uitexts(7), 0, TILE_MODE_NORMAL);
    }else{
        drawHeader(uitexts(4), 0, TILE_MODE_NORMAL);
    }


    if (shouldRestoreText) {
        isKeyInputBanned = false;
        if (savedText[0] != 0) {
            displayPagedText(savedText, TILE_MODE_NORMAL);
        } else {

            getTextFromESP(lastTextIndex, 0);
            displayPagedText(text_loaded, TILE_MODE_NORMAL);
            memset(text_loaded, 0, sizeof(text_loaded));
        }
        shouldRestoreText = false;

        return;
    }


    if (drawSessionCallCount == 1) {
        lastTextIndex = greeting_status;
        getTextFromESP(greeting_status, 0);
        displayPagedText(text_loaded, TILE_MODE_NORMAL);
        greeting_status++;
        memset(text_loaded, 0, sizeof(text_loaded));
        return;
    }


    if (debateInput[0]) {
        isKeyInputBanned = false;
        isSavedTextProtected = false;
        displayPagedText(debateInput, TILE_MODE_NORMAL);
        memset(debateInput, 0, sizeof(debateInput));
        isDebateInputDisplayed = true;
        return;
    }


    if (text_loaded[0] != 0 && !shouldRestoreText) {
        isKeyInputBanned = false;
        displayPagedText(text_loaded, TILE_MODE_NORMAL);
        memset(text_loaded, 0, sizeof(text_loaded));
        isSilentStarted = false;
        isDebateInputDisplayed = false;
        return;
    }


    if (isSilentStarted == false && isVotingStarted == false) {

        lastTextIndex = 511;
        getTextFromESP(511, 0);
        displayPagedText(text_loaded, TILE_MODE_NORMAL);
        memset(text_loaded, 0, sizeof(text_loaded));
        isSilentStarted = true;
        return;
    }


    loadAndPlayMusic(1);

}



static void displayTalkScreen() {
    clsBLK();
    setup_tile();
    drawHeader(uitexts(6), 0, TILE_MODE_STATIC);


    drawTextJP(1, 2, keyboardInput, 3, TILE_MODE_STATIC);


    if(keyIdx == 0) {

        blinker.x = 2 * 8;
        blinker.y = 2 * 8 + 16;
    } else {

        uint8_t currentRow = keyIdx / 18;
        uint8_t currentCol = keyIdx % 18;
        blinker.x = (2 + currentCol) * 8;
        blinker.y = (2 + currentRow) * 8 + 16;
    }

    BlinkerEnabled = true;
    move_sprite(TYPEADLS, blinker.x, blinker.y);


    drawKeyBoard(HIRAGANA);
    isOnKeyBoard = true;
}


static void drawNameInput(uint8_t textId) {
    clsBLK();

    setup_tile();
    drawHeader(uitexts(6), 0, TILE_MODE_STATIC);

    drawTextJP(1,2,uitexts(textId),3, TILE_MODE_STATIC);

    blinker.x=TYPEINIX - 40; blinker.y=TYPEINIY + 8;
    move_sprite(TYPEADLS,blinker.x,blinker.y);

    drawKeyBoard(ALPHABET);
    isOnKeyBoard=true;
}


void drawHeader(const uint8_t *text, uint8_t palette, uint8_t mode) {
    fillPalette(0,0,19,0,1|BKG_ATTR_BANK1);


    if (!wifi_connected || endingType == ENDING_BAD || endingType == ENDING_NORMAL || endingType == ENDING_TRUE) {
        drawTextJP(12, 0, uitexts(3), 1, mode);
        drawTextJP(6, 0, uitexts(33), 1, mode);
    } else {

        uint16_t totalMinutes = currentMinute + timeCounter;


        uint8_t displayHour = (currentHour + (totalMinutes / 60)) % 24;
        uint8_t displayMinute = totalMinutes % 60;


        formatTwoDigitPair(timeStr, displayHour, displayMinute, ':');


        uint8_t displayMonth = currentMonth;
        uint8_t displayDay   = currentDay;
        if (headerDateOffset == -1 && displayMonth != 0 && displayDay != 0) {
            if (displayDay > 1) {
                displayDay--;
            } else {

                static const uint8_t daysInMonth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
                if (displayMonth > 1) {
                    displayMonth--;
                    displayDay = daysInMonth[displayMonth - 1];
                } else {

                    displayMonth = 12;
                    displayDay   = 31;
                }
            }
        }
        formatTwoDigitPair(dateStr, displayMonth, displayDay, '/');


        drawEncodedTimeString(6, 0, dateStr, 1, mode);
        drawEncodedTimeString(12, 0, timeStr, 1, mode);
    }

    if(currentScreen == SESSION && !isVotingStarted){
        move_sprite(SESSION_SPRITE_ID, 16, 16);
    }


    clearWindowArea(0, 17, 19, 17);
    fillPalette(0, 17, 19, 17, 2);

    drawTextJP(1, 17, text, 2, mode);

    move_sprite(WIFI_SPRITE_ID, 8*19, 16);


    if (wifi_connected) {
        set_sprite_tile(WIFI_SPRITE_ID, 11 - wifi_signal_strength);
    } else {
        set_sprite_tile(WIFI_SPRITE_ID, WIFI_DISCONNECTED_TILE);
    }
    set_sprite_prop(WIFI_SPRITE_ID, 1);
    wifi_sprite_update_needed = false;
}


void displayStaffRoll() {
  staffrollFlug = 1;
  BlinkerEnabled = false;
  move_sprite(2, 0, 0);
  move_sprite(3, 0, 0);
  move_sprite(WIFI_SPRITE_ID, 0, 0);
  move_sprite(SESSION_SPRITE_ID, 0, 0);
  clearScreenArea(0, 0, 19, 17, 255);
  fillPalette(0, 0, 19, 17, 0);

  isDakutenResetSuppressed =
      true;
  lastSprAddr_text = 0;
  sprADDR = 0;




  move_bkg(0, 112);

  uint16_t lineCount = 0;


  if (!storeAllPagesToDataLoaded(511, 2)) {
      move_bkg(0, 0);
      staffrollFlug = 0;
      return;
  }
  lineCount = loadedRowCount;



  for (uint8_t i = 0; i < sprADDR; i++) {
    scroll_sprite(TXTSPRFRM + i, 0, 72);
    scroll_sprite(TXTSPRFRM + i, 0, 72);
  }

  uint16_t currentLine = 0;


  isDakutenResetSuppressed =
      true;






  uint16_t totalPixels = 144 + (lineCount * 16) + 32;
  uint16_t pixelsScrolled = 0;
  fadeIn(6, 1);
  while (pixelsScrolled < totalPixels) {
    scroll_bkg(0, 1);



    for (uint8_t i = 0; i < 25; i++) {
      uint8_t sprY = shadow_OAM[TXTSPRFRM + i].y;

      if (sprY == 0)
        continue;

      scroll_sprite(TXTSPRFRM + i, 0, -1);

      sprY = shadow_OAM[TXTSPRFRM + i].y;
      if (sprY > 0 && sprY < 16) {
        move_sprite(TXTSPRFRM + i, 0, 0);
      }
    }


    if (pixelsScrolled % 8 == 0 && pixelsScrolled > 0) {



      uint16_t currentSCY = (112 + pixelsScrolled) % 256;
      uint8_t clearRow = ((currentSCY / 8) + 31) % 32;

      for (uint8_t x = 0; x < 20; x++) {
        set_bkg_tile_xy(x, clearRow, 255);
      }
    }

    pixelsScrolled++;


    if (pixelsScrolled % 16 == 0) {

      if (currentLine < lineCount) {

        uint8_t scy = WY_REG;
        uint16_t currentSCY = (112 + pixelsScrolled) % 256;

        uint8_t mapRowToDraw =
            ((currentSCY + 160) / 8) % 32;

        mapRowToDraw = (mapRowToDraw / 2) * 2;


        uint8_t oldSprAddr = sprADDR;


        isDakutenResetSuppressed = true;
        drawTextJP(2, mapRowToDraw, getRowPtr(currentLine), 3,TILE_MODE_NORMAL);
        isDakutenResetSuppressed = false;


        for (uint8_t i = oldSprAddr; i != sprADDR; i = (i + 1 < 25) ? i + 1 : 0) {
          move_sprite(TXTSPRFRM + i, shadow_OAM[TXTSPRFRM + i].x, 176);
        }
        currentLine++;
      }
    }

    wait_vbl_done();


    performantdelay(2);
  }

  move_bkg(0, 0);

  for (uint8_t i = 0; i < TXTSPRTO - TXTSPRFRM; i++) {
    move_sprite(TXTSPRFRM + i, 0, 0);
  }

  staffrollFlug = 0;


  fadeOut(6, 0);
  clearScreenArea(0, 0, 19, 17, 255);
  if (_cpu == CGB_TYPE) {
    fillPalette(0, 0, 19, 17, 2);
  }
  setup_tile();
  delay(500);


  getDataFromESP(11, DATA_TYPE_TILE);
  set_bkg_data(220, 15, data_loaded);
  getDataFromESP(8, DATA_TYPE_MAP);
  set_bkg_tiles(7, 4, 6, 6, data_loaded);

  fadeIn(6, 0);


  isKeyInputBanned = true;
  while (1) {
    wait_vbl_done();
  }

}


void drawCharacterSelect() {
    drawHeader(uitexts(4), 0, TILE_MODE_NORMAL);

    static const char *const characterMenuItems[] = {
        uitexts(13),
        uitexts(14),
        uitexts(15),
        uitexts(16),
        uitexts(17)
    };


    const char *dynamicCharacterMenuItems[6];
    dynamicCharacterMenuItems[0] = (const char*)playerName;
    dynamicCharacterMenuItems[1] = uitexts(13);
    dynamicCharacterMenuItems[2] = uitexts(14);
    dynamicCharacterMenuItems[3] = uitexts(15);
    dynamicCharacterMenuItems[4] = uitexts(16);
    dynamicCharacterMenuItems[5] = uitexts(17);

    if(currentScreen == MENU){
        displayMenu(3, 8, (const char**)dynamicCharacterMenuItems, 5, TILE_MODE_NORMAL);
    }else{
        displayMenu(2, 3, (const char**)dynamicCharacterMenuItems, 6, TILE_MODE_NORMAL);
    }
    waitpadup();
}


void drawSsidList(void) {
    clsBLK();
    setup_tile();

    drawHeader(uitexts(2), 0, TILE_MODE_STATIC);

    currentSelection = 0;

    drawTextJP(1,2,uitexts(0),3, TILE_MODE_STATIC);

    drawWindow(0,5,19,16);
    updateArrowPosition(16, 64 + 8 * (currentSelection % ssidsPerPage));

    fadeIn(4, 0);

    loadingssid();

    waitpadup();
}


void drawWifiDisconnected() {

    isOnKeyBoard = false;
    clearKeyboardInput();


    blinkAnimEnabled = false;

    drawWindow(4, 7, 15, 10);



    drawTextJP(5, 8, uitexts(38), 1, TILE_MODE_NORMAL);
    drawTextJP(5, 9, uitexts(39), 1, TILE_MODE_NORMAL);

    waitpadup();
}


enum EndingType endingType = ENDING_NONE;


void drawEnding() {


    if (strcmp((const char*)votedNameBuf, (const char*)uitexts(12)) == 0) {
        if (voteTimeCounter <= 179) {
            greeting_status = 368;
            loadAndPlayMusic(7);
            endingType = ENDING_TRUE;
        } else {
            greeting_status = 346;
            loadAndPlayMusic(6);
            endingType = ENDING_NORMAL;
        }
    } else {
        greeting_status = 324;
        loadAndPlayMusic(6);
        endingType = ENDING_BAD;
    }

    switchScreen(GREETING);
}
