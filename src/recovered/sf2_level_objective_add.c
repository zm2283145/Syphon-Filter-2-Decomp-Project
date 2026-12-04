#include "sf/recovered.h"

/* LevelObjectiveAdd: SYPHON.MAP name (ported from the SF3 main-a match) (276 bytes in both games). Marks objective 'bit' as added
 * (three objective masks at +12/+16/+20) the first time it is set, and - at most once per exe tick - announces it:
 * drops a pending contact message, plays the given quip (-1: none) and, without a quip, queues the delayed
 * objective message (the XA variant while the player radio is busy). Globals use the MAP names. */
void LevelObjectiveAdd(int32_t bit, int32_t quip)
{
    extern uint8_t *gObjectives;
    extern int32_t mLastTickAddedObjectives;
    extern uint8_t gAddingObjectiveViaQuip;
    extern uint8_t gPlayerRadioFlag;
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(int32_t a);
    extern int32_t ObjectDoQuip(int32_t quip);
    extern void iLevelAddingObjectiveMsgDelayed(void);
    extern void iLevelAddingObjectiveMsgDelayedByXA(void);
    uint8_t *obj = gObjectives;
    uint32_t mask;
    int32_t r;
    int16_t q;

    if (obj == 0)
        return;
    mask = 1 << bit;
    if (((uint32_t *)obj)[3] & mask)
        return;
    ((uint32_t *)obj)[3] |= mask;
    ((uint32_t *)obj)[4] |= mask;
    ((uint32_t *)obj)[5] |= mask;
    if (mLastTickAddedObjectives == gExeTick)
        return;
    if (gAddingObjectiveViaQuip)
        LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(0);
    gAddingObjectiveViaQuip = 0;
    q = quip;
    if (q != -1)
        r = ObjectDoQuip(q);
    else
        r = -1;
    if (r != -1) {
        gAddingObjectiveViaQuip = 1;
    } else if (gPlayerRadioFlag) {
        gAddingObjectiveViaQuip = 1;
        SysExeTickQueueTimer((SfAddress)iLevelAddingObjectiveMsgDelayedByXA, 1, 0);
    } else {
        SysExeTickQueueTimer((SfAddress)iLevelAddingObjectiveMsgDelayed, 1, 0);
    }
    mLastTickAddedObjectives = gExeTick;
}