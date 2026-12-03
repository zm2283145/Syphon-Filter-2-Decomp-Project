#include "sf/recovered.h"

/* NPCIsSpecial: SYPHON.MAP name. Returns 1 when the object's type (+42) and subtype (+74) pair is listed in gSpecialNPCTable. */
int NPCIsSpecial(int id)
{
    extern struct { int count; short type[6]; short sub[6]; } gSpecialNPCTable;
    uint8_t *info = (uint8_t *)(id * 76 + (int)gameObjectsInfo);
    int type = info[0x2a];
    int sub = *(short *)(info + 0x4a);
    int count = gSpecialNPCTable.count;
    int i;
    for (i = 0; i < count; i++) {
        if (gSpecialNPCTable.type[i] == type && gSpecialNPCTable.sub[i] == sub)
            return 1;
    }
    return 0;
}
