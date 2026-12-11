#include "sf/recovered.h"

/* AUTHORED name: OBJ_EFX.BNR +0x0000, the module's message dispatcher. */
void OBJ_EFX_0000(uint8_t *message)
{
    extern void EFFECTSObjInit(uint8_t *gobj, int32_t variant);
    extern void EfxMissionCallback(uint8_t *gobj);
    extern void GameCameraSetScrimScrollRate(char *camera, int32_t rate);
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t scale, int32_t mode);
    extern void ParticleFireHide(int16_t index);
    extern char *gPlayerCameraF8;
    extern int32_t D_8011F70C;
    register uint8_t *gobj __asm__("$16") =
        (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 8)];
    register char *camera __asm__("$6") = gPlayerCameraF8;
    register uint32_t type __asm__("$4") = *(uint16_t *)message;
    register uint32_t variant __asm__("$5") = gameObjectsInfo[*(int16_t *)(gobj + 2) * 76 + 42];
    register uint32_t showMessage __asm__("$3") = 5;

    if (type == showMessage) {
        gobj[0] |= 0x40;
        if (variant != 78) {
            int32_t position[3];
            int32_t *frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
            int32_t *where;
            position[0] = frame[5];
            position[1] = frame[6];
            position[2] = frame[7];
            position[1] = -position[1];
            where = position;
            if (variant == 79)
                ParticleFireShow(*(int16_t *)(gobj + 2), where, 3072, 0);
            else if (variant == 94)
                ParticleFireShow(*(int16_t *)(gobj + 2), where, 4096, 1);
        } else {
            if (!D_8011F70C)
                GameCameraSetScrimScrollRate(camera, gobj[1]);
            D_8011F70C++;
        }
    } else if (type == 4) {
        gobj[0] &= ~0x40;
        if (variant != 78) {
            ParticleFireHide(*(int16_t *)(gobj + 2));
        } else {
            if (--D_8011F70C <= 0) {
                GameCameraSetScrimScrollRate(camera, 0);
                D_8011F70C = 0;
            }
        }
    } else if (type == 9) {
        if ((gobj[0] & 0x40) && variant == 79) {
            int16_t *level = sf2_level_index;
            /* The loaded mission implementations share a call address. */
            if (*level == 16)
                EfxMissionCallback(gobj);
            if (*level == 19)
                EfxMissionCallback(gobj);
        }
    } else if (type == 2) {
        if (variant == 78)
            D_8011F70C = 0;
        EFFECTSObjInit(gobj, variant);
    }
}
