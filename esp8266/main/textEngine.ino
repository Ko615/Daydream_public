



typedef struct {
    uint8_t utf8_1, utf8_2, utf8_3;
    uint8_t output;
    uint8_t flags;
} utf8_special_t;


static const utf8_special_t special_chars[] = {
    {0xE3, 0x80, 0x81, 95, 0},
    {0xE3, 0x80, 0x82, 96, 0},
    {0xE3, 0x80, 0x8C, 97, 0},
    {0xE3, 0x80, 0x8D, 98, 0},
    {0xE3, 0x80, 0x9C, 94, 0},
    {0xE3, 0x80, 0x80, 214, 0},
    {0xE3, 0x81, 0xA3, 121, 0},
    {0xE3, 0x82, 0x8F, 151, 0},
    {0xE3, 0x82, 0x92, 152, 0},
    {0xE3, 0x82, 0x93, 153, 0},
    {0xE3, 0x83, 0x80, 174, 1},
    {0xE3, 0x83, 0x83, 176, 0},
    {0xE3, 0x83, 0xAF, 206, 0},
    {0xE3, 0x83, 0xB2, 207, 0},
    {0xE3, 0x83, 0xB3, 208, 0},
    {0xE3, 0x83, 0xBB, 209, 0},
    {0xE3, 0x83, 0xBC, 210, 0},
    {0xE2, 0x80, 0xA6, 212, 0},
    {0xE2, 0x96, 0xA0, 213, 0},
    {0xEF, 0xBC, 0x81, 1, 0},
    {0xEF, 0xBC, 0x9F, 31, 0},
    {0x00, 0x00, 0x00, 0, 0}
};


static uint8_t processRange(uint8_t b1, uint8_t b2, uint8_t b3, uint8_t *dFlg) {
    if (b1 == 0xE3) {
        if (b2 == 0x81) {

            if (b3 >= 0x81 && b3 <= 0x8A) {
                return 99 + (b3 - 0x81);
            }
            if (b3 >= 0x8B && b3 <= 0xA2) {
                *dFlg = (b3 - 0x8B) % 2;
                return 109 + (b3 - 0x8B) / 2;
            }
            if (b3 >= 0xA4 && b3 <= 0xA5) {
                *dFlg = (b3 - 0xA4) % 2;
                return 122;
            }
            if (b3 >= 0xA6 && b3 <= 0xA9) {
                *dFlg = (b3 - 0xA6) % 2;
                return 123 + (b3 - 0xA6) / 2;
            }
            if (b3 >= 0xAA && b3 <= 0xAE) {
                return 125 + (b3 - 0xAA);
            }
            if (b3 >= 0xAF && b3 <= 0xBD) {
                *dFlg = (b3 - 0xAF) % 3;
                if (*dFlg == 2) *dFlg = 2;
                else if (*dFlg == 1) *dFlg = 1;
                return 130 + (b3 - 0xAF) / 3;
            }
            if (b3 >= 0xBE && b3 <= 0xBF) {
                return 135 + (b3 - 0xBE);
            }
        } else if (b2 == 0x82) {
            if (b3 >= 0x80 && b3 <= 0x82) {
                return 137 + (b3 - 0x80);
            }
            if (b3 >= 0x83 && b3 <= 0x88) {
                return 140 + (b3 - 0x83);
            }
            if (b3 >= 0x89 && b3 <= 0x8D) {
                return 146 + (b3 - 0x89);
            }
            if (b3 == 0x99) {
                *dFlg = 1;
                return 0;
            }
            if (b3 == 0x9A) {
                *dFlg = 2;
                return 0;
            }

            if (b3 >= 0xA1 && b3 <= 0xAA) {
                return 154 + (b3 - 0xA1);
            }
            if (b3 >= 0xAB && b3 <= 0xBF) {
                *dFlg = (b3 - 0xAB) % 2;
                return 164 + (b3 - 0xAB) / 2;
            }
        } else if (b2 == 0x83) {
            if (b3 >= 0x81 && b3 <= 0x82) {
                *dFlg = (b3 - 0x81) % 2;
                return 175;
            }
            if (b3 >= 0x84 && b3 <= 0x85) {
                *dFlg = (b3 - 0x84) % 2;
                return 177;
            }
            if (b3 >= 0x86 && b3 <= 0x89) {
                *dFlg = (b3 - 0x86) % 2;
                return 178 + (b3 - 0x86) / 2;
            }
            if (b3 >= 0x8A && b3 <= 0x8E) {
                return 180 + (b3 - 0x8A);
            }
            if (b3 >= 0x8F && b3 <= 0x9D) {
                *dFlg = (b3 - 0x8F) % 3;
                if (*dFlg == 2) *dFlg = 2;
                else if (*dFlg == 1) *dFlg = 1;
                return 185 + (b3 - 0x8F) / 3;
            }
            if (b3 >= 0x9E && b3 <= 0xA2) {
                return 190 + (b3 - 0x9E);
            }
            if (b3 >= 0xA3 && b3 <= 0xA8) {
                return 195 + (b3 - 0xA3);
            }
            if (b3 >= 0xA9 && b3 <= 0xAD) {
                return 201 + (b3 - 0xA9);
            }
        }
    }
    return 0;
}


static uint8_t findSpecialChar(uint8_t b1, uint8_t b2, uint8_t b3) {
    const utf8_special_t *entry = special_chars;
    while (entry->utf8_1 != 0) {
        if (entry->utf8_1 == b1 && entry->utf8_2 == b2) {
            if (entry->utf8_3 == 0 || entry->utf8_3 == b3) {
                return entry - special_chars;
            }
        }
        entry++;
    }
    return 0xFF;
}


String getUsername();


uint8_t *parseJPto1byte(uint8_t *buf, const char *str, bool expandUser){
    uint8_t *p = buf;
    uint8_t dFlg = 0;

    while (*str != '\0') {

        if (expandUser && strncmp(str, "user", 4) == 0) {
            String username = getUsername();



            if (username.length() > 0) {


                parseJPto1byte(buf, username.c_str(), false);


                while (*buf != '\0') {
                    buf++;
                }


                str += 4;
                dFlg = 0;
                continue;
            }
        }

        if ((*str & 0xC0) != 0x80) {
            if ((*str & 0x80) == 0x00) {
                if (*str >= 0x20 && *str <= 0x7E) {
                    if (*str == ')') {
                        *buf = 211;
                    } else if (*str == '+') {
                        *buf = 215;
                    } else if (*str == '*') {
                        *buf = 216;
                    } else if (*str == ' ') {
                        *buf = 214;
                    } else {
                        *buf = *str - 0x20;
                    }
                } else {
                    *buf = *str;
                }
                buf++;
            } else {
                uint8_t result = processRange(*str, *(str+1), *(str+2), &dFlg);
                if (result != 0) {
                    *buf = result;
                    buf++;
                } else {

                    uint8_t idx = findSpecialChar(*str, *(str+1), *(str+2));
                    if (idx != 0xFF) {
                        const utf8_special_t *entry = &special_chars[idx];
                        *buf = entry->output;
                        buf++;
                        dFlg = entry->flags;
                    }
                }

                if ((*str & 0xF0) == 0xE0) {
                    str += 2;
                } else {
                    str += 1;
                }
            }
        }


        if (dFlg != 0) {
            if (dFlg == 1) {
                *buf = 254;
            } else if (dFlg == 2) {
                *buf = 255;
            }
            buf++;
            dFlg = 0;
        }

        str++;
    }

    *buf = '\0';
    return p;
}



uint8_t* wrapdataTo7bit(uint8_t *buf, uint8_t *str){
  uint8_t* p = buf;


  while(*str != '\0'){
    if(*str & 0x80){

      *buf = 0x0B;

      buf++;
      if(*str == 0x80){
        *buf = 0x7D;
      }else if(*str == 0x82){
        *buf = 0x7C;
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


uint8_t* wrapTileDataTo7bit(uint8_t *buf, uint8_t *data, int size) {
    uint8_t* p = buf;
    for(int i = 0; i < size; i++) {
        uint8_t byte = data[i];

        if(byte == 0x00) {

            *buf++ = 0x40;
            *buf++ = 0x01;
        } else if(byte == 0x80) {

            *buf++ = 0x44;
            *buf++ = 0x01;
        } else {

            *buf++ = 0x40 | 0x02 | ((byte & 0x80) >> 7);
            *buf++ = byte & 0x7F;
        }
    }
    *buf = '\0';
    return p;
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


String codeToUTF8(uint8_t *code) {

    static const char* JP_MAP[] = {
        "、","。","「","」",
        "ぁ","あ","ぃ","い","ぅ","う","ぇ","え","ぉ","お",
        "か","き","く","け","こ",
        "さ","し","す","せ","そ",
        "た","ち","っ","つ","て","と",
        "な","に","ぬ","ね","の",
        "は","ひ","ふ","へ","ほ",
        "ま","み","む","め","も",
        "ゃ","や","ゅ","ゆ","ょ","よ",
        "ら","り","る","れ","ろ",
        "わ","を","ん",
        "ァ","ア","ィ","イ","ゥ","ウ","ェ","エ","ォ","オ",
        "カ","キ","ク","ケ","コ",
        "サ","シ","ス","セ","ソ",
        "タ","チ","ッ","ツ","テ","ト",
        "ナ","ニ","ヌ","ネ","ノ",
        "ハ","ヒ","フ","ヘ","ホ",
        "マ","ミ","ム","メ","モ",
        "ャ","ヤ","ュ","ユ","ョ","ヨ",
        "ラ","リ","ル","レ","ロ",
        "ワ","ヲ","ン",
        "・","ー"
    };

    auto mapCodeToUtf8 = [&](uint8_t c) -> const char* {
        if (c == 0) return " ";
        if (c == 211) return ")";
        if (c == 215) return "+";
        if (c == 216) return "*";
        if (c == 214) return " ";
        if (c <= 94) {
            static char ascii_buf[2];
            ascii_buf[0] = (char)(c + 0x20);
            ascii_buf[1] = '\0';
            return ascii_buf;
        }
        if (c >= 95 && c <= 210) {
            return JP_MAP[c - 95];
        }
        if (c == 212) return "…";
        if (c == 213) return "■";
        return "";
    };


    auto applyVoicing = [&](const char* base_str, uint8_t marker) -> String {
        String result = base_str;
        if (marker == 254) {

            result += "\xE3\x82\x99";
        } else if (marker == 255) {

            result += "\xE3\x82\x9A";
        }
        return result;
    };

    String result = "";
    uint8_t i = 0;
    int pending = -1;

    while (code[i] != '\0') {
        uint8_t c = code[i];
        if (c == 254 || c == 255) {

            if (pending != -1) {
                const char* base_str = mapCodeToUtf8((uint8_t)pending);
                result += applyVoicing(base_str, c);
                pending = -1;
            }
        } else {

            if (pending != -1) {
                result += mapCodeToUtf8((uint8_t)pending);
            }
            pending = c;
        }
        i++;
    }
    if (pending != -1) {
        result += mapCodeToUtf8((uint8_t)pending);
    }
    return result;
}

