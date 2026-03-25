#ifndef COMMON_H
#define COMMON_H

#include <string.h>
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdbool.h>
#include <stdint.h>
#include <gb/metasprites.h>
#include <stdlib.h>
#include <stddef.h>

#include <gb/gbdecompress.h>



typedef unsigned char UBYTE;


extern const char hexDigits[];


void uint16ToHex4(uint16_t val, char *out);
void uint8ToHex2(uint8_t val, char *out);





#define DATA_TYPE_TILE  'T'
#define DATA_TYPE_MAP   'M'
#define DATA_TYPE_MUSIC 'S'


#define MAX_PATTERN_TOTAL  2048


#define TILE_MODE_NORMAL 0
#define TILE_MODE_STATIC 1


#define WIFI_SPRITE_ID 1
#define WIFI_DISCONNECTED_TILE 12


#define BALL_ANIM_SPRITE_ID 10
#define SESSION_SPRITE_ID 7
#define SESSION_SPRITE_TILE 27


#define ILLUST_POS_X 9
#define ILLUST_POS_Y 1
#define ILLUST_WIDTH 10
#define ILLUST_HEIGHT 9
#define ILLUST_TILE_START 0
#define ILLUST_TILE_COUNT 100


#define WIFI 7
#define API 8
#define NAME 9


#define SUCCESS 1
#define FAILURE 2
#define DISCONNECTED 3
#define DEBUG 4


#define TXTLENPL 19
#define BYTES_PER_TILE 16


#define TYPEINIX 56
#define TYPEINIY 40


#define TXTSTRT_NORMAL 100
#define TXTSMAX_NORMAL 238


#define TXTSTRT_STATIC 1
#define TXTSMAX_STATIC 210


#define KATAKANA_OFFSET 0x37

#define MAX_CHARS 18
#define MAX_BYTES                                                              \
  39
#define DISPLAY_ROWS 12

#define BKG_ATTR_BANK1   0x08


#define colorpaletteCGBPal0c0 29624
#define colorpaletteCGBPal0c1 24302
#define colorpaletteCGBPal0c2 18758
#define colorpaletteCGBPal0c3 32767

#define colorpaletteCGBPal1c0 32767
#define colorpaletteCGBPal1c1 26425
#define colorpaletteCGBPal1c2 6428
#define colorpaletteCGBPal1c3 18758

#define colorpaletteCGBPal2c0 6342
#define colorpaletteCGBPal2c1 26425
#define colorpaletteCGBPal2c2 6428
#define colorpaletteCGBPal2c3 32767

#define colorpaletteCGBPal3c0 29624
#define colorpaletteCGBPal3c1 24302
#define colorpaletteCGBPal3c2 18758
#define colorpaletteCGBPal3c3 18758

#define colorpaletteCGBPal4c0 24302
#define colorpaletteCGBPal4c1 6428
#define colorpaletteCGBPal4c2 18758
#define colorpaletteCGBPal4c3 32767

#define colorpaletteCGBPal5c0 32767
#define colorpaletteCGBPal5c1 6428
#define colorpaletteCGBPal5c2 6428
#define colorpaletteCGBPal5c3 18758

#define colorpaletteCGBPal6c0 32767
#define colorpaletteCGBPal6c1 18758
#define colorpaletteCGBPal6c2 6428
#define colorpaletteCGBPal6c3 18758




enum ScreenState {
    LOGO_SEQUENCE,
    OPENING,
    LANGUAGE_SELECT,
    SSID_LIST,
    SELECTEDSSID,
    VERIFYINGSSID,
    PLAYER_NAME_INPUT,
    VERIFYING_USERNAME,
    GREETING,
    MEMORY_SELECT,
    SESSION,
    SESSION_TALK,
    SELECT_TALK,
    MEMORY_INFORMATION,
    VOTE_NAME_INPUT,
    ENDING,
    STAFF_ROLL,
    MENU,
    WIFI_DISCONNECTED
};

enum EndingType {
    ENDING_NONE,
    ENDING_BAD,
    ENDING_NORMAL,
    ENDING_TRUE
};

extern enum EndingType endingType;


#define HIRAGANA 0
#define KATAKANA 1
#define ALPHABET 2
#define NUMERIC 3


static const uint8_t maxSumTable[] = {8, 16, 24, 32};
#define getMaxSum(count) (maxSumTable[(count) < 4 ? (count) : 3])


#define KEYWDTH 10
#define KEYHGT 6
#define KEYSTX 16
#define KEYSTY 80
#define TYPEADLS 13
#define TXTSPRFRM 15
#define TXTSPRTO 30

#include "../../esp8266/main/commwords.h"


uint8_t selectFlug = 0;
uint8_t ArrowX = 0;
uint8_t ArrowY = 0;
uint8_t currentSelection = 0;
bool isOnKeyBoard = false;
uint8_t keyIdx = 0;
unsigned char keyboardInput[120];


unsigned char buffer[256];
const unsigned char * const fromESP = (unsigned char *)0x7ffe;
unsigned char * const toESP = (unsigned char *)0x7fff;


uint8_t endTextX = 0;
uint8_t endTextY = 0;



unsigned char data_loaded[1600];
unsigned char text_loaded[512];
unsigned char page_buffer[350];
unsigned char uitext_loaded[800];


uint8_t *getRowPtr(uint8_t target_row);


unsigned char music_loaded[2048];
uint16_t loader_header = 0;
uint16_t text_loader_header = 0;


#define STORY_TEXTDUMP_START_IDX 83

#define STORY_SCROLL_FETCH_LIMIT 6
uint16_t baseIdx;
uint8_t storyMaxCount = 40;
uint8_t nextBatchStartIdx = 0;
uint8_t storyLoadedCount = 0;
uint16_t storyCombinedLength = 0;
bool isStoryPagingEnabled = false;
bool isPageIndexEnabled = false;

uint8_t storyDisplayPageCount = 0;


volatile uint8_t SpriteFrameCounter = 0;
volatile bool SpriteVisible = false;
volatile uint8_t BKGFrameCounter = 0;
bool BlinkerEnabled = true;


#define BALL_ANIM_SPEED 5
volatile uint8_t ballAnimCounter = 0;
volatile uint8_t ballAnimFrame = 0;
volatile bool ballAnimEnabled = false;
volatile uint8_t ballAnimX = 0;
volatile uint8_t ballAnimY = 0;


#define BLINK_ANIM_SPEED 3
volatile uint8_t blinkAnimCounter = 0;
volatile uint8_t blinkAnimState = 0;
volatile uint8_t blinkWaitCounter = 0;
volatile uint8_t blinkWaitTarget = 0;
volatile bool blinkAnimEnabled = false;


volatile uint8_t blinkStartX = 2;
volatile uint8_t blinkStartY = 2;
volatile uint8_t blinkWidth = 6;
volatile uint8_t blinkHeight = 2;
volatile uint8_t blinkTileOffsetOpen = 61;
volatile uint8_t blinkTileOffsetHalf = 73;
volatile uint8_t blinkTileOffsetClosed = 85;


int8_t cachedCharacterIllustIndex = -1;
bool staticModeExecutedSinceLastIllust = false;

volatile uint16_t greeting_status = 83;


volatile uint8_t wifi_signal_strength = 2;
volatile bool wifi_sprite_update_needed = false;
volatile bool wifi_connected = false;



uint8_t loadedRowCount = 0;
uint16_t dataLoadedUsedBytes = 0;


enum ScreenState currentScreen = OPENING;

const uint8_t *currentTextGlobal = 0;
uint8_t *currentTextPos = 0;
uint8_t pageCount = 0;


bool checkKeyBoardPhase = true;
bool isKeyInputBanned = false;

uint8_t keyboard_language = ALPHABET;
uint8_t displayIdx = 0;


uint8_t joypadState;
uint8_t errorCode[3] = {0,0,0};
bool isWiFiCut = false;
bool isESPCommunicating = false;
enum ScreenState savedScreenBeforeDisconnect = SESSION;
bool shouldRestoreText = false;
bool isSavedTextProtected = false;
bool isVotingStarted = false;
uint16_t voteTimeCounter = 0;
bool isSilentStarted = false;
uint16_t currentStartRow = 0;



uint8_t sprADDR = 0;
bool isDakutenResetSuppressed = false;
bool needTimeUpdateFade = false;
bool openingBlinkEnabled = false;


uint8_t lastTileIndex_NORMAL = TXTSTRT_NORMAL;
uint8_t lastTileIndex_STATIC = TXTSTRT_STATIC;
uint8_t lastSprAddr_text = 0;
uint8_t preservedHeaderSprCount = 0;
uint8_t lastSprAddr_keyboard = 0;
uint8_t nameBuf[16];
uint8_t votedNameBuf[8];




volatile uint8_t currentHour = 21;
volatile uint8_t currentMinute = 20;
volatile uint16_t timeCounter = 0;
volatile uint8_t currentMonth = 0;
volatile uint8_t currentDay = 0;
int8_t headerDateOffset = -1;
bool skipTimeCounterAdvance = false;
uint16_t lastTextIndex = 1;
uint8_t drawSessionCallCount = 0;
bool isDebateInputDisplayed = false;
uint8_t sessionAButtonCount = 0;
unsigned char savedText[256] = {0};
char timeStr[8];
char dateStr[6];


uint8_t total_pages = 0;
uint16_t total_lines = 0;
uint8_t current_page = 0;


typedef struct SpriteNorm{
    uint8_t ID;
    int8_t row;
    int8_t col;
    uint8_t x;
    uint8_t y;
} SpriteNorm;

typedef struct Blinker{
    uint8_t ID;
    uint8_t x;
    uint8_t y;
    uint8_t len;
} Blinker;

Blinker blinker = {TYPEADLS,0,0,100};
SpriteNorm arrow = {4,0,0,KEYSTX,KEYSTY};


uint8_t setCount = 0;
uint8_t isMenuFlug = 0;
uint8_t staffrollFlug =0;

uint8_t characterNumbers[5] = {0, 0, 0, 0, 0};
uint8_t initialCharacterNumbers[5] = {0, 0, 0, 0, 0};
uint16_t logNumbers[10] = {123, 118, 600, 60, 660, 60, 720, 60, 780, 61};
uint8_t logNumbersCount = 0;
unsigned char playerName[32];
uint8_t currentMemoryIndex = 0;
uint8_t memoryNumbers[32];
uint8_t memoryNumbersCount = 0;
uint8_t isFirstMemoryCall = 1;
uint8_t memorySelectWindowWidth = 0;
uint8_t setLang = 0;


unsigned char debateInput[64];



#define SSID_MAX_LENGTH 32

#define ssids(i) (&text_loaded[(i) * SSID_MAX_LENGTH])
uint8_t num_ssids = 10;
const uint8_t ssidsPerPage = 11;


#define UITEXT_MAX_LENGTH 20
#define UITEXT_MAX_COUNT 40

#define uitexts(i) (&uitext_loaded[(i) * UITEXT_MAX_LENGTH])
uint8_t num_uitexts = 0;


void startBallAnimation(void);
void stopBallAnimation(void);


void handleSelectionInput(const uint8_t x, const uint8_t y, uint8_t joypadState);

void readFromESP(unsigned char*);
void sendToESP(unsigned char*);
uint8_t handlePacketHeader(unsigned char* buffer);
extern uint8_t espExpectedSeqNo;
void switchScreen(enum ScreenState newScreen);
extern void writeToSsids(unsigned char*);
extern void loadingssid(void);
extern void drawSsidList(void);
extern void sendConnectingInfo(char*);
void handleStagesInput(uint8_t);
void handleOpeningInput(uint8_t js);
void handlePlayerNameInput(uint8_t js);
void decode(unsigned char*);
void writeToUITexts(unsigned char* rawData);
void getTextFromESP(uint16_t idx, uint8_t use_ui_buffer);
void callWiFiConnectFromESP(char* ssid_password);
void callAPIFromESP(char* message, char* header);
void drawTextJP(const uint8_t x, const uint8_t y, const uint8_t *text, uint8_t palette, uint8_t mode);

void debugSE(void);
void characterDisplaySE(void);

void getDataFromESP(char idx, char dtype);
bool getStoryMetaFromESP(uint16_t idx, uint8_t chunks);
bool getPageFromESP(uint16_t idx, uint8_t page, uint8_t chunks);
bool storeAllPagesToDataLoaded(uint16_t idx, uint8_t chunks);


void drawKeyboardSegment(uint8_t language);
void drawOpening(void);
void drawGreeting(void);
void drawLanguageSelect(void);

void sendtoESPwithHeader(char* input, char* header);

void drawSession(void);
void drawWifiDisconnected(void);
void handleWifiDisconnected(uint8_t js);
void drawEncodedNumber(uint8_t x, uint8_t y, uint8_t number, uint8_t palette, uint8_t mode);
void drawEncodedTimeString(uint8_t x, uint8_t y, const char *timeStr, uint8_t palette, uint8_t mode);


void fillPalette(uint8_t startX, uint8_t startY, uint8_t endX, uint8_t endY, uint8_t palette);
void vbl_interrupt_handler(void);
void processESPResponse(void);
extern void drawSelectedSSID(void);


void setup_tile(void);
void setup_tile_static(void);
void setup_palettes(void);
extern const UINT16 fade_step_0[32];
void setup_interrupts(void);
void dakuTenSetup(void);


void drawtalkWindow(void);
void clearScreenArea(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t tile);

void drawWindowTxt();
void hideTextSprites();
void drawTextMod(const uint8_t x, const uint8_t y, const uint8_t Code, uint8_t palette);
void hideKANA();
void clearSpriteArea(uint8_t areaX, uint8_t areaY, uint8_t areaWidth, uint8_t areaHeight);
void updateArrowPosition(const uint8_t x, const uint8_t y);


void handleGreetingInput(uint8_t js);

void handleSessionInput(uint8_t js);
void handleSessionTalkInput(uint8_t js);
void handleMemoryInformationInput(uint8_t js);
void handleVoteNameInput(uint8_t js);

void commentSelect(void);
void displayMenu(const uint8_t x, const uint8_t y, const char **texts, uint8_t numTexts, uint8_t mode);

void drawHeader(const uint8_t *text, uint8_t palette, uint8_t mode);
void drawMemoryInformation(void);
void clsBLK(void);

void keyBoardOpr(uint8_t js);
void clearKeyboardInput(void);


void updateArrowPosition(uint8_t x, uint8_t y);
void clearWindowArea(uint8_t startX, uint8_t startY, uint8_t endX, uint8_t endY);
void drawWindow(const uint8_t Startx, const uint8_t Starty, const uint8_t Endx, const uint8_t Endy);


void displayPagedText(const uint8_t *text, uint8_t mode);
void parseChoicesToDataLoaded(const uint8_t *text);
void displayCurrentPage(uint8_t palette, uint8_t mode);
uint8_t getDisplayWidth(const uint8_t *text);


void resetStoryPagingState(void);


unsigned char getText(uint8_t x, uint8_t y, uint8_t w, uint8_t language);
void updateBlinkerPosition(void);
void handleInputConfirmation(void);
void keyBoardToESP(unsigned char* input);


void choiseInput(uint8_t js);

void drawEncodedTimeString(uint8_t x, uint8_t y, const char *timeStr, uint8_t palette, uint8_t mode);


void drawKeyBoard(uint8_t language);
void drawEnding();
void displayStaffRoll(void);



void fadeOut(uint8_t getFrame, uint8_t type);
void fadeIn(uint8_t getFrame, uint8_t type);
void performantdelay(uint8_t numloops);
void initrand(uint8_t seed);





void longMsgInput(uint8_t js);
void refreshTextDisplay(int8_t pageChange);
void drawLongMsgWindow(void);
void drawScrollArrows(void);
void drawPageCountNumber(void);
void prepareLongMsgUI(void);
uint16_t hexToUint(unsigned char* p, uint8_t len);


#define MAX_PATTERNS       64
#define MAX_ORDER_LEN      32
#define MAX_ORDERS         4
#define MAX_DUTY_INSTR     16
#define MAX_WAVE_INSTR     16
#define MAX_NOISE_INSTR    16
#define MAX_WAVE_DATA      256

typedef struct {
    uint8_t tempo;
    uint8_t order_cnt;
    uint8_t order1_len, order2_len, order3_len, order4_len;
    uint8_t num_duty, num_wave, num_noise;
    uint16_t num_patterns;
    uint16_t wave_data_len;
} hUGESongHeader;


hUGESong_t* deserialize_hUGESong(char* buffer);
void play_song(const hUGESong_t* song);
void stop_song(void);
void resume_song(void);
void loadAndPlayMusic(uint8_t musicId);



    #define GET_TEXT_FROM_ESP_OR_DEBUG(idx, debug_str) \
        do { \
            getTextFromESP(idx, 0); \
        } while(0)




void simple_itoa(uint16_t num, char* str);


#endif
