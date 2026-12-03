#include "sf/recovered.h"

void GameCameraResetModeToDefault(uint8_t *camera, unsigned char flag)
{
    extern void GameCameraSetMode(uint8_t *, int, int, int, int, int *, int *, int, int);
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
    int i;
    while (*(uint8_t **)(camera + 5280)) {
        int *entry = **(int ***)(camera + 5280);
        GameCameraSetMode(camera, entry[0], 0, 0, 0, entry + 1, entry, 0, flag);
    }
    for (i = 1; i < 18; i++) {
        if (iBitArrayTest(i, (uint32_t *)(camera + 316)))
            GameCameraSetMode(camera, i, 0, 0, 0, 0, 0, 0, flag);
    }
}
