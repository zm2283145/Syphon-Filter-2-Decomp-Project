#include "sf/recovered.h"

int32_t SpriteInitTextureRam(void *texture, int32_t index, void *buffer)
{
    extern int32_t InitCallee_80026E00(void *texture, int32_t index, void *buffer);
    extern int32_t InitCallee_80025708(void *buffer);
    uint8_t result = !InitCallee_80026E00(texture, index, buffer);
    if (result == 1 && InitCallee_80025708(buffer)) {
        result = 0;
    }
    return result;
}
