#include "sf/recovered.h"

/* NPCDebugGetNoDamageFlag: SYPHON.MAP name (prototype 0x8007a5c4, same 12 bytes; renamed from the generic
 * MainFunction_8007B740). Returns 1 while NPC shooting is disabled (shootFlag clear). */
int32_t NPCDebugGetNoDamageFlag(void)
{
    extern uint32_t shootFlag;
    return shootFlag == 0;
}
