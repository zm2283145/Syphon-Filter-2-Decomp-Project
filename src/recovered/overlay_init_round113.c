#include "sf/recovered.h"

void iLevFileIRModel(uint8_t *file)
{
    extern SfAddress InitGlobal_80168AE4;
    extern int32_t InitCallee_800F9244(const char *text);
    if (*(int16_t *)file == 1) {
        uint8_t *cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                SfAddress next = (SfAddress)(uintptr_t)(cursor + 1);
                uint8_t *previous = cursor;
                *(SfAddress *)(file + 4) = next;
                cursor = (uint8_t *)(uintptr_t)next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        {
            SfAddress address = *(volatile SfAddress *)(file + 4);
            char *text = *(char * volatile *)(file + 4);
            int32_t length;
            InitGlobal_80168AE4 = address;
            length = InitCallee_800F9244(text) + 1;
            *(SfAddress *)(file + 4) += length;
        }
    }
}
