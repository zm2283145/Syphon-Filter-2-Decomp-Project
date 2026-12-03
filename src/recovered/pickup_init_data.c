#include "sf/recovered.h"

void PickupInitData(void)
{
    typedef struct { int32_t count; int16_t object[25]; int16_t string[25]; int16_t message[25]; int32_t data[25]; int32_t flags[25]; } SfUseStringTable;
    typedef struct { int32_t count; int16_t object[4]; int16_t string[4]; int32_t data[4]; } SfLockedStringTable;
    extern SfUseStringTable gUseStringTable;
    extern SfLockedStringTable gLockedStringTable;
    extern int32_t gNextTickAllowMsgLongText;
    extern int32_t gExeTick_far[];
    extern uint8_t gDeviceDetonated;
    int32_t i;
    gUseStringTable.count = 0;
    gNextTickAllowMsgLongText = gExeTick_far[0];
    for (i = 0; i < 25; i++) {
        gUseStringTable.object[i] = -1;
        gUseStringTable.string[i] = -1;
        gUseStringTable.message[i] = -1;
        gUseStringTable.data[i] = 0;
        gUseStringTable.flags[i] = 0;
    }
    gLockedStringTable.count = 0;
    for (i = 0; i < 4; i++) {
        gLockedStringTable.object[i] = 0;
        gLockedStringTable.string[i] = 0;
        gLockedStringTable.data[i] = 0;
    }
    gDeviceDetonated = 0;
    UseSetLevSpecObjCallback(0);
}
