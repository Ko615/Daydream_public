#include "common.h"



void refreshTextDisplay(int8_t pageChange) {
    storyDisplayPageCount += pageChange;
    drawWindowTxt();
    drawPageCountNumber();
}


void resetMenuSelection() {
    selectFlug = 0;
    currentSelection = 0;
    move_sprite(arrow.ID, 0, 0);
}


void handleStagesInput(uint8_t js) {
    if (isKeyInputBanned) {
        return;
    }


    if (currentScreen == WIFI_DISCONNECTED) {
        isOnKeyBoard = false;
    }


    if (isOnKeyBoard) {
        keyBoardOpr(js);
        return;
    }

    switch (currentScreen) {
        case OPENING:
            handleOpeningInput(js);
            break;

        case LANGUAGE_SELECT:
            handleSelectionInput(56, 72, js);
            break;

        case SSID_LIST:
            handleSelectionInput(16, 64, js);
            break;

        case PLAYER_NAME_INPUT:
            handlePlayerNameInput(js);
            break;

        case GREETING:
            handleGreetingInput(js);
            break;

        case MENU:
            if (isMenuFlug == 0) {
                longMsgInput(js);
            }else if(isMenuFlug == 3){
                handleSelectionInput(56, 96, js);
            }else{
                handleSelectionInput(24 , 64 + (isMenuFlug * 8), js);
            }
            break;

        case MEMORY_SELECT:
            handleSelectionInput(16, 40, js);
            break;

        case SESSION:
            handleSessionInput(js);
            break;

        case SESSION_TALK:
            handleSessionTalkInput(js);
            break;

        case SELECT_TALK:
            choiseInput(js);
            break;

        case MEMORY_INFORMATION:
            handleMemoryInformationInput(js);
            break;

        case VOTE_NAME_INPUT:
            handleVoteNameInput(js);
            break;

        case WIFI_DISCONNECTED:
            handleWifiDisconnected(js);
            break;

        default:
            break;
    }
}


void handleOpeningInput(uint8_t js) {

    if ((js & J_SELECT) && (js & J_A)) {
        debugSE();
        getTextFromESP(999, 0);
        clearScreenArea(0, 0, 19, 17, 255);
        clsBLK();
        displayPagedText(text_loaded, TILE_MODE_NORMAL);
        return;
    }


    if (js != 0) {
        debugSE();


        openingBlinkEnabled = false;
        for (uint8_t i = 14; i <= 18; i++) {
            move_sprite(i, 0, 0);
        }

        fadeOut(4, 0);
        switchScreen(LANGUAGE_SELECT);
    }
}


void handlePlayerNameInput(uint8_t js) {
    if (js & J_A) {
        debugSE();
        if (currentTextGlobal == 0) {
            clsBLK();
            switchScreen(VERIFYING_USERNAME);
        }
    }
}


void handleSessionTalkInput(uint8_t js) {

    if (isOnKeyBoard) {
        keyBoardOpr(js);
        return;
    }

    if (js & J_B) {
        debugSE();
        clearKeyboardInput();
        switchScreen(SELECT_TALK);
    }
}

void handleSessionInput(uint8_t js) {
    if (selectFlug == 0) {

        if (js & J_A) {
            isKeyInputBanned = true;
            debugSE();
            timeCounter++;


            if (timeCounter == 60 || timeCounter == 120 || timeCounter == 180 || timeCounter == 240) {
                if (timeCounter == 240) {
                    loadAndPlayMusic(8);
                    isVotingStarted = true;
                }
                if (timeCounter == 180) {
                    logNumbersCount++;
                }
                switchScreen(GREETING);
                return;
            }


            if (isDebateInputDisplayed) {
                isDebateInputDisplayed = false;
                if (isVotingStarted) {

                    switchScreen(GREETING);
                } else {

                    switchScreen(SESSION);
                }
                return;
            }


            if (isVotingStarted) {
                sessionAButtonCount++;
                if(sessionAButtonCount == 1){
                    isKeyInputBanned = true;
                    callAPIFromESP("vote", "TALK");
                    return;
                }else if(sessionAButtonCount == 2) {

                    sessionAButtonCount = 0;
                    switchScreen(GREETING);
                    return;
                }
            }



            if (isSilentStarted) {
                isKeyInputBanned = true;
                callAPIFromESP("", "TALK");
            }

            switchScreen(SESSION);
        }

        if ((js & J_SELECT) && !isVotingStarted) {

            BlinkerEnabled = false;
            move_sprite(2,0,0);
            move_sprite(3, 152, 140);


            static const char *const sessionMenuItems[] = {
                uitexts(24),
                uitexts(25),
                uitexts(26),
                uitexts(27),
                uitexts(28)
            };
            displayMenu(2, 4, (const char**)sessionMenuItems, 5, TILE_MODE_NORMAL);
        }


    } else {

        if (js & (J_UP | J_DOWN)) {
            handleSelectionInput(ArrowX * 8, (ArrowY + 2) * 8, js);
        }
        if (js & J_A) {
            debugSE();


            switch (currentSelection) {
                case 0:
                    if (isDebateInputDisplayed || isSilentStarted) break;
                    resetMenuSelection();
                    switchScreen(SELECT_TALK);
                    break;
                case 1:
                    resetMenuSelection();
                    isMenuFlug = 1;
                    switchScreen(MENU);
                    break;
                case 2:
                    resetMenuSelection();
                    isMenuFlug = 2;
                    switchScreen(MENU);
                    break;
                case 3:
                    resetMenuSelection();
                    isMenuFlug = 0;
                    switchScreen(MENU);
                    break;
                case 4:
                    resetMenuSelection();
                    isMenuFlug = 3;
                    stop_song();
                    switchScreen(MENU);
                    break;
            }
        }
        if (js & J_B) {

            resetMenuSelection();
            if (isDebateInputDisplayed) {
                shouldRestoreText = true;
            }
            drawSession();
        }
    }
}


void changeSelectMsg() {

  if (isMenuFlug == 3) {
    return;
  }

  if (isMenuFlug == 0) {
    baseIdx = STORY_TEXTDUMP_START_IDX;
    storyMaxCount = 39;
  } else if (isMenuFlug == 1) {

    baseIdx = logNumbers[currentSelection*2];
    storyMaxCount = logNumbers[(currentSelection*2)+1];
  } else {
    baseIdx = (currentSelection * 9 ) + 41;
    storyMaxCount = initialCharacterNumbers[currentSelection] + 1;



    if (initialCharacterNumbers[currentSelection] == 7) {
        storyMaxCount++;
    }
  }

  resetStoryPagingState();
  currentStartRow = 0;
  storyDisplayPageCount = 1;


  if (getStoryMetaFromESP(baseIdx, storyMaxCount)) {
    isPageIndexEnabled = true;
    current_page = 0;
    if (getPageFromESP(baseIdx, 0, storyMaxCount)) {
         prepareLongMsgUI();

         if (total_pages > 1) {
           drawScrollArrows();
         }

         isMenuFlug = 0;
         displayCurrentPage(1, TILE_MODE_STATIC);
         drawPageCountNumber();
         isDakutenResetSuppressed = false;
         return;
    }
  }


  isPageIndexEnabled = false;
  switchScreen(SESSION);
}


void handleGreetingInput(uint8_t js) {
  if (js & J_A) {
    isKeyInputBanned = true;
    debugSE();


        BlinkerEnabled = false;
        move_sprite(2,0,0);
        move_sprite(3, 152, 140);


        enum ScreenState nextScreen = GREETING;

        greeting_status++;
        timeCounter++;


        typedef struct { uint16_t status; int8_t dateOffset; uint8_t hour; uint8_t minute; } TimeEntry;
        static const TimeEntry timeTable[] = {
            {92,  0,  6, 30}, {123,  0,  7,  0}, {143, -1, 19,  0},
            {154, -1, 19, 49}, {182, -1, 20, 30}, {228, -1, 22, 10}, {241, 0, 8, 0}
        };
        for (uint8_t t = 0; t < 7; t++) {
            if (greeting_status == timeTable[t].status) {
                headerDateOffset = timeTable[t].dateOffset;
                currentHour      = timeTable[t].hour;
                currentMinute    = timeTable[t].minute;
                timeCounter = 0;
                needTimeUpdateFade = true;
                break;
            }
        }

        switch (greeting_status) {
            case 89:
                fadeOut(4, 0);
                nextScreen = SSID_LIST;
                break;
            case 90:
                fadeOut(4, 0);
                nextScreen = PLAYER_NAME_INPUT;
                break;
            case 112:
            case 242:
                loadAndPlayMusic(5);
                break;
            case 143:
                loadAndPlayMusic(2);
                break;
            case 293:
            case 302:
            case 304:
            case 306:
                nextScreen = SESSION;
                break;
            case 134:
            case 253:
            case 266:
            case 279:
                nextScreen = MEMORY_SELECT;
                break;
            case 243:
            case 256:
            case 269:
            case 282:
                nextScreen = MEMORY_INFORMATION;
                break;
            case 309:
                fadeOut(4, 0);
                isSavedTextProtected = false;



                memcpy(data_loaded, savedText, sizeof(savedText));
                dataLoadedUsedBytes = sizeof(savedText);
                cachedCharacterIllustIndex = -1;
                nextScreen = SELECT_TALK;
                break;
            case 314:
                fadeOut(4, 0);
                nextScreen = VOTE_NAME_INPUT;
                break;
            case 324:
                greeting_status = 299;
                break;
            case 319:
                nextScreen = ENDING;
                break;
            case 346:
                fadeOut(6, 1);
                nextScreen = STAFF_ROLL;
                break;
            case 368:
                fadeOut(6, 1);
                nextScreen = STAFF_ROLL;
                break;
            case 440:
                fadeOut(6, 1);
                clsBLK();
                fadeIn(6, 1);
                break;
            case 511:
                fadeOut(6, 1);
                nextScreen = STAFF_ROLL;
                break;
            default:

                break;
        }
        if (needTimeUpdateFade) {
            fadeOut(6, 1);
        }

        switchScreen(nextScreen);
    }
}


void longMsgInput(uint8_t js) {

  if (js & J_LEFT) {
    if (current_page == 0) return;

    current_page--;
    if (getPageFromESP(baseIdx, current_page, storyMaxCount)) {
        storyDisplayPageCount--;
        displayCurrentPage(1, TILE_MODE_STATIC);
        drawPageCountNumber();
    }
  }


  if (js & J_RIGHT) {
    if (current_page + 1 >= total_pages) return;

    current_page++;
    if (getPageFromESP(baseIdx, current_page, storyMaxCount)) {
        storyDisplayPageCount++;
        displayCurrentPage(1, TILE_MODE_STATIC);
        drawPageCountNumber();
    }
  }

  if (js & J_B) {

    skipTimeCounterAdvance = true;
    shouldRestoreText = true;
    switchScreen(SESSION);
    return;
  }
}


void updateArrowPosition(const uint8_t x, const uint8_t y) {
    move_sprite(arrow.ID, x, y);
    arrow.x = x;
    arrow.y = y;
}

void handleSelectionInput(const uint8_t x, const uint8_t y, uint8_t joypadState) {
    uint8_t oldSelection = currentSelection;
    BlinkerEnabled = false;


    if (joypadState & J_UP) {
        if (currentSelection > 0) {
            currentSelection--;
        }
    }
    if (joypadState & J_DOWN) {
        if (currentScreen == SELECT_TALK) {
            if (currentSelection < 3) {
                currentSelection++;
            }
        }else if (currentScreen == MENU){
            if(isMenuFlug == 1){
                if (currentSelection + 2 < logNumbersCount) {
                    currentSelection++;
                }
            }else if(isMenuFlug == 2){
                if (currentSelection < 4) {
                    currentSelection++;
                }
            }else{
                if (currentSelection < 1) {
                    currentSelection++;
                }
            }
        } else if (currentSelection < num_ssids - 1) {
            currentSelection++;
        }
    }


    if (currentScreen == MEMORY_SELECT) {

        if (currentSelection < 5) {

            uint8_t charIndex = currentSelection;

            uint8_t oldValue = characterNumbers[charIndex];

            if (joypadState & J_LEFT) {

                if (characterNumbers[charIndex] > initialCharacterNumbers[charIndex]) {
                    characterNumbers[charIndex]--;
                }
            }
            if (joypadState & J_RIGHT) {

                uint8_t sum = 0;
                for (uint8_t i = 0; i < 5; i++) {
                    sum += characterNumbers[i];
                }


                uint8_t maxSum = getMaxSum(logNumbersCount);



                uint8_t maxValue = (charIndex == 4) ? 4 : 7;
                if (characterNumbers[charIndex] < maxValue && sum < maxSum) {
                    characterNumbers[charIndex]++;
                }
            }


            if (oldValue != characterNumbers[charIndex]) {

                uint8_t arrowX = memorySelectWindowWidth - 2;
                uint8_t arrowY = 3 + currentSelection;


                drawEncodedNumber(arrowX, arrowY, characterNumbers[charIndex], 1, TILE_MODE_NORMAL);
            }
        }
    }

    if (currentScreen == MENU) {
        if (joypadState & J_B) {
            if (isMenuFlug == 3) {
            resume_song();
            }
            resetMenuSelection();

            shouldRestoreText = true;
            currentScreen = SESSION;
            drawSession();
        }
    }

    if (oldSelection != currentSelection) {
        if(currentScreen == SELECT_TALK){
            updateArrowPosition(x, y + 32 * currentSelection);
        }else{
            updateArrowPosition(x, y + 8 * currentSelection);
        }
    }


    if (joypadState & J_A) {
        selectFlug = 0;

        if (currentScreen == SSID_LIST) {
            debugSE();
            BlinkerEnabled = true;
            switchScreen(SELECTEDSSID);
        } else if (currentScreen == LANGUAGE_SELECT) {
            debugSE();
            setLang = currentSelection;
            unsigned char langCmd[6] = "LANG";
            langCmd[4] = (unsigned char)currentSelection;
            langCmd[5] = '\0';
            isKeyInputBanned = true;

            sendToESP(langCmd);
            getTextFromESP(1, 1);

            switchScreen(GREETING);
        } else if (currentScreen == MEMORY_SELECT) {
            if (currentSelection == 5) {

                uint8_t sum = 0;
                for (uint8_t i = 0; i < 5; i++) {
                    sum += characterNumbers[i];
                }


                uint8_t maxSum = getMaxSum(logNumbersCount);


                if (sum == 8) {
                    debugSE();
                    BlinkerEnabled = true;
                    timeCounter++;
                    if (logNumbersCount == 0) {
                        logNumbersCount++;
                    }

                    switchScreen(GREETING);
                } else if (sum == maxSum) {
                    debugSE();
                    BlinkerEnabled = true;
                    timeCounter++;
                    logNumbersCount++;

                    switchScreen(SESSION);
                }
            }else{
                return;
            }
        } else if (currentScreen == MENU) {
            if (isMenuFlug == 3) {
                debugSE();
                if (currentSelection == 0) {
                    loadAndPlayMusic(8);

                    isVotingStarted = true;
                    greeting_status = 323;
                    switchScreen(GREETING);
                }else{
          resume_song();

          shouldRestoreText = true;
          currentScreen = SESSION;
          drawSession();
        }
        return;
      }

      changeSelectMsg();

    }
  }


  if (joypadState & J_SELECT && currentScreen == SSID_LIST) {
    loadingssid();
  }
}


void choiseInput(uint8_t js){
    if(js & (J_UP | J_DOWN)) {
        handleSelectionInput(16, 40, js);
    }

    if (js & J_A) {
        debugSE();
        if(currentSelection == 3){
            clsBLK();
            switchScreen(SESSION_TALK);
        }else if(currentSelection <= 2){


      unsigned char *choiceText = getRowPtr(2 + currentSelection);


            if(choiceText[0] != '\0'){

                timeCounter++;
                uint8_t choiceLen = strlen((const char*)choiceText);
                uint8_t copyLen = (choiceLen < sizeof(debateInput)) ? choiceLen : (sizeof(debateInput) - 1);
                for (uint8_t i = 0; i < copyLen; i++) {
                    debateInput[i] = choiceText[i];
                }
                debateInput[copyLen] = '\0';
                isDebateInputDisplayed = false;

                clsBLK();


                isKeyInputBanned = true;

                if (isVotingStarted) {

                    switchScreen(SESSION);
                } else {

                    startBallAnimation();
                    delay(1000);


                    switchScreen(SESSION);


                    callAPIFromESP((char*)choiceText, "TALK");
                }
            }
        }else{
            return;
        }
    }

    if (js & J_B) {
        if (greeting_status <= 298) {
            clsBLK();
            selectFlug = 0;
            skipTimeCounterAdvance = true;
            shouldRestoreText = true;
            getTextFromESP(lastTextIndex, 0);
            switchScreen(SESSION);
        }
    }
}


void handleMemoryInformationInput(uint8_t js) {
    if (js & J_A) {
        debugSE();
        timeCounter++;


        if (currentMemoryIndex + 1 >= memoryNumbersCount && memoryNumbersCount > 0) {
            isFirstMemoryCall = 1;
            switchScreen(GREETING);
        } else {

            drawMemoryInformation();
        }
    }
}



void handleWifiDisconnected(uint8_t js) {
    if (js & J_A) {
        debugSE();


        isKeyInputBanned = false;
        switchScreen(SSID_LIST);
    }
}


void handleVoteNameInput(uint8_t js) {

    if (isOnKeyBoard) {
        keyBoardOpr(js);
        return;
    }
}
