#include "sf/recovered.h"

void GameCameraPushStackValue(uint8_t *camera, int value, int index, unsigned char flag)
{
    struct stack { unsigned int count; int values[4]; };
    extern void iGameCameraApplyStackValue(uint8_t *, uint8_t *, int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    struct stack *s = (struct stack *)(camera + (index * 20 + 4796));
    int *values = s->values;
    int i;
    if (s->count >= 4)
        return;
    values[s->count++] = value;
    for (i = 0; i < 15; i++) {
        if (iBitArrayTest(index, (uint32_t *)(camera + i * 224 + 320)))
            iGameCameraApplyStackValue(camera, camera + 320 + i * 224, value, index);
    }
    if (flag)
        camera[4762] = 1;
}
//


