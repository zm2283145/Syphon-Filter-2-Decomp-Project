#include "sf/recovered.h"

void NPCGeneratorDeactivateNPCsImmediate(int generator)
{
    extern short generatedID;
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray");
    extern int npcGetActive(int start, int kind);
    extern int NPCGetGeneratorIndex(int npc);
    extern void NPCDeactivateImmediate(int npc);
    extern void NPCAbortGenerator(uint8_t *gobj);
    int npc;

    for (npc = npcGetActive(0, 5); npc >= 0; npc = npcGetActive(-1, 5)) {
        if (NPCGetGeneratorIndex(npc) == generator) {
            NPCDeactivateImmediate(npc);
        }
    }
    if (generatedID >= 0 && NPCGetGeneratorIndex(generatedID) == generator) {
        NPCAbortGenerator(gGobjArrayFar[0][generatedID]);
    }
}
