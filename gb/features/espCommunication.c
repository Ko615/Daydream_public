#include "common.h"


const char hexDigits[] = "0123456789ABCDEF";


void uint16ToHex4(uint16_t val, char *out) {
    out[0] = hexDigits[(val >> 12) & 0x0F];
    out[1] = hexDigits[(val >> 8) & 0x0F];
    out[2] = hexDigits[(val >> 4) & 0x0F];
    out[3] = hexDigits[val & 0x0F];
}

void uint8ToHex2(uint8_t val, char *out) {
    out[0] = hexDigits[(val >> 4) & 0x0F];
    out[1] = hexDigits[val & 0x0F];
}

uint8_t espExpectedSeqNo = 0;


uint16_t hexToUint(unsigned char* p, uint8_t len) {
    uint16_t val = 0;
    for (uint8_t i = 0; i < len; i++) {
        val <<= 4;
        if (p[i] >= '0' && p[i] <= '9') val |= (p[i] - '0');
        else if (p[i] >= 'A' && p[i] <= 'F') val |= (p[i] - 'A' + 10);
        else if (p[i] >= 'a' && p[i] <= 'f') val |= (p[i] - 'a' + 10);
    }
    return val;
}



uint8_t handlePacketHeader(unsigned char* buffer) {

    if (buffer[0] == 'P') {
        uint8_t receivedSeqNo = buffer[1] - '0';


        if (receivedSeqNo == (1 - espExpectedSeqNo)) {
            return 1;
        }


        uint8_t receivedChecksum = (uint8_t)hexToUint(buffer + 2, 2);



        uint8_t calculatedChecksum = 0;
        uint16_t i = 0;
        while (buffer[i + 4] != '\0') {
            calculatedChecksum += buffer[i + 4];
            i++;
        }

        if (receivedChecksum != calculatedChecksum) {


            return 2;
        }


        espExpectedSeqNo = 1 - espExpectedSeqNo;



        i = 0;
        while (buffer[i + 4] != '\0') {
            buffer[i] = buffer[i + 4];
            i++;
        }
        buffer[i] = '\0';
    }
    return 0;
}

void readFromESP(unsigned char * result) {
    uint16_t i = 0;
    uint16_t safety_counter = 0;
    result[0] = *fromESP;
    do {

        if (safety_counter++ > 2000) {
            result[i] = '\0';
            break;
        }
        uint8_t burn_a_few_cycles = i*i*i;
        result[i] = *fromESP;
    } while (result[i++] != '\0' && i < 255);
    result[255] = '\0';
}

void sendToESP(unsigned char * s) {
    unsigned char * i = s;
    do {
        uint8_t burn_a_few_cycles;

        *toESP = *i;
        for (burn_a_few_cycles = 0; burn_a_few_cycles < 1; burn_a_few_cycles++) {

        }
        *toESP = *i;
        for (burn_a_few_cycles = 0; burn_a_few_cycles < 3; burn_a_few_cycles++) {

        }
    } while (*(i++) != '\0');
}

void sendtoESPwithHeader(char* input, char* header) {


    memset(buffer, 0, 256);
    strcpy(buffer, header);
    strcat(buffer, input);
    sendToESP(buffer);
}



uint8_t espRetryTick(uint8_t *counter, uint8_t *counter_timeout,
                     uint8_t counter_limit, uint8_t timeout_limit,
                     uint8_t dly,
                     char *resend_args, char *resend_header,
                     char *fail_signal,
                     uint16_t received_bytes) {

    if (!memcmp(buffer, "BUSY", 4)) {
        *counter = 0;
        *counter_timeout = 0;
        delay(dly);
        wait_vbl_done();
        return 1;
    }

    (*counter)++;
    if (*counter > counter_limit) {
        if (received_bytes == 0) {
            sendtoESPwithHeader(resend_args, resend_header);
        } else {
            sendToESP(fail_signal);
        }
        *counter = 0;
        (*counter_timeout)++;
    }
    if (*counter_timeout > timeout_limit) {
        sendToESP("SYNC");
        delay(100);
        *counter_timeout = 0;
        *counter = 0;
        delay(dly);
        wait_vbl_done();
        return 3;
    }
    delay(dly);
    wait_vbl_done();
    return 0;
}


void writeToUITexts(unsigned char* rawData) {

    memset(uitext_loaded, 0, sizeof(uitext_loaded));


    uint8_t index = 0;
    uint16_t i = 0;
    uint8_t j = 0;
    num_uitexts = 0;

    do {
        if (rawData[i] == '\n') {

            if (index >= UITEXT_MAX_COUNT) {
                break;
            }

            uitexts(index)[j] = '\0';
            j = 0;
            index++;
            num_uitexts = index;

        } else if (rawData[i] != '\0') {

            if (index < UITEXT_MAX_COUNT && j < UITEXT_MAX_LENGTH - 1) {
                uitexts(index)[j] = rawData[i];
                j++;
            }
        }

        i++;
    } while (rawData[i] != '\0' && i < 800);


    if (j > 0 && index < UITEXT_MAX_COUNT) {
        uitexts(index)[j] = '\0';
        num_uitexts = index + 1;
    }
}

    void getTextFromESP(uint16_t idx, uint8_t use_ui_buffer) {
    char *sendSignal = "GTXR";



    char idxx[3];
    idxx[0] = (char)((idx & 0x7F) | 0x80);
    idxx[1] = (char)(((idx >> 7) & 0x7F) | 0x80);
    idxx[2] = '\0';
    sendtoESPwithHeader(idxx,sendSignal);



    unsigned char* target_buffer;
    uint16_t buffer_size;

    if (use_ui_buffer) {
        target_buffer = data_loaded;
        buffer_size = sizeof(data_loaded);
    } else {
        target_buffer = text_loaded;
        buffer_size = sizeof(text_loaded);
    }

    text_loader_header = 0;
    memset(target_buffer, 0, buffer_size);


    startBallAnimation();

    uint8_t delll = 0;
    uint8_t counter = 0;
    uint8_t counter_timeout = 0;
    uint8_t current_delay = 20;


    espExpectedSeqNo = 0;

    while (delll == 0) {
        readFromESP(buffer);


        uint8_t headerResult = handlePacketHeader(buffer);
        if (headerResult == 1) {

            sendToESP("TSUC");
            continue;
        } else if (headerResult == 2) {

            current_delay = 50;
            sendToESP("TFAIL");
            continue;
        }

        if (!memcmp(buffer, "TEND", 4)) {

            target_buffer[text_loader_header] = '\0';

            if (use_ui_buffer == 1) writeToUITexts(target_buffer);
            delll = 1;


            stopBallAnimation();

        } else if (buffer[0] == 'T') {

            decode(buffer);







            uint8_t *decoded_ptr = buffer + 4;
            uint8_t i = 0;
            while(decoded_ptr[i] != '\0' && text_loader_header < buffer_size - 1) {
                target_buffer[text_loader_header++] = decoded_ptr[i++];
            }

            sendToESP("TSUC");

            counter = 0;
            counter_timeout = 0;
            current_delay = 20;

        } else if (buffer[0] == 'E') {


            if (buffer[1] == NAME) {
                continue;
            }
            decode(buffer);
            delll = 1;


            stopBallAnimation();
        } else {
            if (buffer[0] != '\0' && memcmp(buffer, "BUSY", 4)) {
                current_delay = 50;
                sendtoESPwithHeader(idxx,sendSignal);
            }
        }

        uint8_t tick = espRetryTick(&counter, &counter_timeout, 20, 3,
                                     current_delay, idxx, sendSignal, "TFAIL",
                                     text_loader_header);
        if (tick == 1) continue;
        if (tick == 3) {
            text_loader_header = 0;
            memset(target_buffer, 0, buffer_size);
            sendtoESPwithHeader(idxx, sendSignal);
        }
    }
}

void getDataFromESP(char idx, char dtype) {
    loader_header = 0;

    unsigned char* target_buffer;
    uint16_t buffer_size;

    switch(dtype) {
        case DATA_TYPE_TILE:
            target_buffer = data_loaded;
            buffer_size = sizeof(data_loaded);
            memset(data_loaded, 0, buffer_size);
            break;
        case DATA_TYPE_MAP:
            target_buffer = data_loaded;
            buffer_size = sizeof(data_loaded);
            memset(data_loaded, 0, buffer_size);
            break;
        case DATA_TYPE_MUSIC:
            target_buffer = music_loaded;
            buffer_size = sizeof(music_loaded);
            memset(music_loaded, 0, buffer_size);
            break;
        default:
            return;
    }


    char *sendSignal = "GDAT";
    char idxx[3] = { dtype, idx, '\0' };
    sendtoESPwithHeader(idxx, sendSignal);


    delay(5);





    if (!(idx == 1 && dtype == DATA_TYPE_TILE)) {
        startBallAnimation();
    } else {
        isESPCommunicating = true;
    }

    uint8_t delll = 0;
    uint8_t counter = 0;
    uint8_t counter_timeout = 0;
    uint8_t current_delay = 20;


    espExpectedSeqNo = 0;

    while (delll == 0) {
        readFromESP(buffer);


        uint8_t headerResult = handlePacketHeader(buffer);
        if (headerResult == 1) {
            sendToESP("DSUC");
            continue;
        } else if (headerResult == 2) {

            current_delay = 50;
            sendToESP("DFAL");
            continue;
        }

        if (buffer[0] == 'D') {

            uint8_t data_size = getTileDataChunkSize(buffer);

            decode(buffer);




            uint8_t i = 0;
            while(i<data_size && loader_header < buffer_size) {
                target_buffer[loader_header++] = buffer[i++];
            }

            sendToESP("DSUC");

            counter = 0;
            counter_timeout = 0;
            current_delay = 20;
        } else if (buffer[0] == 'E') {
            delll = 1;


            stopBallAnimation();

            return;
        } else if(buffer[0] == 'T'){
            decode(buffer);
            drawTextJP(1,6,text_loaded,3, TILE_MODE_NORMAL);
        }

        uint8_t tick = espRetryTick(&counter, &counter_timeout, 20, 3,
                                     current_delay, idxx, sendSignal, "DFAL",
                                     loader_header);
        if (tick == 1) continue;
        if (tick == 3) {
            loader_header = 0;
            memset(target_buffer, 0, buffer_size);
            sendtoESPwithHeader(idxx, sendSignal);
        }
    }


    stopBallAnimation();

    delay(200);
}




void callWiFiConnectFromESP(char* ssid_password) {
    sendToESP(ssid_password);


    startBallAnimation();

    uint8_t done = 0;


    espExpectedSeqNo = 0;


    delay(100);
    readFromESP(buffer);
    handlePacketHeader(buffer);


    if (memcmp(buffer, "WAIT", 4)) {

        sendToESP(ssid_password);
        delay(100);
    }

    while (done == 0) {
        delay(500);


        sendToESP("WCHK");
        delay(100);
        readFromESP(buffer);


        uint8_t headerResult = handlePacketHeader(buffer);
        if (headerResult != 0) {


            continue;
        }

        if (buffer[0] == 'E' && buffer[1] == WIFI) {

            decode(buffer);
            done = 1;
            stopBallAnimation();


            if (errorCode[1] == SUCCESS && currentMonth == 0) {
                for (uint8_t retry = 0; retry < 3 && currentMonth == 0; retry++) {
                    delay(2000);
                    sendToESP("WCHK");
                    delay(100);
                    readFromESP(buffer);
                    if (handlePacketHeader(buffer) == 0 && buffer[0] == 'E' && buffer[1] == WIFI) {
                        decode(buffer);
                    }
                }
            }
        } else if (!memcmp(buffer, "WAIT", 4)) {

        } else if (buffer[0] != '\0') {

        }

        wait_vbl_done();
    }
}






void callAPIFromESP(char* message, char* header) {
    char *resendSignal;
    uint8_t expected_response_code;


    if (header[0] == 'T') {
        resendSignal = "ARES";
        expected_response_code = API;
    } else if (header[0] == 'N') {
        resendSignal = "NRES";
        expected_response_code = NAME;
    } else {
        resendSignal = "ARES";
        expected_response_code = API;
    }

    sendtoESPwithHeader(message, header);


    text_loader_header = 0;
    memset(text_loaded, 0, sizeof(text_loaded));


    if (!ballAnimEnabled) {
        startBallAnimation();
    }

    uint8_t done = 0;
    uint8_t poll_counter = 0;
    uint8_t resend_counter = 0;
    uint8_t request_started = 0;


    espExpectedSeqNo = 0;

    while (done == 0) {

        delay(30);
        wait_vbl_done();

        readFromESP(buffer);


        uint8_t headerResult = handlePacketHeader(buffer);
        if (headerResult == 1) {

            sendToESP("TSUC");
            continue;
        } else if (headerResult == 2) {




            sendToESP("TFAIL");
            continue;
        }


        if (!memcmp(buffer, "TEND", 4)) {
            text_loaded[text_loader_header] = '\0';
            done = 1;
            errorCode[0] = API;
            errorCode[1] = SUCCESS;
            stopBallAnimation();

        } else if (buffer[0] == 'T') {

            decode(buffer);


            uint8_t *decoded_ptr = buffer + 4;
            uint8_t i = 0;
            while(decoded_ptr[i] != '\0' && text_loader_header < sizeof(text_loaded) - 1) {
                text_loaded[text_loader_header++] = decoded_ptr[i++];
            }
            sendToESP("TSUC");
            poll_counter = 0;
            resend_counter = 0;
            request_started = 1;
        } else if (!memcmp(buffer, "BUSY", 4)) {

            poll_counter = 0;
            resend_counter = 0;
            request_started = 1;
        } else if (buffer[0] == 'E') {
            decode(buffer);
            if (buffer[1] == expected_response_code) {
                done = 1;


                if (expected_response_code == NAME && currentScreen == VERIFYING_USERNAME) {
                    stopBallAnimation();

                    if (errorCode[1] == SUCCESS) {
                        isKeyInputBanned = 0;
                        timeCounter++;
                        fadeOut(4, 0);


                        delay(100);
                        readFromESP(buffer);
                        memset(buffer, 0, sizeof(buffer));

                        fadeIn(4, 0);

                        switchScreen(GREETING);
                    } else if (errorCode[1] == FAILURE) {
                        isKeyInputBanned = 0;
                        clearScreenArea(1, 5, 18, 5, 255);
                        drawTextJP(1,5,uitexts(32),3, TILE_MODE_STATIC);
                        delay(1000);
                        switchScreen(PLAYER_NAME_INPUT);
                    }
                }
            } else if (buffer[1] == DEBUG) {

                request_started = 1;
                poll_counter = 0;
            } else if (buffer[1] == WIFI && buffer[2] == DISCONNECTED) {
                done = 1;
                ballAnimEnabled = false;
                set_bkg_tile_xy(ballAnimX, ballAnimY, 0);
            }
        } else if (buffer[0] == '\0') {

            poll_counter++;

            if (poll_counter > 60) {
                poll_counter = 0;
                resend_counter++;

                if (request_started) {

                    if (text_loader_header > 0) {
                        sendToESP("TFAIL");
                    } else {
                        sendToESP(resendSignal);
                    }
                } else {

                    sendtoESPwithHeader(message, header);
                }


                if (resend_counter > 3) {
                    sendToESP("SYNC");
                    delay(100);
                    sendtoESPwithHeader(message, header);
                    resend_counter = 0;
                    poll_counter = 0;
                }
            }
        } else {
            if (request_started) {
                sendToESP(resendSignal);
            }
        }
    }
}


bool getStoryMetaFromESP(uint16_t idx, uint8_t chunks) {
    char *header = "GMTA";

    char idxx[7];
    uint16ToHex4(idx, idxx);
    uint8ToHex2(chunks, idxx + 4);
    idxx[6] = '\0';
    sendtoESPwithHeader(idxx, header);

    startBallAnimation();
    uint8_t counter = 0;
    uint8_t counter_timeout = 0;
    espExpectedSeqNo = 0;

    while (1) {
        readFromESP(buffer);
        uint8_t res = handlePacketHeader(buffer);
        if (res == 1) continue;
        if (res == 2) { sendToESP("TFAIL"); continue; }

        if (!memcmp(buffer, "META", 4)) {

            total_pages = (uint8_t)hexToUint(buffer + 4, 2);
            total_lines = hexToUint(buffer + 6, 4);
            stopBallAnimation();
            return true;
        } else if (buffer[0] == 'E' && buffer[1] == API && buffer[2] == MEMORY_LOW) {
            stopBallAnimation();
            return false;
        }

        uint8_t tick = espRetryTick(&counter, &counter_timeout, 30, 5,
                                     20, idxx, header, "TFAIL", 0);
        if (tick == 1) continue;
        if (tick == 3) {
            sendtoESPwithHeader(idxx, header);
        }
    }
}




static bool getPageGeneric(uint16_t idx, uint8_t page, uint8_t chunks,
                    unsigned char* dest, uint16_t dest_size,
                    uint16_t* write_pos, bool update_wifi) {
    char *header = "GPAG";
    char args[9];
    uint16ToHex4(idx, args);
    uint8ToHex2(page, args + 4);
    uint8ToHex2(chunks, args + 6);
    args[8] = '\0';
    sendtoESPwithHeader(args, header);

    uint8_t lines_received = 0;
    uint8_t counter = 0;
    uint8_t counter_timeout = 0;
    espExpectedSeqNo = 0;

    while (1) {
        readFromESP(buffer);
        uint8_t res = handlePacketHeader(buffer);
        if (res == 1) { sendToESP("TSUC"); continue; }
        if (res == 2) { sendToESP("TFAIL"); continue; }

        if (!memcmp(buffer, "PEND", 4)) {
            if (update_wifi) stopBallAnimation();
            return true;
        } else if (!memcmp(buffer, "LINE", 4)) {
            wrapdataTo8bit(buffer + 10, buffer + 10);


            if (update_wifi) {
                wifi_signal_strength = (uint8_t)hexToUint(buffer + 8, 2);
                wifi_sprite_update_needed = true;
            }

            uint8_t *data = buffer + 10;
            uint8_t i = 0;
            while (data[i] != '\0' && *write_pos < dest_size - 2) {
                dest[(*write_pos)++] = data[i++];
            }
            dest[(*write_pos)++] = '\0';
            lines_received++;
            sendToESP("TSUC");
            counter = 0;
            counter_timeout = 0;
        }

        uint8_t tick = espRetryTick(&counter, &counter_timeout, 30, 5,
                                     20, args, header, "TFAIL",
                                     (uint16_t)lines_received);
        if (tick == 1) continue;
        if (tick == 3) {
            memset(dest, 0, dest_size);
            *write_pos = 0;
            lines_received = 0;
            sendtoESPwithHeader(args, header);
        }
    }
}


bool getPageToBuffer(uint16_t idx, uint8_t page, uint8_t chunks, uint16_t* write_pos) {
    return getPageGeneric(idx, page, chunks, data_loaded, sizeof(data_loaded), write_pos, false);
}


bool storeAllPagesToDataLoaded(uint16_t idx, uint8_t chunks) {
    if (!getStoryMetaFromESP(idx, chunks)) return false;

    memset(data_loaded, 0, sizeof(data_loaded));
    uint16_t write_pos = 0;
    startBallAnimation();

    for (uint8_t p = 0; p < total_pages; p++) {
        if (!getPageToBuffer(idx, p, chunks, &write_pos)) {
            stopBallAnimation();
            return false;
        }
    }

    dataLoadedUsedBytes = write_pos;
    loadedRowCount = total_lines;
    stopBallAnimation();
    return true;
}


bool getPageFromESP(uint16_t idx, uint8_t page, uint8_t chunks) {
    memset(page_buffer, 0, sizeof(page_buffer));
    uint16_t buf_pos = 0;
    startBallAnimation();
    return getPageGeneric(idx, page, chunks, page_buffer, sizeof(page_buffer), &buf_pos, true);
}


void decode(unsigned char* rawData) {
    uint8_t i = 0;


    switch(rawData[0]) {
        case'S':
            wrapdataTo8bit(rawData + 1, rawData + 1);
            writeToSsids(rawData);
            break;

        case 'D':
            {


                wrapTileDataTo8bit(rawData, rawData);

            }
            break;

        case 'T':
            {


                wrapdataTo8bit(rawData + 4, rawData + 4);
            }
            break;

        case 'E':
            errorCode[0]=rawData[1];
            errorCode[1]=rawData[2];


            if(errorCode[0]==WIFI && errorCode[1]==SUCCESS && rawData[3] != '\0') {
                wifi_signal_strength = rawData[3];
                wifi_connected = true;
                wifi_sprite_update_needed = true;

                if (rawData[4] != '\0') {
                    currentMonth = (uint8_t)rawData[4];
                    if (rawData[5] != '\0') currentDay = (uint8_t)rawData[5];
                }
            }


            if(errorCode[0]==API && errorCode[1]==SUCCESS) {

                if (rawData[3] != '\0') {
                    wifi_signal_strength = rawData[3];
                    wifi_sprite_update_needed = true;
                }


                if (rawData[4] != '\0') {

                    wrapdataTo8bit(rawData + 4, rawData + 4);
                    uint8_t *decoded_ptr = rawData + 4;

                    i = 0;
                    while(decoded_ptr[i] != '\0' && i < sizeof(text_loaded) - 1) {
                        text_loaded[i] = decoded_ptr[i];
                        i++;
                    }
                    text_loaded[i] = '\0';
                }
            }


            if(errorCode[0]==WIFI && errorCode[1]==DISCONNECTED) {

                if(currentScreen != WIFI_DISCONNECTED && currentScreen != VERIFYINGSSID && currentScreen != VERIFYING_USERNAME) {
                    savedScreenBeforeDisconnect = currentScreen;
                }
                isWiFiCut=true;
            }
            break;
    }
}
