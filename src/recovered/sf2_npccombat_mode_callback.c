#include "sf/recovered.h"

SfAddress NPCCombatModeCallback(SfAddress callback)
{
    extern SfAddress mNPCCombatModeCallback;
    SfAddress previous = mNPCCombatModeCallback;

    mNPCCombatModeCallback = callback;
    return previous;
}
