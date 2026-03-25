#include "common.h"


void startBallAnimation(void) {
    isESPCommunicating = true;
    ballAnimX = 18 * 8 + 8;
    ballAnimY = 17 * 8 + 16;
    ballAnimEnabled = true;
    ballAnimFrame = 0;
    ballAnimCounter = 0;
    set_sprite_tile(BALL_ANIM_SPRITE_ID, 14);
    set_sprite_prop(BALL_ANIM_SPRITE_ID, 1);
    move_sprite(BALL_ANIM_SPRITE_ID, ballAnimX, ballAnimY);
}

void stopBallAnimation(void) {
    ballAnimEnabled = false;
    move_sprite(BALL_ANIM_SPRITE_ID, 0, 0);
    isESPCommunicating = false;
}


void processESPResponse(){
    bool isFlagged=false;




    if(isWiFiCut && currentScreen != VERIFYINGSSID && currentScreen != VERIFYING_USERNAME && currentScreen != WIFI_DISCONNECTED && currentScreen != SSID_LIST && currentScreen != SELECTEDSSID){
        switchScreen(WIFI_DISCONNECTED);
        return;
    }

    if(currentScreen == VERIFYINGSSID){
        isOnKeyBoard=false;
        if(errorCode[0]==WIFI){

            stopBallAnimation();

            if(errorCode[1] == SUCCESS){

                if(savedScreenBeforeDisconnect != SESSION || isWiFiCut){
                    enum ScreenState targetScreen = savedScreenBeforeDisconnect;
                    savedScreenBeforeDisconnect = SESSION;
                    isWiFiCut = false;

                    if(targetScreen == GREETING || targetScreen == SESSION || targetScreen == MEMORY_INFORMATION) {
                        shouldRestoreText = true;
                    }
                    isKeyInputBanned = false;

                    switchScreen(targetScreen);
                    return;
                }
                isKeyInputBanned = false;
                switchScreen(VERIFYINGSSID);
                timeCounter++;
                fadeOut(4, 0);
                fadeIn(4, 0);
                switchScreen(GREETING);
            }else if(errorCode[1] == FAILURE){
                drawTextJP(1,5,uitexts(34),3, TILE_MODE_STATIC);
                delay(1000);
                isKeyInputBanned = false;
                memset(buffer, 0, sizeof(buffer));
                switchScreen(SSID_LIST);
            }
            errorCode[0] = 0;
        }
    }else if(currentScreen == VERIFYING_USERNAME){


        isOnKeyBoard=false;
        }else if(currentScreen == SESSION){


            if(text_loaded[0] != 0 && !isDebateInputDisplayed){

                stopBallAnimation();

                switchScreen(SESSION);
            }
        }
        else if(currentScreen == SESSION_TALK){

        }
}



void vbl_interrupt_handler() {

    SpriteFrameCounter++;
    BKGFrameCounter++;


    if (SpriteFrameCounter >= 20) {
        SpriteVisible = !SpriteVisible;
        if (SpriteVisible && BlinkerEnabled) {
            move_sprite(TYPEADLS, blinker.x, blinker.y);
            move_sprite(2, endTextX, endTextY);
        } else {
            move_sprite(TYPEADLS, 0, 0);
            move_sprite(2, 0, 0);
        }

        if (openingBlinkEnabled) {
            for (uint8_t i = 0; i < 5; i++) {
                if (SpriteVisible) {
                    move_sprite(14 + i, 16 + i * 8, 128);
                } else {
                    move_sprite(14 + i, 0, 0);
                }
            }
        }


        if (currentScreen == SESSION && !isVotingStarted) {
             if (SpriteVisible) {
                 move_sprite(SESSION_SPRITE_ID, 16, 16);
             } else {
                 move_sprite(SESSION_SPRITE_ID, 0, 0);
             }
        }
        SpriteFrameCounter = 0;
    }


    if (ballAnimEnabled) {
        ballAnimCounter++;
        if (ballAnimCounter >= BALL_ANIM_SPEED) {
            ballAnimFrame = (ballAnimFrame + 1) % 6;
            set_sprite_tile(BALL_ANIM_SPRITE_ID, 14 + ballAnimFrame);
            ballAnimCounter = 0;
        }
    }


    if (blinkAnimEnabled) {
        blinkAnimCounter++;


        if (blinkAnimState == 0) {

            if (blinkWaitTarget == 0) {


                blinkWaitTarget = 100 + (DIV_REG % 140);
            }

            if (blinkWaitCounter < blinkWaitTarget) {
                blinkWaitCounter++;
            } else {

                blinkAnimState = 1;
                blinkWaitCounter = 0;
                blinkWaitTarget = 0;
                blinkAnimCounter = 0;
            }
        }

        else if (blinkAnimCounter >= BLINK_ANIM_SPEED) {
            uint8_t tileOffset;


            switch (blinkAnimState) {
                case 1:
                    tileOffset = blinkTileOffsetHalf;
                    blinkAnimState = 2;
                    break;
                case 2:
                    tileOffset = blinkTileOffsetClosed;
                    blinkAnimState = 3;
                    break;
                case 3:
                    tileOffset = blinkTileOffsetHalf;
                    blinkAnimState = 4;
                    break;
                case 4:
                    tileOffset = blinkTileOffsetOpen;
                    blinkAnimState = 0;
                    break;
                default:
                    tileOffset = blinkTileOffsetOpen;
                    blinkAnimState = 0;
                    break;
            }



            uint8_t original_vbk = VBK_REG;
            VBK_REG = 0;

            uint8_t tile_index = 0;
            for (uint8_t row = 0; row < blinkHeight; row++) {
                for (uint8_t col = 0; col < blinkWidth; col++) {
                    uint8_t currentBlinkX = blinkStartX + col;
                    bool skipDraw = false;



                    if (currentScreen == MEMORY_SELECT && currentBlinkX <= memorySelectWindowWidth) {
                        skipDraw = true;
                    }

                    if (!skipDraw) {
                        set_bkg_tile_xy(currentBlinkX, blinkStartY + row, tileOffset + tile_index);
                    }
                    tile_index++;
                }
            }

            VBK_REG = original_vbk;

            blinkAnimCounter = 0;
        }
    }
}

