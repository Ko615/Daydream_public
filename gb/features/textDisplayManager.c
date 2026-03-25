#include "common.h"


void simple_itoa(uint16_t num, char* str) {
    char temp[4];
    uint8_t i = 0;


    do {
        temp[i++] = '0' + (num % 10);
        num /= 10;
    } while (num > 0);


    uint8_t j = 0;
    while (i > 0) {
        str[j++] = temp[--i];
    }
    str[j] = '\0';
}

typedef struct {
    uint8_t name_id;
    int8_t illust_index;
    uint8_t blink_start_x;
    uint8_t blink_start_y;
    uint8_t blink_width;
    uint8_t blink_height;
    uint8_t blink_tile_open;
    uint8_t blink_tile_half;
    uint8_t blink_tile_closed;
    uint8_t blink_y_offset;
} CharacterDef;

static const CharacterDef characters[] = {
    {13, 4, 2, 2, 6, 2, 63, 75, 87, 0},
    {14, 6, 2, 2, 6, 2, 57, 69, 81, 0},
    {15, 5, 2, 3, 6, 2, 64, 76, 88, 0},
    {16, 3, 2, 3, 6, 1, 66, 72, 78, 0},
    {12, 2, 2, 2, 6, 2, 61, 73, 85, 1}
};
static const uint8_t num_characters = sizeof(characters) / sizeof(characters[0]);


void getCharacterIllust(uint8_t illust_idx) {
    getDataFromESP(illust_idx, DATA_TYPE_TILE);
    set_bkg_data(ILLUST_TILE_START, ILLUST_TILE_COUNT, data_loaded);
    getDataFromESP(illust_idx, DATA_TYPE_MAP);
    set_bkg_tiles(ILLUST_POS_X, ILLUST_POS_Y, ILLUST_WIDTH, ILLUST_HEIGHT, data_loaded);
}


static void displayIllustAndSetupBlink(int8_t illust_idx, uint8_t blink_x, uint8_t blink_y, uint8_t blink_w, uint8_t blink_h, uint8_t tile_open, uint8_t tile_half, uint8_t tile_closed, uint8_t blink_y_offset) {

    if (cachedCharacterIllustIndex != illust_idx || staticModeExecutedSinceLastIllust) {
        getDataFromESP(illust_idx, DATA_TYPE_TILE);
        set_bkg_data(ILLUST_TILE_START, ILLUST_TILE_COUNT, data_loaded);
        getDataFromESP(illust_idx, DATA_TYPE_MAP);
        set_bkg_tiles(ILLUST_POS_X, ILLUST_POS_Y, ILLUST_WIDTH, ILLUST_HEIGHT, data_loaded);


        cachedCharacterIllustIndex = illust_idx;
        staticModeExecutedSinceLastIllust = false;
    } else {
        set_bkg_tiles(ILLUST_POS_X, ILLUST_POS_Y, ILLUST_WIDTH, ILLUST_HEIGHT, data_loaded);
    }


    blinkStartX = ILLUST_POS_X + blink_x;
    blinkStartY = ILLUST_POS_Y + blink_y + blink_y_offset;
    blinkWidth = blink_w;
    blinkHeight = blink_h;
    blinkTileOffsetOpen = tile_open;
    blinkTileOffsetHalf = tile_half;
    blinkTileOffsetClosed = tile_closed;


    blinkAnimEnabled = true;
    blinkAnimState = 0;
    blinkWaitCounter = 0;
    blinkWaitTarget = 0;
    blinkAnimCounter = 0;
}


uint8_t getDisplayWidth(const uint8_t *text) {
    uint8_t width = 0;
    while (*text != '\0') {
        if ((*text & 0x80) == 0x00) {

            text += 1;
        } else if ((*text & 0xE0) == 0xC0) {

            text += 2;
        } else if ((*text & 0xF0) == 0xE0) {

            text += 3;
        } else if ((*text & 0xF8) == 0xF0) {

            text += 4;
        } else {

            text += 1;
        }
        width++;
    }
    return width;
}


void drawEncodedNumber(uint8_t x, uint8_t y, uint8_t number, uint8_t palette, uint8_t mode) {

    char numStr[4];
    simple_itoa(number, numStr);


    uint8_t encodedNumStr[4];
    uint8_t j = 0;
    while (numStr[j] != '\0' && j < 3) {
        if (numStr[j] >= '0' && numStr[j] <= '9') {
            encodedNumStr[j] = numStr[j] - 0x20;
        } else {
            encodedNumStr[j] = numStr[j];
        }
        j++;
    }
    encodedNumStr[j] = '\0';
    drawTextJP(x, y, encodedNumStr, palette, mode);
}




void drawEncodedTimeString(uint8_t x, uint8_t y, const char *timeStr, uint8_t palette, uint8_t mode) {



    uint8_t encodedTimeStr[8];
    uint8_t j = 0;
    while (timeStr[j] != '\0' && j < 7) {
        if (timeStr[j] >= 0x20 && timeStr[j] <= 0x7E) {

            encodedTimeStr[j] = timeStr[j] - 0x20;
        } else {
            encodedTimeStr[j] = timeStr[j];
        }
        j++;
    }
    encodedTimeStr[j] = '\0';
    drawTextJP(x, y, encodedTimeStr, palette, mode);
}


void displayMenu(const uint8_t x, const uint8_t y, const char **texts, uint8_t numTexts, uint8_t mode) {

    currentSelection = 0;
    selectFlug = 1;
    uint8_t maxLineLength = 0;

    ArrowX = x;
    ArrowY = y;


    if (isMenuFlug == 1 || isMenuFlug == 2 || currentScreen == MEMORY_SELECT) {
        sprADDR = lastSprAddr_text;
    } else {
        hideTextSprites();
        sprADDR = 0;
        lastSprAddr_text = 0;
    }
    isDakutenResetSuppressed = true;


    for (uint8_t i = 0; i < numTexts; i++) {
        uint8_t length = getDisplayWidth(texts[i]);
        if (length > maxLineLength) {
            maxLineLength = length;
        }
    }


    uint8_t windowWidth;
    if (currentScreen == MEMORY_SELECT) {
        windowWidth = maxLineLength + 5;
        memorySelectWindowWidth = windowWidth;
    } else {
        windowWidth = maxLineLength + 2;
    }
    uint8_t windowHeight = numTexts + 2;
    num_ssids = numTexts;


    updateArrowPosition(x * 8, (y + 2) * 8);


    drawWindow(x - 2, y - 1, x + windowWidth - 2, y + windowHeight - 2);



    clearSpriteArea(x - 2, y - 1, windowWidth, windowHeight);


    for (uint8_t i = 0; i < numTexts; i++) {
        if (texts[i] == (const char*)playerName) {
            drawTextJP(x, y + i, texts[i], 1, mode);
        } else {

            drawTextJP(x, y + i, texts[i], 1, mode);
        }


        if (currentScreen == MEMORY_SELECT && i < 5) {

            uint8_t original_vbk = VBK_REG;


            set_bkg_tile_xy(windowWidth - 1, y + i, 249);


            set_bkg_tile_xy(windowWidth - 3, y + i, 250);



            uint8_t charIndex = i;


            drawEncodedNumber(windowWidth - 2, y + i, characterNumbers[charIndex], 1, mode);
        }
    }
    isDakutenResetSuppressed = false;
}



void parseChoicesToDataLoaded(const uint8_t *text) {
    uint8_t hashChar = 0x03;
    const uint8_t *pos = text;


    while (*pos != '\0') {
        if (*pos == hashChar && *(pos + 1) == hashChar) break;
        pos++;
    }
    if (*pos == '\0') return;


    const uint8_t *secondSep = pos + 2;
    while (*secondSep != '\0') {
        if (*secondSep == hashChar && *(secondSep + 1) == hashChar) break;
        secondSep++;
    }
    if (*secondSep == '\0') return;


    const uint8_t *currentPos = secondSep + 2;
    uint8_t choiceIndex = 0;

    dataLoadedUsedBytes = sizeof(data_loaded);
    cachedCharacterIllustIndex = -1;

    for (uint8_t i = 0; i < 4; i++) {
        uint8_t *choiceRow = getRowPtr(2 + i);
        if (choiceRow < data_loaded + sizeof(data_loaded)) {
            memset(choiceRow, '\0', data_loaded + sizeof(data_loaded) - choiceRow);
        }
    }

    while (*currentPos != '\0' && choiceIndex < 3) {
        const uint8_t *choiceStart = currentPos;
        const uint8_t *nextSep = choiceStart;
        bool foundNext = false;

        while (*nextSep != '\0') {
            if (*nextSep == hashChar && *(nextSep + 1) == hashChar) {
                foundNext = true;
                break;
            }
            nextSep++;
        }

        uint16_t choiceLen = foundNext ? (nextSep - choiceStart) : strlen((const char*)choiceStart);
        if (choiceLen > MAX_BYTES) choiceLen = MAX_BYTES;

        uint8_t *choiceRow = getRowPtr(2 + choiceIndex);
        memcpy(choiceRow, choiceStart, choiceLen);
        choiceRow[choiceLen] = '\0';

        choiceIndex++;
        if (foundNext) {
            currentPos = nextSep + 2;
        }
        if (!foundNext) break;
    }

    uint8_t *lastChoiceRow = getRowPtr(4);
    uint16_t lastChoiceEnd = (lastChoiceRow - data_loaded) + strlen((char *)lastChoiceRow) + 1;
    dataLoadedUsedBytes = lastChoiceEnd;


    isSavedTextProtected = true;
    savedText[0] = '\0';
    savedText[1] = '\0';
    memcpy(savedText + 2, getRowPtr(2), sizeof(savedText) - 2);
}


void displayPagedText(const uint8_t *text, uint8_t mode) {


    if((currentScreen == GREETING || currentScreen == SESSION || currentScreen == MEMORY_INFORMATION) && text[0] != 0 && !shouldRestoreText && !isSavedTextProtected) {
        strncpy((char*)savedText, (const char*)text, sizeof(savedText) - 1);
        savedText[sizeof(savedText) - 1] = '\0';
    }

    BlinkerEnabled = true;


    const uint8_t *separatorPos = text;
    bool foundSeparator = false;



    uint8_t hashChar = 0x03;

    while (*separatorPos != '\0') {
        if (*separatorPos == hashChar && *(separatorPos + 1) == hashChar) {
            foundSeparator = true;
            break;
        }
        separatorPos++;
    }


    if (foundSeparator) {


        uint8_t j = 0;
        uint8_t displayChars = 0;
        while (text + j < separatorPos && j < (sizeof(nameBuf) - 1)) {
            uint8_t c = text[j];
            if (c != 254 && c != 255) {
                if (displayChars >= 6) {
                    break;
                }
                displayChars++;
            }
            nameBuf[j] = c;
            j++;
        }
        nameBuf[j] = '\0';





        bool characterMatched = false;
        for (uint8_t i = 0; i < num_characters; i++) {
            const uint8_t* char_name = uitexts(characters[i].name_id);
            if (memcmp(nameBuf, char_name, strlen((const char*)char_name)) == 0) {
                displayIllustAndSetupBlink(
                    characters[i].illust_index,
                    characters[i].blink_start_x,
                    characters[i].blink_start_y,
                    characters[i].blink_width,
                    characters[i].blink_height,
                    characters[i].blink_tile_open,
                    characters[i].blink_tile_half,
                    characters[i].blink_tile_closed,
                    characters[i].blink_y_offset
                );

                characterMatched = true;
                break;
            }
        }


        if (!characterMatched && playerName[0] != '\0') {

            uint8_t playerNameLen = strlen((const char*)playerName);
            uint8_t nameBufLen = strlen((const char*)nameBuf);

            if (playerNameLen == nameBufLen && playerNameLen > 0) {

                if (memcmp(nameBuf, playerName, playerNameLen) == 0) {


                    displayIllustAndSetupBlink(7, 2, 3, 6, 1, 67, 73, 79, 0);

                    characterMatched = true;
                }
            }
        }

        drawtalkWindow();



        bool originalIsOnKeyBoard = isOnKeyBoard;
        isOnKeyBoard = true;



        drawTextJP(1, 9, nameBuf, 1, TILE_MODE_NORMAL);

        isOnKeyBoard = originalIsOnKeyBoard;
    }


    uint8_t *convertedText;


    if (foundSeparator) {
        const uint8_t *messageStart = separatorPos + 2;
        const uint8_t *secondSeparatorPos = messageStart;
        bool foundSecondSeparator = false;


        while (*secondSeparatorPos != '\0') {
            if (*secondSeparatorPos == hashChar && *(secondSeparatorPos + 1) == hashChar) {
                foundSecondSeparator = true;
                break;
            }
            secondSeparatorPos++;
        }


        if (foundSecondSeparator) {


            parseChoicesToDataLoaded(text);

            uint16_t messageLen = secondSeparatorPos - messageStart;
            if (messageLen > sizeof(text_loaded) - 1) {
                messageLen = sizeof(text_loaded) - 1;
            }

            memcpy(text_loaded, messageStart, messageLen);
            text_loaded[messageLen] = '\0';
            convertedText = text_loaded;
        } else {

            convertedText = (uint8_t *)messageStart;
        }
    } else {

        convertedText = (uint8_t *)text;


        drawWindow(0, 10, 19, 16);
    }


    uint8_t *currentText = convertedText;
    uint8_t localPageCount = 0;

    const uint8_t lineSpacing = 8;
    const uint16_t normalDelay = 50;
    const uint16_t fastDelay = 15;

    endTextX = (1 + 18) * 8;
    endTextY = (12 + 4 + 1) * 8 + 4;
    move_sprite(2, endTextX, endTextY);


    while (*currentText != '\0') {
        clearScreenArea(1, 11, 18, 15, 255);



        uint8_t currentLine = 0;
        uint8_t currentCharInLine = 0;
        uint8_t charBuf[3];


        isDakutenResetSuppressed = true;

        while (*currentText != '\0' && currentLine < 5) {

            if (*currentText == '\n') {
                currentLine++;
                currentCharInLine = 0;
                currentText++;
                continue;
            }


            if (currentCharInLine >= 18) {
                currentLine++;
                currentCharInLine = 0;
                continue;
            }


            if (currentLine == 4 && currentCharInLine == 17) {
                currentLine++;
                currentCharInLine = 0;
                continue;
            }


            uint8_t bufIndex = 0;
            charBuf[bufIndex++] = *currentText;


            if (*(currentText + 1) == 254 || *(currentText + 1) == 255) {
                charBuf[bufIndex++] = *(currentText + 1);
                currentText++;
            }
            charBuf[bufIndex] = '\0';


            drawTextJP(1 + currentCharInLine, 11 + currentLine, charBuf, 1, mode);
            characterDisplaySE();

            currentCharInLine++;
            currentText++;


            uint8_t joypadState = joypad();
            if (joypadState & J_A) {
                delay(fastDelay);
            } else {
                delay(normalDelay);
            }
        }


        isDakutenResetSuppressed = false;


        SHOW_BKG;


        if (*currentText != '\0') {

            localPageCount++;
            waitpadup();
            waitpad(J_A);
            debugSE();
        }
    }


    waitpadup();
    isKeyInputBanned = false;


    currentTextGlobal = 0;
    currentTextPos = 0;
    pageCount = 0;
}


void displayCurrentPage(uint8_t palette, uint8_t mode) {
    clearScreenArea(1, 4, 18, 15, 255);

    uint16_t offset = 0;
    isDakutenResetSuppressed = true;

    for (uint8_t line = 0; line < 12; line++) {

        if (offset >= sizeof(page_buffer)) break;


        bool originalIsOnKeyBoard = isOnKeyBoard;
        isOnKeyBoard = true;

        if (page_buffer[offset] != '\0') {
            drawTextJP(1, 4 + line, &page_buffer[offset], palette, mode);
        }

        isOnKeyBoard = originalIsOnKeyBoard;


        while (page_buffer[offset] != '\0' && offset < sizeof(page_buffer)) offset++;
        offset++;
    }

    isDakutenResetSuppressed = false;
}
