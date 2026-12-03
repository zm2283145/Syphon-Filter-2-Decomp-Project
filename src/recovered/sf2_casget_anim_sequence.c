#include "sf/recovered.h"

short *CASGetAnimSequence(short *object, int action, int variant)
{
    struct sequence { short action; short variant; char pad[16]; };
    extern struct sequence *gCASAnimSeqList[];
    short id = object[1];
    short count;
    int i;
    if (id == -1)
        return 0;
    count = ((unsigned char *)object)[9];
    for (i = 0; i < count; i++) {
        struct sequence *sequence = &gCASAnimSeqList[id][i];
        if (sequence->action < 0 || sequence->action == 0)
            return (short *)sequence;
        if (sequence->action == action) {
            if (sequence->variant == 0 || sequence->variant == variant)
                return (short *)sequence;
        }
    }
    return 0;
}

