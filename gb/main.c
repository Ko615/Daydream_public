#include <gb/gb.h>
#include <gb/cgb.h>
#include <gb/drawing.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include "hUGEDriver.h"
#include "features/common.h"

#include "tile/tile_default_compressed.c"
#include "tile/keyboard.c"
#include "tile/keyboardABC.c"
#include "tile/keyboard_kana.c"

#include "features/textEngine.c"
#include "features/keyboardInput.c"
#include "features/setupManager.c"
#include "features/handleManager.c"
#include "features/ssidManager.c"
#include "features/clearManager.c"
#include "features/textManager.c"
#include "features/espCommunication.c"
#include "features/screenManager.c"
#include "features/gameStateManager.c"
#include "features/windowManager.c"
#include "features/textDisplayManager.c"

#include "features/selectionManager.c"
#include "features/keyboardManager.c"
#include "features/deserializer.c"
#include "features/effectManager.c"


void main(void) {
    BGP_REG = 0x1B;

    initrand(DIV_REG);
    setup_interrupts();
    setup_palettes();

    DISPLAY_ON;
    SHOW_BKG;
    SHOW_SPRITES;


    NR52_REG = 0x80;
    NR51_REG = 0xFF;
    NR50_REG = 0x77;

    switchScreen(OPENING);
    BGP_REG = 0xE4;
    while (1) {
        joypadState = isESPCommunicating ? 0 : joypad();

        readFromESP(buffer);
        if (buffer[0] != '\0') {


            if (handlePacketHeader(buffer) == 0) {
                decode(buffer);
                buffer[0] ='\0';
            }
        }

        handleStagesInput(joypadState);


        processESPResponse();
        wait_vbl_done();
        delay(100);
    }
}
