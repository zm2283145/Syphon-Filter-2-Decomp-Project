#include "sf/recovered.h"

/* SF2 COLO mission overlay routines (agent ovl-b). ColoInit and the callee/
 * global names are January 2000 prototype SYPHON.MAP names. The prototype map
 * lists no static COLO symbols, so iColoDamageDestroyedCallback,
 * iColoUseCallback and the mColo* statics are AUTHORED
 * names (not original). Struct field names are authored observations. */

void iColoDamageDestroyedCallback(int16_t index)
{
    extern uint8_t mColoTimerRunning;
    uint8_t *gobj = (uint8_t *)gGobjArray[index];
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 11
        && (gobj[0] & 0x20) && mColoTimerRunning)
        iColoTimerEndCallback();
}

void iColoUseCallback(int16_t index)
{
    extern uint8_t mColoTimerRunning;
    extern uint8_t *gLevData2;
    extern SF2PlayerInfoView gPlayerInfo;
    extern void InterfaceStartCountdown(SfAddress countdown, int32_t time,
                                        int32_t mode, void (*callback)(void));
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 11) {
        mColoTimerRunning = 1;
        InterfaceStartCountdown(gPlayerInfo.countdown_d8,
                                *(int16_t *)(gLevData2 + 42), 0,
                                iColoTimerEndCallback);
    }
}

void ColoInit(void)
{
    extern uint8_t mColoTimerRunning;
    extern int32_t mColoState_C964;
    extern int32_t mColoState_C968;
    extern uint8_t mColoFlag_C96C;
    extern SF2PlayerInfoView gPlayerInfo;
    extern void CASRequestAction(int16_t id, int32_t action);
    extern void iColoDamageDestroyedCallback(int16_t index);
    extern void iColoUseCallback(int16_t index);
    mColoState_C964 = 0;
    mColoState_C968 = 0;
    mColoFlag_C96C = 0;
    mColoTimerRunning = 0;
    DamageSetDestroyedCallback((uint32_t)iColoDamageDestroyedCallback);
    UseSetLevSpecObjCallback((uint32_t)iColoUseCallback);
    if (gContinueLevel[0] == 0)
        CASRequestAction((*(int16_t **)&gPlayerInfo)[1], 114);
}

