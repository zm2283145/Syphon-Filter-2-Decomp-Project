#include "sf/recovered.h"

void snd_InitLoader(void)
{
    gTransfering = 0;
    gTransferDoneCallback = 0;
    gBankListHead = 0;
    gMIDIListHead = 0;
}

uint32_t snd_IsCurrentTransferComplete(void)
{
    return gTransfering == 0;
}

SfAddress snd_FindMIDIBlock(uint32_t id)
{
    SfAddress block = gMIDIListHead;
    while (block != 0 && ((SfMidiNode *)(uintptr_t)block)->id != id)
        block = ((SfMidiNode *)(uintptr_t)block)->next;
    return block;
}
