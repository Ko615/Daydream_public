#include "common.h"

const UINT16 fade_step_0[32] = {
    colorpaletteCGBPal0c0, colorpaletteCGBPal0c1, colorpaletteCGBPal0c2, colorpaletteCGBPal0c3,
    colorpaletteCGBPal1c0, colorpaletteCGBPal1c1, colorpaletteCGBPal1c2, colorpaletteCGBPal1c3,
    colorpaletteCGBPal2c0, colorpaletteCGBPal2c1, colorpaletteCGBPal2c2, colorpaletteCGBPal2c3,
    colorpaletteCGBPal3c0, colorpaletteCGBPal3c1, colorpaletteCGBPal3c2, colorpaletteCGBPal3c3,
    colorpaletteCGBPal4c0, colorpaletteCGBPal4c1, colorpaletteCGBPal4c2, colorpaletteCGBPal4c3,
    colorpaletteCGBPal5c0, colorpaletteCGBPal5c1, colorpaletteCGBPal5c2, colorpaletteCGBPal5c3,
    colorpaletteCGBPal6c0, colorpaletteCGBPal6c1, colorpaletteCGBPal6c2, colorpaletteCGBPal6c3,
    0, 0, 0, 0
};
static const UINT16 fade_black_compact[3][4] = {
    {0, 20000, 30000, 32767},
    {0, 8000, 15000, 20000},
    {0, 0, 0, 0}
};
static const uint8_t fade_steps_dmg_out[] = {0xE4, 0xF9, 0xFE, 0xFF};
static const uint8_t fade_steps_dmg_white_out[] = {0xE4, 0x90, 0x40, 0x00};
#define FADE_STEPS_DMG 4
#define FADE_STEPS_CGB 10

void apply_white_fade_cgb(uint8_t step) {
    UINT16 pal[32];
    for (uint8_t i = 0; i < 32; i++) {
        UINT16 color = fade_step_0[i];
        if (color == 0 && i >= 28) { pal[i] = 0; continue; }

        uint16_t r = color & 0x1F;
        uint16_t g = (color >> 5) & 0x1F;
        uint16_t b = (color >> 10) & 0x1F;

        r += step; if (r > 31) r = 31;
        g += step; if (g > 31) g = 31;
        b += step; if (b > 31) b = 31;

        pal[i] = r | (g << 5) | (b << 10);
    }
    set_bkg_palette(0, 8, pal);
    if (currentScreen != OPENING) set_sprite_palette(0, 8, pal);
}

void set_fade_palette(uint8_t step, uint8_t type) {
    if (type == 1) {
        apply_white_fade_cgb(step << 2);
        return;
    }

    if (step == 0) {
        set_bkg_palette(0, 8, fade_step_0);
        if (currentScreen != OPENING) set_sprite_palette(0, 8, fade_step_0);
        return;
    }
    const UINT16 *colors = fade_black_compact[step-1];
    for (uint8_t i = 0; i < 8; i++) {
        set_bkg_palette(i, 1, colors);
        if (currentScreen != OPENING) set_sprite_palette(i, 1, colors);
    }
}

static void fade_internal(uint8_t getFrame, uint8_t type, uint8_t is_out) {
    uint8_t steps = 4;
    if (type == 1 && _cpu == CGB_TYPE) steps = FADE_STEPS_CGB;

    for (uint8_t i = 0; i < steps; i++){
        uint8_t idx = is_out ? i : (steps - 1) - i;
        if (_cpu == CGB_TYPE) {
            set_fade_palette(idx, type);
        } else {
            uint8_t p = (type == 0) ? fade_steps_dmg_out[idx] : fade_steps_dmg_white_out[idx];
            BGP_REG = p;
            if (currentScreen != OPENING) {
                OBP0_REG = p; OBP1_REG = p;
            }
        }
        performantdelay(getFrame);
    }
}

void fadeOut(uint8_t getFrame, uint8_t type){
    fade_internal(getFrame, type, 1);
}

void fadeIn(uint8_t getFrame, uint8_t type){
    fade_internal(getFrame, type, 0);
}

void performantdelay(uint8_t numloops){
  uint8_t i;
  for(i = 0; i<numloops; i++){
    wait_vbl_done();
  }
}
