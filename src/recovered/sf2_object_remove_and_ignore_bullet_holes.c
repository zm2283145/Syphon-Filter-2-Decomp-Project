#include "sf/recovered.h"

void ObjectRemoveAndIgnoreBulletHoles(unsigned char *object)
{
    extern void EGSDisplayRemoveDamage(unsigned char *);
    if (object[0x24] & 0x80) {
        object[0x24] &= 0x7f;
        EGSDisplayRemoveDamage(object);
    }
}
