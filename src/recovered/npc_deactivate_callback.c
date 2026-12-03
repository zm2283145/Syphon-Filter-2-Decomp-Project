#include "sf/recovered.h"

extern SfAddress mNPCDeactivateCallback;

SfAddress NPCSetDeactivateCallback(SfAddress callback)
{
    SfAddress previous = mNPCDeactivateCallback;

    mNPCDeactivateCallback = callback;
    return previous;
}
