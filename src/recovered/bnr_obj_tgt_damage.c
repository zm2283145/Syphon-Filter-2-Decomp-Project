#include "sf/recovered.h"

void OBJ_TGT_0854(uint8_t *target, int32_t reason, int32_t source)
{
#define ANIM(obj) (*(uint8_t **)((obj) + 8))
#define MOTION(obj) (*(uint8_t * volatile *)((obj) + 12))
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
    extern void damageAtPosition(int32_t, int32_t *, uint32_t) __asm__("DamageExplosion");
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern void MovementAddGobj(uint8_t *);
    extern int32_t rand(void);
    extern void DamageGOBJDestroy(uint8_t *, uint8_t *, int16_t);
    extern void ObjectHugeExplosion(uint8_t *, int32_t);
    register uint8_t *obj __asm__("$18") = target;
    register int32_t mode __asm__("$16") = reason;
    register int32_t origin __asm__("$17");
    register int32_t fullMode __asm__("$19");
    volatile int32_t pos[4];
    volatile int32_t delta[4];
    register uint8_t *initialAnim __asm__("$2");
    register int32_t *frame __asm__("$3");
    register int32_t *position __asm__("$5");
    register int32_t owner __asm__("$4");
    register int32_t width __asm__("$2");
    register int32_t height __asm__("$2");
    register int32_t depth __asm__("$3");
    register uint32_t damageType __asm__("$6");

    __asm__ ("" : "=r"(obj), "=r"(mode) : "0"(obj), "1"(mode));
    initialAnim = ANIM(obj);
    __asm__ ("" : "=r"(initialAnim) : "0"(initialAnim));
    origin = source;
    frame = *(int32_t **)(initialAnim + 12);
    __asm__ ("" : "=r"(frame) : "0"(frame), "r"(origin));
    owner = origin;
    __asm__ ("" : "=r"(owner) : "0"(owner));
    width = frame[5];
    __asm__ ("" : "=r"(width) : "0"(width));
    position = (int32_t *)pos;
    __asm__ ("" : "=r"(position) : "0"(position));
    pos[0] = width;
    height = frame[6];
    __asm__ ("" : "=r"(height) : "0"(height));
    damageType = 0;
    __asm__ ("" : "=r"(damageType) : "0"(damageType));
    pos[1] = height;
    depth = frame[7];
    __asm__ ("" : "=r"(depth) : "0"(depth));
    pos[1] = -height;
    *(int32_t *)&pos[2] = depth;
    damageAtPosition(owner, position, damageType);

    fullMode = mode;
    __asm__ ("" : "=r"(fullMode) : "0"(fullMode));
    mode = (int16_t)mode;
    __asm__ ("" : "=r"(mode) : "0"(mode), "r"(fullMode));
    if (mode == 123) {
        uint8_t *anim = ANIM(obj);
        if (!(anim[10] & 8)) {
            obj[0x27] |= 2;
            ObjectRemoveAndIgnoreBulletHoles(obj);
        } else {
            EGSAnimShowDetailDef(anim);
            EGSDisplayRemoveDamage(obj);
        }
    } else if (mode == 124) {
        obj[0] |= 8;
        MovementAddGobj(obj);
        delta[2] = 0;
        *(int32_t *)&delta[0] = 0;
        delta[1] = (rand() % 10 * 327 + 3276) * 32;
        *(int32_t *)(MOTION(obj) + 0x70) += delta[0];
        *(int32_t *)(MOTION(obj) + 0x74) += delta[1];
        *(int32_t *)(MOTION(obj) + 0x78) += delta[2];
        {
            int32_t turn = rand() % 15 * 4096;
            delta[1] = 0;
            *(int32_t *)&delta[0] = (turn / 360) * 4096;
        }
        delta[2] = ((rand() % 15 * 4096) / 360) * 4096;
        *(int32_t *)(MOTION(obj) + 0xf0) += delta[0];
        *(int32_t *)(MOTION(obj) + 0xf4) += delta[1];
        *(int32_t *)(MOTION(obj) + 0xf8) += delta[2];
        ObjectRemoveAndIgnoreBulletHoles(obj);
        obj[0x24] |= 0x40;
    } else {
        int32_t reference;
        if (*(int16_t *)(gameObjectsInfo + 76 * OBJECT_ID(obj) + 0x4a)) {
            uint8_t *anim = ANIM(obj);
            if (!(anim[10] & 8)) {
                obj[0x27] |= 2;
                ObjectRemoveAndIgnoreBulletHoles(obj);
            } else {
                EGSAnimShowDetailDef(anim);
                EGSDisplayRemoveDamage(obj);
            }
        }
        reference = *(int32_t *)(gameObjectsInfo + 76 * OBJECT_ID(obj) + 0x30);
        if (reference != -1) {
            SfAddress *objects = gGobjArray;
            uint8_t *linked = (uint8_t *)(uintptr_t)objects[reference];
            uint8_t *attacker;
            *(int16_t *)(*(uint8_t **)(linked + 24) + 8) = 1;
            attacker = origin == -1 ? 0 : (uint8_t *)(uintptr_t)objects[origin];
            DamageGOBJDestroy(linked, attacker, 16);
        }
        {
            register int32_t explosionMode __asm__("$2") = (int16_t)fullMode;
            __asm__ ("" : "=r"(explosionMode) : "0"(explosionMode));
            if (explosionMode == 33)
                ObjectHugeExplosion(obj, origin);
        }
    }
#undef OBJECT_ID
#undef MOTION
#undef ANIM
}
