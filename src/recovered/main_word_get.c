#include "sf/recovered.h"

/* LOSOverrideGetValue: AUTHORED name (retail-only getter, no SYPHON.MAP symbol; renamed from the generic
 * MainFunction_8008357C). Returns the value LOSOverride stores in mLosOverride[3]; iPlayerHandleWeapons calls it. */
uint32_t LOSOverrideGetValue(void)
{
    extern uint32_t mLosOverride[];
    return mLosOverride[3];
}
