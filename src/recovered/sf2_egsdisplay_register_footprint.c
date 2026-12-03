#include "sf/recovered.h"

void EGSDisplayRegisterFootprint(uint8_t *footprint, int texture, int sector)
{
    typedef struct SfFootVector { int x, y, z; } SfFootVector;
    extern void EGSDisplayRegisterDamage(SfFootVector *position, int sector, SfFootVector *normal, int texture, int type);
    SfFootVector normal;
    SfFootVector position;
    position.x = *(int *)(footprint + 20);
    position.y = *(int *)(footprint + 24);
    position.z = *(int *)(footprint + 28);
    position.y = -position.y;
    normal.x = *(short *)(footprint + 4);
    normal.y = *(short *)(footprint + 10);
    normal.z = *(short *)(footprint + 16);
    normal.y = -normal.y;
    normal.x = -normal.x;
    normal.y = -normal.y;
    normal.z = -normal.z;
    EGSDisplayRegisterDamage(&position, sector, &normal, texture, 666);
}
