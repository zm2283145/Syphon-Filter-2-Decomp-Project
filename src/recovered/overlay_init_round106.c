#include "sf/recovered.h"

void SNEAKFAILObjInit(uint8_t *object, int32_t id)
{
    extern SfAddress InitGlobal_8011EEF8;
    extern int16_t InitGlobal_8011F62C;
    extern SfAddress InitGlobal_8011F570;
    extern int8_t InitGlobal_8011F5A0;
    extern void InitCallee_8002AC88(int32_t a0, int32_t a1, int32_t a2, int32_t a3,
                                    int32_t a4, int32_t a5, int32_t a6, int32_t a7);
    int32_t value = *(int16_t *)(uintptr_t)(InitGlobal_8011EEF8 + id * 76 + 0x4A);
    int32_t selected = -1;
    InitGlobal_8011F62C = id;
    if (value >= 0 && value < *(int32_t *)(uintptr_t)(InitGlobal_8011F570 + 0x18)) {
        selected = value;
    }
    InitGlobal_8011F5A0 = selected;
    object[0x27] = 0;
    object[0x24] &= 0xFD;
    InitCallee_8002AC88(0x10, 5, InitGlobal_8011F62C, InitGlobal_8011F62C, 0, 0, 0, 0);
}
