#include "sf/recovered.h"

int EGSAnimInitBox(int *box, short *def)
{
    extern void EGSDisplayGetSectorBox(short *, int *);
    unsigned int flags = box[10];
    if (flags & 0x4000000) {
        box[0] = def[5];
        box[1] = def[6];
        box[2] = def[7];
        box[4] = def[8];
        box[5] = def[9];
        box[6] = def[10];
    } else if (flags & 0x1000000) {
        EGSDisplayGetSectorBox(def, box);
    }
    return 0;
}
