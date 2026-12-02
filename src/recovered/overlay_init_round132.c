#include "sf/recovered.h"

void iObjectBeamAttachFlashlightVehicle(uint8_t *object, uint8_t *source)
{
    typedef struct ObjectRecord {
        uint8_t before[0x24];
        SfAddress handle;
        uint8_t after[76 - 0x28];
    } ObjectRecord;
    extern uint8_t *InitCallee_80025AD0(int32_t size);
    extern void InitCallee_80017624(uint8_t *beam);
    extern void InitCallee_80046950(uint8_t *object, int32_t kind);
    extern void InitCallee_80024000(uint8_t *value);
    extern void InitCallee_800241D8(SfAddress a, SfAddress b);
    extern SfAddress InitGlobal_8011EEF8;
    uint8_t *handle = InitCallee_80025AD0(8);
    uint8_t *beam = InitCallee_80025AD0(0x50);
    *(SfAddress *)handle = (SfAddress)(uintptr_t)beam;
    InitCallee_80017624(beam);
    *(uint32_t *)(*(SfAddress *)handle + 4) |= 2;
    ((ObjectRecord *)(uintptr_t)InitGlobal_8011EEF8)[*(int16_t *)(object + 2)].handle =
        (SfAddress)(uintptr_t)handle;
    object[0] |= 2;
    InitCallee_80046950(object, 2);
    InitCallee_80024000((uint8_t *)(uintptr_t)(*(SfAddress *)handle + 8));
    {
        SfAddress beamAddress = *(SfAddress *)handle;
        SfAddress sourceAddress = *(SfAddress *)(source + 8);
        InitCallee_800241D8(*(SfAddress *)(beamAddress + 8),
                             *(SfAddress *)(sourceAddress + 0xC));
    }
    *(uint32_t *)(handle + 4) &= 0xFFFEFFFF;
    source[0] |= 2;
    *(uint16_t *)(handle + 4) = *(uint16_t *)(source + 2);
}
