#include "sf/recovered.h"

void LevelGameOverMsg(void)
{
    extern uint8_t gMultiPlayerFlag_l[] __asm__("gMultiPlayerFlag");
    extern uint8_t mGameOverMsgFlag;
    extern uint8_t mMissionFailedMsgFlag;
    extern char *gStringTable[];
    extern int strlen(const char *);
    extern void LevelMissionCenterMsg(char *text, int width, int flag);
    char **text;
    if (gMultiPlayerFlag_l[0]) return;
    if (mGameOverMsgFlag) return;
    mGameOverMsgFlag = 1;
    if (mMissionFailedMsgFlag) return;
    text = &gStringTable[8];
    LevelMissionCenterMsg(*text, strlen(*text) * 2 + 84, 0);
}
