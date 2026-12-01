#include "sf/recovered.h"

int32_t GameVelocityToMilesPerHour(int32_t value)
{
    return ((value / 4096) * 72000) / 168960;
}

int32_t snd_GetDopplerPitchMod(int32_t value)
{
    return (value * 3 * 127 * 4) / 741;
}
