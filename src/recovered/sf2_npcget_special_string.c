#include "sf/recovered.h"

int NPCGetSpecialString(int index, int type)
{
    extern struct { int count; short category[6]; short subtype[6]; unsigned char type[8]; int string[6]; } gSpecialNPCTable;
    int category = gameObjectsInfo[index * 76 + 42];
    int subtype = *(short *)(gameObjectsInfo + index * 76 + 74);
    int count = gSpecialNPCTable.count;
    int i;
    for (i = 0; i < count; i++) {
        if (gSpecialNPCTable.type[i] == type && gSpecialNPCTable.category[i] == category && gSpecialNPCTable.subtype[i] == subtype)
            return gSpecialNPCTable.string[i];
    }
    return 0;
}
