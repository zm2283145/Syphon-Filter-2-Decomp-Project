#include "sf/recovered.h"

void MovementUpdateBeforeDisplay(void)
{
    extern void iMovementUpdateLoop1_0(void);
    extern void iMovementUpdateLoop1_001(void);
    extern void iMovementUpdateLoop1_01(void);
    extern void iMovementUpdateLoop1_1(void);
    extern void iMovementUpdateLoop1_2(void);
    extern void iMovementUpdateLoop2(void);
    extern void iMovementUpdateLoop3_0(void);
    extern void iMovementUpdateLoop3_01(void);
    extern void iMovementUpdateLoop3_1(void);
    extern void iMovementUpdateLoop3_2(void);
    extern void iMovementUpdateLoop4(void);
    extern void iMovementUpdateLoop5(void);
    extern void iMovementUpdateLoop7(void);
    extern void iMovementUpdateLoop8(void);
    extern void AnimateProcess(int);
    iMovementUpdateLoop1_0();
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop1_001());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop1_01());
    AnimateProcess(1);
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop1_1());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop1_2());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop2());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop3_0());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop3_1());
    iMovementUpdateLoop4();
    iMovementUpdateLoop3_01();
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop3_2());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop5());
    AnimateProcess(0);
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop7());
    SF_SCRATCHPAD_CALL_LAST(iMovementUpdateLoop8());
}
