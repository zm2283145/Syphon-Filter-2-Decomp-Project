#include "sf/recovered.h"

void NPCDispatchInit(uint8_t *npc)
{
    extern void InitCallee_8015BB50(int16_t id, void *destination);
    extern SfAddress InitCallee_80025AD0(int32_t size);
    extern void InitCallee_8002D2B4(int16_t id, void *out);
    extern void InitCallee_80024D48(SfAddress data, int32_t option, void *out);
    extern void InitCallee_80078D5C(uint8_t *npc);
    extern uint8_t InitGlobal_8012A1D4;
    uint8_t local[0x1C];
    if (!*(SfAddress *)(npc + 0x1C)) {
        InitCallee_8015BB50(*(int16_t *)(npc + 2), &InitGlobal_8012A1D4);
        *(SfAddress *)(npc + 0x1C) = InitCallee_80025AD0(0x1C);
        InitCallee_8002D2B4(*(int16_t *)(npc + 2), local);
        InitCallee_80024D48(*(SfAddress *)(uintptr_t)(*(SfAddress *)(npc + 8) + 0xC), 0, local);
        npc[0x24] |= 0x40;
        InitCallee_80078D5C(npc);
        npc[0x25] = 0;
    }
    *(int32_t *)(npc + 4) = -1;
}
