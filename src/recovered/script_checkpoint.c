#include "sf/recovered.h"

/* ssCheckpoint: SYPHON.MAP name (SF2 port of the SF3 main-b source). gMissionFailed is the SF2 prototype SYPHON.MAP counterpart name (absolute
 * byte here). The checkpoint message routine name is a guess. */

void ssCheckpoint(void)
{
    extern uint8_t gMissionFailedFar[] __asm__("gMissionFailed");
    extern SfAddress gPlayerInfo;

    void LevelCheckpointMsg(void);

    uint32_t SaveCreateContinue(void);
    if (gMissionFailedFar[0] == 0) {
        SfAddress player = gPlayerInfo;

        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(player + 0x18u) + 8u) > 0) {
            if (*(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(player + 0x10u) + 0xcu) != 6) {
                LevelCheckpointMsg();
                SaveCreateContinue();
            }
        }
    }
}
