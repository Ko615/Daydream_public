#include "common.h"


static void truncateSSID(unsigned char* dest, uint8_t ssidIndex) {
    uint8_t ssidLen = strlen(ssids(ssidIndex));
    if (ssidLen > 16) {
        strncpy(dest, ssids(ssidIndex), 16);
        dest[16] = 212;
        dest[17] = '\0';
    } else {
        strcpy(dest, ssids(ssidIndex));
    }
}


void loadingssid() {

    char *sendSignal = "SSID";
    sendToESP(sendSignal);


    startBallAnimation();

    uint8_t delll = 0;
    uint8_t retry_counter = 0;
    uint8_t timeout_counter = 0;


    espExpectedSeqNo = 0;

    while (delll == 0) {
        readFromESP(buffer);


        if (handlePacketHeader(buffer)) {

            sendToESP("SSID");
            continue;
        }

        if (buffer[0] == 'S') {
            decode(buffer);
            delll = 1;


            stopBallAnimation();
        } else {
            if (buffer[0] != '\0') {
                drawTextJP(2, 7, buffer,3, TILE_MODE_STATIC);
            }

            retry_counter++;
            if (retry_counter > 10) {
                sendToESP(sendSignal);
                retry_counter = 0;
                timeout_counter++;
            }

            if (timeout_counter > 5) {
                unsigned char *error = {"Sfailed"};
                decode(error);


                stopBallAnimation();

                break;
            }
        }
        delay(100);
    }



    isKeyInputBanned = false;



    clearWindowArea(2, 6, 18, 15);
    for (uint8_t i = 0; i < num_ssids; i++) {
        unsigned char truncBuf[32];
        truncateSSID(truncBuf, i);
        drawTextJP(2, 6 + i, truncBuf, 1, TILE_MODE_STATIC);
    }
}


void writeToSsids(unsigned char* rawData) {
    uint8_t index = 0;
    uint8_t i = 1;
    uint8_t j = 0;

    do {
        if (rawData[i] == '\n') {
            if (index >= 10) {
                break;
            }

            if (rawData[i + 1] != '\n') {
                ssids(index)[j] = '\0';
                j = 0;
                index++;
            }
        } else {
            if (index < 11) {
                ssids(index)[j] = rawData[i];
                j++;
            }
        }
        i++;
    } while (rawData[i] != '\0');



    num_ssids = (index > 10) ? 10 : index;
}


void drawSelectedSSID() {
    clsBLK();
    setup_tile();

    drawHeader(uitexts(6), 0, TILE_MODE_STATIC);

    unsigned char truncBuf[32];
    truncateSSID(truncBuf, currentSelection);
    drawTextJP(1,2,truncBuf,3, TILE_MODE_STATIC);
    drawTextJP(1,3,uitexts(1),3, TILE_MODE_STATIC);

    blinker.x=TYPEINIX; blinker.y=TYPEINIY;
    blinker.x+=8*keyIdx;
    move_sprite(TYPEADLS,blinker.x,blinker.y);

    drawKeyBoard(ALPHABET);
    isOnKeyBoard=true;
}


void sendConnectingInfo(char* password){
    unsigned char s[128];
    strcpy(s, "WIFI");
    strcat(s, ssids(currentSelection));
    strcat(s, "\n");
    strcat(s, password);



    callWiFiConnectFromESP(s);
}
