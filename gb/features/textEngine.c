#include "common.h"


uint8_t *wrapdataTo8bit(uint8_t *buf, uint8_t *str){
  uint8_t* p = buf;

  while(*str != '\0'){

    if(*str == 0x0B){
      str++;


      if(*str == 0x7D){
        *buf = 0x80;
      }else if(*str == 0x7C){
        *buf = 0x82;
      }else{
        *buf = *str ^ 0x80;
      }

    }else{
      *buf = *str;
    }
    buf++;
    str++;
  }

  *buf = '\0';
  return p;

}


const unsigned char key_hiragana[7][10] = {
    {100,102,104,106,108,130,131,132,133,134},
    {109,110,111,112,113,135,136,137,138,139},
    {114,115,116,117,118,146,147,148,149,150},
    {119,120,122,123,124,141,143,145,95,96},
    {125,126,127,128,129,151,152,153,121,210},
    {0,0,0,0,0,0,0,0,0,0},
    {99,101,103,105,107,140,142,144,245,246}
};



const unsigned char key_qwerty[3][10] = {
    {81,87,69,82,84,89,85,73,79,80},
    {65,83,68,70,71,72,74,75,76,0},
    {90,88,67,86,66,78,77,0,0,0}
};

const unsigned char numeric[7][10] = {
    {17,18,19,20,21,22,23,24,25,16},
    {0,0,0,0,0,0,0,0,0,0},
    {1,2,3,4,5,6,7,8,211,0},
    {216,215,12,13,14,15,26,27,29,0},
    {0,0,0,0,0,0,0,0,0,0},
    {28,30,31,32,59,61,60,62,63,0},
    {64,91,93,92,94,0,0,0,0,0}
};

unsigned char getText(uint8_t x, uint8_t y,uint8_t w,uint8_t language){
    if (language == HIRAGANA || language == KATAKANA) {
        if (y <= 6 && x <= 10) {

            uint8_t key_x = (x > 5) ? (x - 1) : x;
            if (key_x >= 10 || key_hiragana[y][key_x] == 0) {
                return 0;
            }
            uint8_t hiragana_code = key_hiragana[y][key_x];

            if (language == KATAKANA && hiragana_code != 95 && hiragana_code != 96 &&
                hiragana_code != 209 && hiragana_code != 210 &&
                hiragana_code != 245 && hiragana_code != 246) {
                return hiragana_code + KATAKANA_OFFSET;
            }
            return hiragana_code;
        }
    } else if (language == ALPHABET) {


        if (y <= 2) {
            if (x < 10 && key_qwerty[y][x] != 0) {
                return key_qwerty[y][x] - 32;
            }
        } else if (y >= 4 && y <= 6) {
            if (x < 10 && key_qwerty[y-4][x] != 0) {
                return key_qwerty[y-4][x];
            }
        }
    } else if (language == NUMERIC) {

        if (y <= 6 && x < 10 && numeric[y][x] != 0) {
            return numeric[y][x];
        }
    }
    if(y == 6 && x == 12){
        return 0;
    }
    return 0;
}


uint8_t getTileDataChunkSize(uint8_t *str){
    uint8_t i = 0;
    str++;

    while(*str != '\0'){
        str+=2;
        i++;
    }
    return i;
}



uint8_t* wrapTileDataTo8bit(uint8_t *buf, uint8_t *str) {
    uint8_t* p = buf;
    str++;

    while(*str != '\0') {
        uint8_t flag = *str++;
        uint8_t next = *str++;

        if(flag == 0x40) {

            *buf++ = 0x00;
        } else if(flag == 0x44) {

            *buf++ = 0x80;
        } else {

            *buf++ = ((flag & 0x01) << 7) | next;
        }
    }
    return p;
}
