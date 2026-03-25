#include "common.h"


void drawWindowTxt() {
  uint8_t rowsCount = DISPLAY_ROWS;
  uint16_t start_row = currentStartRow;

  bool oldSuppressed = isDakutenResetSuppressed;

  if ((isMenuFlug == 0 && (preservedHeaderSprCount > 0 || lastSprAddr_text > 0)) || isDakutenResetSuppressed) {


      clearSpriteArea(1, 4, 18, 12);
      sprADDR = preservedHeaderSprCount;
      lastSprAddr_text = preservedHeaderSprCount;
      isDakutenResetSuppressed = true;
  } else {

      hideTextSprites();
      sprADDR = 0;
      lastSprAddr_text = 0;
  }


  clearWindowArea(1, 4, 18, 15);


  for (uint8_t i = 0; i < rowsCount; i++) {
    uint8_t row_index = start_row + i;

    if (row_index < loadedRowCount) {
      drawTextJP(1, 4 + i, getRowPtr(row_index), 1, TILE_MODE_STATIC);
    } else {

      clearWindowArea(1, 4 + i, 18, 4 + i);
    }
  }

  isDakutenResetSuppressed = oldSuppressed;
}



void drawPageCountNumber(void) {
  uint8_t tens = storyDisplayPageCount / 10;
  uint8_t ones = storyDisplayPageCount % 10;
  drawEncodedNumber(17, 2, tens, 3,TILE_MODE_STATIC);
  drawEncodedNumber(18, 2, ones, 3,TILE_MODE_STATIC);
}


void prepareLongMsgUI() {
  clsBLK();
  drawLongMsgWindow();

  sprADDR = 0;
  lastSprAddr_text = 0;
  preservedHeaderSprCount = 0;
  isDakutenResetSuppressed = true;

  if (isMenuFlug == 0) {

    drawTextJP(1, 2, uitexts(27), 3, TILE_MODE_STATIC);
    drawHeader(uitexts(5), 3, TILE_MODE_STATIC);
  } else if (isMenuFlug == 1) {

    uint8_t hyphen[] = {0x0D, 0x00};
    drawTextJP(9, 2, hyphen, 3, TILE_MODE_STATIC);
    drawTextJP(1, 2, uitexts(25), 3, TILE_MODE_STATIC);
    drawTextJP(4, 2, uitexts(20 + currentSelection), 3, TILE_MODE_STATIC);
    if (currentSelection < 3) {
      drawTextJP(10, 2, uitexts(20 + currentSelection + 1), 3, TILE_MODE_STATIC);
    } else {

      drawTextJP(10, 2, uitexts(23), 3, TILE_MODE_STATIC);
      set_bkg_tile_xy(11, 2, 0x11);
    }
    drawHeader(uitexts(5), 0, TILE_MODE_STATIC);
  } else {

    drawTextJP(1, 2, uitexts(26), 3, TILE_MODE_STATIC);
    if (currentSelection == 0) {
      drawTextJP(7, 2, playerName, 3, TILE_MODE_STATIC);
    } else {
      drawTextJP(7, 2, uitexts(12 + currentSelection), 3, TILE_MODE_STATIC);
    }
    drawHeader(uitexts(5), 0, TILE_MODE_STATIC);
  }

  preservedHeaderSprCount = lastSprAddr_text;
}

void drawScrollArrows() {



  uint8_t original_vbk = VBK_REG;
  set_bkg_tile_xy(16, 2, 250);
  set_bkg_tile_xy(19, 2, 249);


  drawPageCountNumber();
}



uint8_t *getRowPtr(uint8_t target_row) {
  uint8_t *ptr = data_loaded;
  uint8_t current_row = 0;

  while (current_row < target_row &&
         (ptr - data_loaded) < dataLoadedUsedBytes) {

    while ((ptr - data_loaded) < dataLoadedUsedBytes && *ptr != '\0') {
      ptr++;
    }

    if ((ptr - data_loaded) < dataLoadedUsedBytes) {
      ptr++;
    }
    current_row++;
  }

  return ptr;
}


void drawTextMod(const uint8_t x, const uint8_t y, const uint8_t Code, uint8_t palette) {
    uint8_t sprn = TXTSPRFRM + sprADDR;
    set_sprite_prop(sprn, palette);
    set_sprite_tile(sprn, Code + 2);
    move_sprite(sprn, x + 8, y + 14);
    sprADDR++;


  uint8_t limit = ((currentScreen == MENU || cachedCharacterIllustIndex == -1) || staffrollFlug) ? 40 : TXTSPRTO;
  if (sprADDR + TXTSPRFRM >= limit) {
    sprADDR = preservedHeaderSprCount;
  }
}



void drawTextJP(const uint8_t x, const uint8_t y, const uint8_t *text, uint8_t palette, uint8_t mode) {

    if (!isDakutenResetSuppressed) {
        sprADDR = 0;
    }
    uint8_t count = x;
    uint8_t lines = y;
    uint8_t realX = x * 8;
    uint8_t realY = y * 8;


    uint8_t i;
    uint8_t *currentLastTileIndex;

    sprADDR = lastSprAddr_text;


    switch (mode) {
        case TILE_MODE_STATIC:
            i = lastTileIndex_STATIC;
            currentLastTileIndex = &lastTileIndex_STATIC;
            break;
        default:
            i = lastTileIndex_NORMAL;
            currentLastTileIndex = &lastTileIndex_NORMAL;
            break;
    }

    uint8_t *displayText = (uint8_t *)text;


    uint8_t txtStart, txtMax;
    switch (mode) {
        case TILE_MODE_STATIC:
            txtStart = TXTSTRT_STATIC;
            txtMax = TXTSMAX_STATIC;
            break;
        default:
            txtStart = TXTSTRT_NORMAL;
            txtMax = TXTSMAX_NORMAL;
            break;
    }

    while (*displayText != '\0') {
        if (count >= TXTLENPL || *displayText == '\n') {
            count = x;
            realX = x * 8;
            lines++;
            realY += 8;
            if (*displayText == '\n') {
                displayText++;
            }
            continue;
        }

        uint8_t chr = *displayText;

        if (chr == 214) {
            chr = 0;
        } else if (chr == 215) {
            chr = 11;
        } else if (chr == 216) {
            chr = 10;
        }


        if(mode == TILE_MODE_STATIC) {
            set_bkg_tile_xy(count, lines, chr);
            staticModeExecutedSinceLastIllust = true;
        }else{


            set_bkg_tile_xy(count, lines, chr);
        }

        if (_cpu == CGB_TYPE) {
            VBK_REG = 1;

            set_bkg_tile_xy(count, lines, palette | BKG_ATTR_BANK1);
            VBK_REG = 0;
        }

        if (*(displayText + 1) == 254 || *(displayText + 1) == 255) {
            uint8_t modifier = *(displayText + 1);
            drawTextMod(realX, realY, modifier, palette);
            displayText++;
        }

        realX += 8;
        count++;
        displayText++;
    }

    *currentLastTileIndex = i;
    lastSprAddr_text = sprADDR;
}


void resetStoryPagingState(void) {


  nextBatchStartIdx = 0;
  storyLoadedCount = 0;
  storyCombinedLength = 0;
  isStoryPagingEnabled = false;
  text_loaded[0] = '\0';
  storyDisplayPageCount = 1;
  currentStartRow = 0;
  loadedRowCount = 0;
  dataLoadedUsedBytes = 0;
}

