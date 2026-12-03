#include "sf/recovered.h"

int NPCGetGeneratorNumAlive(int generator)
{
    extern int npcGetActive(int, int);
    extern int NPCGetGeneratorIndex(int);
    int count = 0;
    int i;
    for (i = npcGetActive(0, 5); i >= 0; i = npcGetActive(-1, 5)) {
        if (NPCGetGeneratorIndex(i) == generator && *(short *)(*(char **)(gGobjArray[i] + 0x18) + 8) > 0)
            count++;
    }
    return count;
}
