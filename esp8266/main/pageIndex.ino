
#include "commwords.h"


StoryIndex current_story;







bool buildStoryIndex(uint16_t base_idx, uint8_t max_chunks) {
    if (ESP.getFreeHeap() < 4000) {
        Serial.println("Error: Insufficient memory for index building");
        return false;
    }


    LineStartPos* line_index = (LineStartPos*)malloc(sizeof(LineStartPos) * 600);
    if (line_index == NULL) return false;

    current_story.base_idx = base_idx;
    current_story.total_chunks = max_chunks;
    current_story.total_lines = 0;
    current_story.index_built = false;

    uint16_t current_line = 0;
    uint8_t* work_buf = (uint8_t*)malloc(1536);
    if (work_buf == NULL) {
        free(line_index);
        return false;
    }

    Serial.print("Building Index for base_idx: "); Serial.println(base_idx);

    for (uint8_t i = 0; i < max_chunks; i++) {

        if (i % 5 == 0) {
            Serial.println("BUSY...");
            Serial.write("BUSY\0", 5);
        }

        const char* utf8_text = loadTextdump(base_idx + i);
        if (utf8_text == NULL) break;


        uint16_t prep_len = 0;
        if (i > 0) {
            work_buf[0] = '\n';
            prep_len = 1;
        }
        parseJPto1byte(work_buf + prep_len, utf8_text, true);
        uint16_t text_len = strlen((char*)work_buf);


        uint16_t char_count = 0;
        uint16_t line_start_offset = 0;
        uint16_t pos = 0;


        if (current_line < 600) {
            line_index[current_line].chunk_idx = i;
            line_index[current_line].byte_offset = 0;
            current_line++;
        }

        while (pos < text_len) {
            uint8_t c = work_buf[pos];


            bool is_separator = false;
            if (c == 0x03 && pos + 1 < text_len && work_buf[pos + 1] == 0x03) {
                is_separator = true;
                pos += 2;
            } else if (c == '\n') {
                is_separator = true;
                pos += 1;
            }

            if (is_separator) {
                if (current_line < 600) {
                    line_index[current_line].chunk_idx = i;
                    line_index[current_line].byte_offset = pos;
                    current_line++;
                }
                char_count = 0;
                continue;
            }


            if (c == 254 || c == 255) {
                pos++;
                continue;
            }


            if (char_count >= 18) {
                if (current_line < 600) {
                    line_index[current_line].chunk_idx = i;
                    line_index[current_line].byte_offset = pos;
                    current_line++;
                }
                char_count = 0;

            }


            char_count++;
            pos++;
        }
    }

    current_story.total_lines = current_line;
    current_story.total_pages = (current_line + 11) / 12;


    for (uint8_t p = 0; p < current_story.total_pages && p < MAX_PAGES; p++) {
        uint16_t target_line = p * 12;
        current_story.pages[p].chunk_idx = line_index[target_line].chunk_idx;
        current_story.pages[p].byte_offset = line_index[target_line].byte_offset;
    }

    current_story.index_built = true;

    free(work_buf);
    free(line_index);

    Serial.print("Index built: ");
    Serial.print(current_story.total_lines); Serial.print(" lines, ");
    Serial.print(current_story.total_pages); Serial.println(" pages.");

    return true;
}


bool sendLineToGB(uint8_t page_no, uint8_t line_no, uint8_t* line_data, uint8_t* buff_7bit) {

    wrapdataTo7bit(buff_7bit, line_data);
    int encoded_len = strlen((char*)buff_7bit);


    char c_packet[256];
    memcpy(c_packet, "LINE", 4);


    sprintf(c_packet + 4, "%02X", page_no);
    sprintf(c_packet + 6, "%02X", line_no);
    sprintf(c_packet + 8, "%02X", (uint8_t)signal_classification(WiFi.RSSI()));


    memcpy(c_packet + 10, buff_7bit, encoded_len);
    c_packet[10 + encoded_len] = '\0';

    writetoGB(c_packet);


    bool isDataSent = false;
    unsigned long startTime = millis();
    while (!isDataSent) {
        if (millis() - startTime > 2000) return false;
        handleDataFromGameBoy();
        if (serialbuffer[0] != 0) {
            if (serialbuffer[0]=='T' && serialbuffer[1]=='S' &&
                serialbuffer[2]=='U' && serialbuffer[3]=='C') {
                isDataSent = true;
            } else if (serialbuffer[0]=='T' && serialbuffer[1]=='F' &&
                      serialbuffer[2]=='A' && serialbuffer[3]=='I' && serialbuffer[4]=='L') {
                nextEspSeqNo();
                writetoGB(c_packet);
                startTime = millis();
            } else if (serialbuffer[0]=='S' && serialbuffer[1]=='Y' &&
                      serialbuffer[2]=='N' && serialbuffer[3]=='C') {
                resetEspSeqNo();
                writetoGB(c_packet);
                startTime = millis();
            }
            serial_ini();
        }
        delay(10);
    }
    return true;
}


void sendPageToGB(uint16_t base_idx, uint8_t page_no, uint8_t chunks) {

    if (!current_story.index_built || current_story.base_idx != base_idx) {
        if (!buildStoryIndex(base_idx, chunks)) {
            char errorMsg[4] = {'E', API, MEMORY_LOW, 0};
            writetoGB(errorMsg);
            return;
        }
    }

    if (page_no >= current_story.total_pages) {
        writetoGB("PEND");
        return;
    }

    uint8_t* line_buf = (uint8_t*)malloc(64);
    uint8_t* work_buf = (uint8_t*)malloc(1536);
    uint8_t* buff_7bit = (uint8_t*)malloc(128);

    if (line_buf == NULL || work_buf == NULL || buff_7bit == NULL) {
        if (line_buf) free(line_buf);
        if (work_buf) free(work_buf);
        if (buff_7bit) free(buff_7bit);
        return;
    }

    uint8_t lines_sent = 0;
    uint8_t start_chunk = current_story.pages[page_no].chunk_idx;
    uint16_t start_offset = current_story.pages[page_no].byte_offset;

    for (uint8_t i = start_chunk; i < current_story.total_chunks && lines_sent < 12; i++) {
        const char* utf8_text = loadTextdump(base_idx + i);
        if (utf8_text == NULL) break;



        uint16_t prep_len = 0;
        if (i > 0) {
            work_buf[0] = '\n';
            prep_len = 1;
        }
        parseJPto1byte(work_buf + prep_len, utf8_text, true);
        uint16_t text_len = strlen((char*)work_buf);


        uint16_t pos = (i == start_chunk) ? start_offset : 0;
        uint16_t char_count = 0;
        uint8_t line_pos = 0;

        while (pos < text_len && lines_sent < 12) {
            uint8_t c = work_buf[pos];


            bool is_separator = false;
            uint8_t sep_len = 0;
            if (c == 0x03 && pos + 1 < text_len && work_buf[pos+1] == 0x03) {
                is_separator = true; sep_len = 2;
            } else if (c == '\n') {
                is_separator = true; sep_len = 1;
            }

            if (is_separator) {

                line_buf[line_pos] = '\0';
                if (!sendLineToGB(page_no, lines_sent, line_buf, buff_7bit)) {
                    goto cleanup;
                }
                lines_sent++;
                line_pos = 0;

                pos += sep_len;
                char_count = 0;
                continue;
            }


            if (c == 254 || c == 255) {
                if (line_pos < 60) {
                    line_buf[line_pos++] = c;
                }
                pos++;
                continue;
            }


            if (char_count >= 18) {
                line_buf[line_pos] = '\0';
                if (!sendLineToGB(page_no, lines_sent, line_buf, buff_7bit)) {
                    goto cleanup;
                }
                lines_sent++;
                line_pos = 0;
                char_count = 0;

                continue;
            }


            if (line_pos < 60) {
                line_buf[line_pos++] = c;
            }
            char_count++;
            pos++;
        }


        if (lines_sent < 12 && line_pos > 0) {
            line_buf[line_pos] = '\0';
            if (!sendLineToGB(page_no, lines_sent, line_buf, buff_7bit)) {
                goto cleanup;
            }
            lines_sent++;
            line_pos = 0;
        }
    }

    writetoGB("PEND");

cleanup:
    free(line_buf);
    free(work_buf);
    free(buff_7bit);
}


void sendStoryMetaToGB(uint16_t base_idx, uint8_t chunks) {
    if (!current_story.index_built || current_story.base_idx != base_idx) {
        if (!buildStoryIndex(base_idx, chunks)) {
            char errorMsg[4] = {'E', API, MEMORY_LOW, 0};
            writetoGB(errorMsg);
            return;
        }
    }


    char meta_packet[12];
    memcpy(meta_packet, "META", 4);
    sprintf(meta_packet + 4, "%02X", current_story.total_pages);
    sprintf(meta_packet + 6, "%04X", current_story.total_lines);
    meta_packet[10] = '\0';

    writetoGB(meta_packet);
}
