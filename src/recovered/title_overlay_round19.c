#include "sf/recovered.h"

void TitleScreenDone(void)
{
    extern uint8_t *mData;
    int32_t index;
    int32_t offset;

    SysStopMovie();
    for (index = 0, offset = 0x9BD8; index < 5; index++, offset += 44) {
        uint8_t *row = mData + offset;
        uint32_t sprite = *(uint32_t *)(row + 0x28);
        *(uint32_t *)(row + 0x14) = 0;
        if (sprite)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, row);
    }
}
