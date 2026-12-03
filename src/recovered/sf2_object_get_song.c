#include "sf/recovered.h"

int ObjectGetSong(int category, int subtype, int type, int *flag, int *song)
{
    extern struct { int count; short category[8]; short subtype[8]; short song[8]; unsigned char flag[8]; int type[8]; } gObjectSoundTable;
    int count = gObjectSoundTable.count;
    int i;
    for (i = 0; i < count; i++) {
        if (gObjectSoundTable.type[i] == type && gObjectSoundTable.category[i] == category
            && (gObjectSoundTable.subtype[i] == subtype || gObjectSoundTable.subtype[i] == -1)) {
            if (gObjectSoundTable.song[i] != -1) {
                *song = gObjectSoundTable.song[i];
                *flag = gObjectSoundTable.flag[i];
                return 1;
            }
            *song = gObjectSoundTable.song[i];
            return 0;
        }
    }
    return 0;
}
