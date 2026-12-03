#include "sf/recovered.h"

void iLevelMissionFailedFade(int arg)
{
    extern char *gPlayerInfo;
    extern void iLevelGameOverFade(int);
    *(*(char **)(*(char **)(gPlayerInfo + 0x20) + 0xdc) + 0x15) = 1;
    iLevelGameOverFade(arg);
}
