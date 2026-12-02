#include "sf/recovered.h"

void MenuFunction_014D4(int32_t enabled)
{
    extern void MenuCallee_800ACF74(void);
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_800609A8(uint32_t a, uint32_t b);
    extern void MenuCallee_8002C8A0(void);
    extern void MenuCallee_8008DF60(void);
    extern void MenuCallee_8002A338(int32_t id, uint32_t a, uint32_t b);
    extern int16_t menuId_8012B02C;
    if (enabled) {
        MenuCallee_800ACF74();
        MenuCallee_8014A1AC();
        MenuCallee_800609A8(0, 0);
        MenuCallee_8002C8A0();
        MenuCallee_8008DF60();
        MenuCallee_8002A338(menuId_8012B02C, 1, 1);
    }
}
