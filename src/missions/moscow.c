#include "sf/recovered.h"

/* Small mission-overlay routines.  Function and global names come from the
 * prototype SYPHON.MAP where a counterpart exists;names marked AUTHORED
 * have no map counterpart. */

/* MOSCOW.OVL +0x28; registered by MoscowInit via DamageSetDestroyedCallback. */
void iMoscowDamageDestroyedCallback(int16_t index)
{
    extern uint8_t *gameObjectsInfo;
    extern void ObjectIDGetPosition(int32_t index, int32_t *out);
    extern void ParticleFireShow(int32_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ParticleFireFade(int32_t index);
    int32_t position[4];
    if (gameObjectsInfo[index * 76 + 42] == 93) {
        ObjectIDGetPosition(index, position);
        ParticleFireShow(index, position, 2048, 2);
        ParticleFireFade(index);
    }
}

/* MOSCOW.OVL +0xA4 (map MoscowInit). */
void MoscowInit(void)
{
    DamageSetDestroyedCallback((uint32_t)(uintptr_t)iMoscowDamageDestroyedCallback);
}
