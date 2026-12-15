#include "sf/recovered.h"

/* The German release omits the shadow color effect. */
void NPCDoAction(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, w; } V4;
    extern V4 npcPos;
    extern int16_t gTaserGobjID[];
    extern int32_t pathInfo;
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, int32_t *);
    extern void NPCProcessShortScream(int32_t);
    extern void func_8007ED60(uint8_t *);
    extern void NPCAim(uint8_t *);
    extern void NPCPutFireOnNPCMove(int32_t);
    uint8_t *npc = *(uint8_t **)(gobj + 0x1c);
    int32_t path;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path, &pathInfo);
    if (npc != 0 && (*(uint32_t *)npc & 0x80)) {
        npcPos = **(V4 **)(gobj + 0xc);
        if ((int32_t)((*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8) + 0x24) >> 23) & 3) > 0) {
            NPCProcessShortScream(*(int16_t *)(gobj + 2));
        }
        if ((*(int16_t **)(gobj + 0x18))[4] > 0 && *(int16_t *)(gobj + 2) != gTaserGobjID[0]) {
            SF_SCRATCHPAD_ASM_CALL1(func_8007ED60, gobj);
            SF_SCRATCHPAD_ASM_CALL1(NPCAim, gobj);
        }
        if (*(uint32_t *)npc & 2) {
            NPCPutFireOnNPCMove(*(int16_t *)(gobj + 2));
        }
        {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (ai[0x37] < 0xff) ai[0x37]++;
        }
    }
}
