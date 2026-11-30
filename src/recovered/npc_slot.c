#include "sf/recovered.h"

void NPCUninitSlot(SfNpcSlot *slot)
{
    SfNpcFlags *flags = (SfNpcFlags *)(uintptr_t)slot->flags_owner_1c;
    flags->flags_0c |= 0xf00u;
    slot->word_14 = 0;
    slot->word_0c = 0;
}
