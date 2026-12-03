#include "sf/recovered.h"

/* StringContactMeiXingMsg: SYPHON.MAP name and globals; ported from SF3 main-b. The button lookup is the
   inline helper iStringGetButtonForAction (include/sf/recovered.h). Compiled with gcc-2.7.2-psx. */

int32_t StringContactMeiXingMsg(void)
{
    extern char mContactLianXingMsg[];
    extern char *gStringTable[];
    extern int32_t gContactLianXingMsgH;
    extern int32_t InterfaceMessage(uint32_t a, char *message, uint32_t c);
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void);
    extern void SysExeTickQueueTimer(void (*callback)(void), uint32_t ticks, uint32_t argument);
    extern void TextStringMakeNoise(int32_t ticket, uint32_t noise);
    char *button = iStringGetButtonForAction(1);
    sprintf(mContactLianXingMsg, (char *)gStringTable[27], button);
    gContactLianXingMsgH = InterfaceMessage(0, mContactLianXingMsg, 100);
    SysExeTickQueueTimer(LevelRemoveContactMeiXingMsgForAddingObjectiveMsg, 99, 0xE0C00000);
    TextStringMakeNoise(gContactLianXingMsgH, 1);
    return gContactLianXingMsgH;
}
