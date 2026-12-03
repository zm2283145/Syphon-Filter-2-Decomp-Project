#include "sf/recovered.h"

/* TITLE.OVL routines recovered by agent ovl-a.  Function and global names are
 * the prototype SYPHON.MAP names. */

void iReinitMpInfo(void)
{
    typedef struct { uint8_t unknown_00[40]; int32_t word[7]; } SfMpGameInfo68;
    extern SfMpGameInfo68 gMpGameInfo[];
    SfMpGameInfo68 *info;
    int32_t i;
    for (i = 0; i < 2; i++) {
        info = &gMpGameInfo[i];
        info->word[0] = 0;
        info->word[1] = 0;
        info->word[2] = 0;
        info->word[3] = 0;
        info->word[4] = 0;
        info->word[5] = 0;
        info->word[6] = 0;
    }
}
