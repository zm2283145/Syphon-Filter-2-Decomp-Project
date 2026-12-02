#include "sf/recovered.h"

void MenuFunction_00EEC(const int16_t *rect)
{
    extern void MenuCallee_80142F4C(int32_t left, int32_t top,
                                    int32_t right, int32_t bottom);
    MenuCallee_80142F4C(rect[0] - 3, rect[1] - 4,
                        rect[2] + 6, rect[3] + 8);
}

void MenuFunction_06F4C(uint8_t *object)
{
    extern void MenuCallee_80143784(void *field, uint32_t a,
                                    uint32_t b, uint32_t c);
    MenuCallee_80143784(object + 0x48, 0, 0, 0);
}
