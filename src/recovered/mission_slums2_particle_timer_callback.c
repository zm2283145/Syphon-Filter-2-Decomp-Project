#include "sf/recovered.h"

/* SLUMS2.OVL +0x28: particle effect timed callback. */
void iSlums2ParticleTimerCallback(uint8_t *object)
{
    extern uint8_t *ParticleFindGroup(int16_t index);
    extern int32_t rsin(int32_t angle);
    extern void ParticleFireHide(int16_t index);
    extern void ParticleFireShow(int16_t index, SfVector3Words12 *position,
                                 int32_t strength, int32_t mode);
    int32_t time = *(int32_t *)(object + 4);
    if (time < 128) {
        uint8_t *group = ParticleFindGroup(*(int16_t *)(object + 2));
        if (group) {
            int32_t wave = rsin(time << 4);
            int32_t direction[3];
            int32_t scale;
            group[43] = ((wave << 3) + (wave << 2)) >> 12;
            direction[0] = *(int16_t *)(group + 24);
            direction[1] = *(int16_t *)(group + 26);
            direction[2] = *(int16_t *)(group + 28);
            scale = (wave + 2) << 1;
            GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
            direction[0] = (scale * direction[0]) >> 12;
            direction[1] = (scale * direction[1]) >> 12;
            direction[2] = (scale * direction[2]) >> 12;
            group[46] = 15;
            *(uint32_t *)(group + 8) |= 16;
        }
    } else if (time == 128) {
        ParticleFireHide(*(int16_t *)(object + 2));
    } else if (time == 192) {
        SfMatrixTranslation32View *frame;
        SfVector3Words12 position;
        frame = ((SF2MissionActor *)object)->node->frame;
        position.word[0] = frame->translation.word[0];
        position.word[1] = frame->translation.word[1];
        position.word[2] = frame->translation.word[2];
        position.word[1] = -(int32_t)position.word[1];
        ParticleFireShow(*(int16_t *)(object + 2), &position, 0, 0);
        time = -1;
    }
    time++;
    *(int32_t *)(object + 4) = time;
}
