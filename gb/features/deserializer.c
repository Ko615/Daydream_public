#include "common.h"

hUGESong_t* deserialize_hUGESong(char* buffer) {
    if (!buffer) return NULL;

    static hUGESong_t song;
    static unsigned char order_cnt_val;
    static const unsigned char* order1_arr[MAX_ORDER_LEN];
    static const unsigned char* order2_arr[MAX_ORDER_LEN];
    static const unsigned char* order3_arr[MAX_ORDER_LEN];
    static const unsigned char* order4_arr[MAX_ORDER_LEN];
    static hUGEDutyInstr_t duty_arr[MAX_DUTY_INSTR];
    static hUGEWaveInstr_t wave_arr[MAX_WAVE_INSTR];
    static hUGENoiseInstr_t noise_arr[MAX_NOISE_INSTR];
    static const unsigned char* pattern_arr[MAX_PATTERNS];
    static unsigned char wave_data[MAX_WAVE_DATA];

    char* p = buffer;


    uint8_t tempo = (uint8_t)(*p++);
    order_cnt_val = (uint8_t)(*p++);
    uint8_t o1_len = (uint8_t)(*p++);
    uint8_t o2_len = (uint8_t)(*p++);
    uint8_t o3_len = (uint8_t)(*p++);
    uint8_t o4_len = (uint8_t)(*p++);
    uint8_t n_duty = (uint8_t)(*p++);
    uint8_t n_wave = (uint8_t)(*p++);
    uint8_t n_noise = (uint8_t)(*p++);

    uint16_t n_patterns = (uint8_t)(*p++);
    n_patterns |= ((uint16_t)(uint8_t)(*p++)) << 8;

    uint16_t w_len = (uint8_t)(*p++);
    w_len |= ((uint16_t)(uint8_t)(*p++)) << 8;


    uint16_t order_indices[4][MAX_ORDER_LEN];

    for (uint8_t i = 0; i < o1_len; ++i) {
        uint16_t idx = (uint8_t)(*p++);
        idx |= ((uint16_t)(uint8_t)(*p++)) << 8;
        order_indices[0][i] = idx;
    }
    for (uint8_t i = 0; i < o2_len; ++i) {
        uint16_t idx = (uint8_t)(*p++);
        idx |= ((uint16_t)(uint8_t)(*p++)) << 8;
        order_indices[1][i] = idx;
    }
    for (uint8_t i = 0; i < o3_len; ++i) {
        uint16_t idx = (uint8_t)(*p++);
        idx |= ((uint16_t)(uint8_t)(*p++)) << 8;
        order_indices[2][i] = idx;
    }
    for (uint8_t i = 0; i < o4_len; ++i) {
        uint16_t idx = (uint8_t)(*p++);
        idx |= ((uint16_t)(uint8_t)(*p++)) << 8;
        order_indices[3][i] = idx;
    }


    for (uint8_t i = 0; i < n_duty; ++i) {
        duty_arr[i].sweep = (uint8_t)(*p++);
        duty_arr[i].len_duty = (uint8_t)(*p++);
        duty_arr[i].envelope = (uint8_t)(*p++);
        duty_arr[i].highmask = (uint8_t)(*p++);
        duty_arr[i].subpattern = NULL;
    }


    for (uint8_t i = 0; i < n_wave; ++i) {
        wave_arr[i].length = (uint8_t)(*p++);
        wave_arr[i].volume = (uint8_t)(*p++);
        wave_arr[i].waveform = (uint8_t)(*p++);
        wave_arr[i].highmask = (uint8_t)(*p++);
        wave_arr[i].subpattern = NULL;
    }


    for (uint8_t i = 0; i < n_noise; ++i) {
        noise_arr[i].envelope = (uint8_t)(*p++);
        noise_arr[i].highmask = (uint8_t)(*p++);
        noise_arr[i].subpattern = NULL;
        noise_arr[i].unused1 = 0;
        noise_arr[i].unused2 = 0;
    }


    unsigned char* pdst = music_loaded;
    for (uint16_t i = 0; i < n_patterns; ++i) {
        uint16_t psize = (uint8_t)(*p++);
        psize |= ((uint16_t)(uint8_t)(*p++)) << 8;
        pattern_arr[i] = pdst;
        memcpy(pdst, p, psize);
        p += psize;
        pdst += psize;
    }


    for (uint8_t i = 0; i < o1_len; ++i) {
        order1_arr[i] = pattern_arr[order_indices[0][i]];
    }
    for (uint8_t i = 0; i < o2_len; ++i) {
        order2_arr[i] = pattern_arr[order_indices[1][i]];
    }
    for (uint8_t i = 0; i < o3_len; ++i) {
        order3_arr[i] = pattern_arr[order_indices[2][i]];
    }
    for (uint8_t i = 0; i < o4_len; ++i) {
        order4_arr[i] = pattern_arr[order_indices[3][i]];
    }


    if (w_len > 0) {
        memcpy(wave_data, p, w_len);
        p += w_len;
    }


    song.tempo = tempo;
    song.order_cnt = &order_cnt_val;
    song.order1 = order1_arr;
    song.order2 = order2_arr;
    song.order3 = order3_arr;
    song.order4 = order4_arr;
    song.duty_instruments = duty_arr;
    song.wave_instruments = wave_arr;
    song.noise_instruments = noise_arr;
    song.routines = NULL;
    song.waves = wave_data;

    return &song;
}


void play_song(const hUGESong_t* song) {
    if (!song) return;


    NR52_REG = 0x80;
    NR51_REG = 0xFF;
    NR50_REG = 0x77;

    __critical {

        remove_VBL(hUGE_dosound);
        hUGE_init(song);
        add_VBL(hUGE_dosound);
    }
    wait_vbl_done();
}


void stop_song(void) {
  __critical {
    remove_VBL(hUGE_dosound);
  }
  NR52_REG = 0;
}


void resume_song(void) {
  NR52_REG = 0x80;
  NR51_REG = 0xFF;
  NR50_REG = 0x77;
  __critical {
    add_VBL(hUGE_dosound);
  }
}


static uint8_t currentMusicId = 0;


void loadAndPlayMusic(uint8_t musicId) {
    if (currentMusicId == musicId) return;

    stop_song();
    getDataFromESP(musicId, DATA_TYPE_MUSIC);
    hUGESong_t* song = deserialize_hUGESong((char*)music_loaded);
    if (song != NULL) {
        play_song(song);
        currentMusicId = musicId;
    }
}

