#include "sf/recovered.h"

void EGSDisplaySetScreenWashOutBrightness(uint8_t *display, uint8_t brightness)
{
    display[0x13c] = brightness;
}

void EGSDisplayRegisterInfraredModel(SfAddress model)
{
    gInfraredModel = model;
}

void EGSHMDSetAnimationFinishedCallback(SfAddress callback)
{
    mEGSHMDAnimationFinishedCallback = callback;
}

void GameCameraSetCollision(uint8_t *camera, uint8_t collision)
{
    camera[0x1298] = collision;
}

uint32_t SniperModeHasZoomScope(const SfSniperOwner *owner)
{
    const SfSniperModeState *state =
        (const SfSniperModeState *)(uintptr_t)owner->mode_state_20;
    return state->mode_204 - 2 < 2;
}

void JoystickDirInputDeactivate(const uint8_t *object, uint32_t value,
                                  uint8_t state)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *input =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xdc);
    *(uint32_t *)(input + 0x1fc) = value;
    input[0x200] = state;
}

void iJoystickUpdateLookState(const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *input =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xdc);
    *(uint32_t *)(input + 0x1f8) = 0;
}

uint32_t MovementGobjGetPivotPointHeightAboveLowestPoint(const uint8_t *object)
{
    const uint8_t *movement =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    int32_t pivot = *(const int16_t *)(movement + 0x10a);
    uint32_t lowest = *(const uint32_t *)(movement + 4);
    pivot -= 6;
    return lowest - (uint32_t)pivot;
}

void PickupSetDataIDs(uint32_t packed, uint16_t *bit6, uint16_t *data_id)
{
    uint32_t id = packed & 0x3f;
    uint32_t bit = (packed >> 6) & 1;
    *data_id = id;
    *bit6 = bit;
}
