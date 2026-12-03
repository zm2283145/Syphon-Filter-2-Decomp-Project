#include "sf/recovered.h"

void PhysicsGobjRegisterForce(uint8_t *gobj, int *force)
{
    int v[3];
    int *p;
    int mass;
    if (!gobj || !*(uint8_t **)(gobj + 12))
        return;
    mass = *(int *)(*(uint8_t **)(gobj + 12) + 288);
    if (mass <= 0)
        return;
    if (mass != 4096) {
        p = v;
        p[0] = EGSMathFIXDiv(force[0], mass);
        p[1] = EGSMathFIXDiv(force[1], mass);
        p[2] = EGSMathFIXDiv(force[2], mass);
        *(int *)(*(uint8_t **)(gobj + 12) + 112) += v[0];
        *(int *)(*(uint8_t **)(gobj + 12) + 116) += v[1];
        *(int *)(*(uint8_t **)(gobj + 12) + 120) += v[2];
    } else {
        *(int *)(*(uint8_t **)(gobj + 12) + 112) += force[0];
        *(int *)(*(uint8_t **)(gobj + 12) + 116) += force[1];
        *(int *)(*(uint8_t **)(gobj + 12) + 120) += force[2];
    }
}
