#include "sf/recovered.h"

/* InitScenery: SYPHON.MAP name (SF2 port of the SF3 main-b source; SF2 offsets the track base by -182). gRestartFlag and gTrackBase are SF2 prototype SYPHON.MAP counterpart names.
 * gPlayerInfoFar aliases gPlayerInfo (absolute addressing). */

void InitScenery(void)
{
    extern uint8_t gRestartFlag;

    extern int32_t gTrackBase;

    extern SfAddress gPlayerInfoFar[];
    int32_t track = *(int32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfoFar[0] + 8u) + 0xcu) + 0x14u);

    gRestartFlag = 1;
    gTrackBase = track - 182;
}
