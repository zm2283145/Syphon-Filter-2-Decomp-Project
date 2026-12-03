#include "sf/recovered.h"

void FadeCB(void)
{
    extern char *gPlayerInfo;
    extern unsigned char gPlayerRadioFlag;
    char *player = gPlayerInfo;
    if (player && !gPlayerRadioFlag && *(int *)(*(char **)(*(char **)(player + 0x20) + 0xe0) + 0x134) != 17)
        InterfaceSetMode(0, 1);
}
