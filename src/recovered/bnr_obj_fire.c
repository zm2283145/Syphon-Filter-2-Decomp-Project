#include "sf/recovered.h"

/* AUTHORED name: OBJ_FIRE.BNR +0x0000, the module's message dispatcher. */
void OBJ_FIRE_0000(uint8_t *message)
{
    extern void FIREObjInit(uint8_t *gobj);
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t scale, int32_t mode);
    extern void ParticleFireHide(int16_t index);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern uint8_t D_8011F68C;
    register SfAddress *objects __asm__("$7") = gGobjArray;
    register uint8_t *gobj __asm__("$16") =
        (uint8_t *)(uintptr_t)objects[*(int32_t *)(message + 8)];
    register uint32_t type __asm__("$6") = *(uint16_t *)message;
    register uint32_t variant __asm__("$5") = gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 42];
    register uint32_t showMessage __asm__("$3") = 5;

    if (type == showMessage) {
        int32_t *frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        int32_t position[3];
        register int32_t scale __asm__("$18");
        register int32_t mode __asm__("$17");
        position[0] = frame[5];
        position[1] = frame[6];
        position[2] = frame[7];
        position[1] = -position[1];
        if (variant == 26)
            scale = 2457;
        else if (variant == 27)
            scale = 2048;
        else if (variant == 28)
            scale = 1228;
        else
            scale = 300;
        mode = 2;
        __asm__ ("" : "=r"(mode) : "0"(mode));
        gobj[0] |= 0x40;
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 0, 1);
        ParticleFireShow(*(int16_t *)(gobj + 2), position, scale, mode);
        ObjectSmallFireSndStart(gobj);
    } else if (type == 4) {
        gobj[0] &= ~0x40;
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        ParticleFireHide(*(int16_t *)(gobj + 2));
        ObjectSmallFireSndStop(gobj);
    } else if (type == 24) {
        uint8_t *other = (uint8_t *)(uintptr_t)objects[*(int32_t *)(message + 4)];
        if (*(int16_t *)(*(uint8_t **)(other + 24) + 8) > 0 && !D_8011F68C)
            SysPostMessage(12, 4, 666, *(int16_t *)(other + 2), 0, 0, 0, 0);
    } else if (type - 18 < 2 ||
               (type == 40 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0)) {
        gobj[39] |= 2;
        *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = -1;
    } else if (type == 2) {
        FIREObjInit(gobj);
    }
}
