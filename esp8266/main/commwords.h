#ifndef COMMWORDS_H
#define COMMWORDS_H

#include <stdint.h>

#define TALK 3
#define WIFI_CONNECT 4
#define LIST_ANSWERS 5
#define GIVEMESSIDS 6
#define GIVEMETEXT 7
#define GIVEMEGENERATEDTEXT 8

#define DATA_TYPE_TILE  'T'
#define DATA_TYPE_MAP   'M'
#define DATA_TYPE_MUSIC 'S'

#define WIFI 7
#define API 8
#define NAME 9

#define SUCCESS 1
#define FAILURE 2
#define DISCONNECTED 3
#define DEBUG 4

#define MEMORY_LOW 4

struct APIResponse {
    char answer[512];
    int message_count;
    bool success;
};


struct ChatSession {
    char conversation_id[41];
    char user_id[41];
    int message_count;
    bool success;
    bool is_active;
};


typedef struct {
    uint8_t  chunk_idx;
    uint16_t byte_offset;
} PageStartPos;


typedef struct {
    uint8_t  chunk_idx;
    uint16_t byte_offset;
} LineStartPos;

#define MAX_PAGES 50
typedef struct {
    uint16_t base_idx;
    uint8_t  total_chunks;
    uint8_t  total_pages;
    uint16_t total_lines;
    PageStartPos pages[MAX_PAGES];
    bool     index_built;
} StoryIndex;


extern char serialbuffer[256];
extern int serialIndex;


extern char esp_rx_buf[512];
extern volatile int esp_rx_buf_idx;


#ifdef __cplusplus
uint8_t* parseJPto1byte(uint8_t* buffer, const char* text, bool expandUser = true);
uint8_t* wrapdataTo7bit(uint8_t* buffer, uint8_t* data);
uint8_t* wrapTileDataTo7bit(uint8_t* buffer, uint8_t* data, int size);
#endif

int getTextDumpSize();
const char* loadTextdump(int idx);
void setLanguage(uint8_t lang);
uint8_t getCurrentLanguage();
void dataSizeListIni();
int getTileDataDumpSize();
int getMapDataDumpSize();
int getTileDataSize(int idx);
int getMapDataSize(int idx);
const uint8_t* loadTileDatadump(int idx);
const uint8_t* loadMapDatadump(int idx);
const uint8_t* loadMusicDatadump(int idx);

#endif