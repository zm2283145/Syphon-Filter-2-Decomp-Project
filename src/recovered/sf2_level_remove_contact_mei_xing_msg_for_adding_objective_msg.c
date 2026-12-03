#include "sf/recovered.h"

void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void)
{
    extern unsigned char gAddingObjectiveViaQuip;
    extern int gStringTable[];
    extern void StringReplaceContactMeiXingMsg(int);
    if (gAddingObjectiveViaQuip) {
        gAddingObjectiveViaQuip = 0;
        StringReplaceContactMeiXingMsg(gStringTable[3]);
    }
}
