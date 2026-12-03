#include "sf/recovered.h"

void iPickupEquipSound(uint32_t sound)
{
    extern void SysPlaySong(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    SysPlaySong(1, 0x14, sound, 0);
}

void PickupObjectOpenCrate(uint32_t unused, int32_t index)
{
    extern void iPickupFromCrate(void);
    extern void SysExeTickQueueTimer(void (*callback)(void), uint32_t ticks, uint8_t *argument);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    if (!(object[0] & 0x20)) {
        SysExeTickQueueTimer(iPickupFromCrate, 16, object);
    }
}
