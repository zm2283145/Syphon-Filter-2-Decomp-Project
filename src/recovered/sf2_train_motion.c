#include "sf/recovered.h"

void SF2Mission_TrainCopyVector(uint8_t *object, void *out)
{
    typedef struct { int32_t x, y, z, pad; } TrainVector;
    uint8_t *state = *(uint8_t **)(object + 12);

    *(TrainVector *)out = *(TrainVector *)(state + 0x130);
}

int32_t SF2Mission_TrainReachedLimit(uint8_t *object)
{
    uint8_t *state = *(uint8_t **)(object + 12);

    return *(int32_t *)(state + 0x128) >= *(int32_t *)(state + 0x140);
}

int32_t SF2Mission_TrainCyclePhase(int32_t tick, int32_t period)
{
    return ((tick % period) * 4096) / period;
}

int32_t SF2Mission_TrainScale(int32_t amplitude, int32_t factor)
{
    return (amplitude * factor) / 4096;
}

int32_t SF2Mission_TrainOscillation(int32_t amplitude, int32_t tick, int32_t period)
{
    extern int32_t rsin(int32_t phase);
    extern int32_t SF2Mission_TrainScale(int32_t, int32_t);
    extern int32_t SF2Mission_TrainCyclePhase(int32_t, int32_t);

    return SF2Mission_TrainScale(amplitude, rsin(SF2Mission_TrainCyclePhase(tick, period)));
}

void SF2Mission_TrainApplyOscillation(uint8_t *object, int32_t amplitude, int32_t periodX, int32_t periodY, int32_t periodZ)
{
    typedef struct { int32_t x, y, z, pad; } TrainVector;
    extern int32_t SF2Mission_TrainOscillation(int32_t, int32_t, int32_t);
    extern int32_t trainTick;
    TrainVector offset;
    TrainVector wave;

    memset(&wave, 0, sizeof(wave));
    wave.x = SF2Mission_TrainOscillation(amplitude, trainTick, periodX);
    wave.y = SF2Mission_TrainOscillation(amplitude, trainTick, periodY);
    wave.z = SF2Mission_TrainOscillation(amplitude, trainTick, periodZ);
    offset = wave;
    *(int32_t *)(*(uint8_t **)(object + 12) + 0x70) += offset.x;
    *(int32_t *)(*(uint8_t **)(object + 12) + 0x74) += offset.y;
    *(int32_t *)(*(uint8_t **)(object + 12) + 0x78) += offset.z;
}
