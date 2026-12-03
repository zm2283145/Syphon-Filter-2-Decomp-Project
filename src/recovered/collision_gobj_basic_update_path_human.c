#include "sf/recovered.h"

/* CollisionGobjBasicUpdate_PathHuman: SYPHON.MAP name; path update for humans using the CAS hip motion (or the bounding-box height). iCollisionPathZeroVector (0x8010AA60, all-zero rodata vector) is an authored name. Ported from SF3 main-b. gcc-2.7.2-psx. */

void CollisionGobjBasicUpdate_PathHuman(uint8_t *gobj)
{
    typedef struct SfPathVector {
        int32_t vx, vy, vz, pad;
    } SfPathVector;
    typedef struct SfPathVector3 {
        int32_t vx, vy, vz;
    } SfPathVector3;
    extern const SfPathVector iCollisionPathZeroVector;
    extern int8_t *CASGetHipMotion(int32_t id);
    extern void iCollisionGobjBasicUpdate_Path(uint8_t *gobj, uint8_t *frame, SfPathVector *position,
                                               SfPathVector *motion, int32_t human);
    SfPathVector position;
    SfPathVector motion;
    uint8_t *frame;
    int8_t *hip;

    motion = iCollisionPathZeroVector;
    frame = *(uint8_t **)(gobj + 0x0c);
    position = *(SfPathVector *)frame;
    hip = CASGetHipMotion(*(int16_t *)(gobj + 2));
    if (hip) {
        motion.vz -= hip[2] << 12;
        motion.vx -= hip[0] << 12;
        position.vy -= hip[1];
    } else {
        SfPathVector offset;
        SfPathVector3 box;

        offset = iCollisionPathZeroVector;
        box.vx = *(int16_t *)(frame + 0x108);
        box.vy = *(int16_t *)(frame + 0x10a);
        box.vz = *(int16_t *)(frame + 0x10c);
        box.vy -= 6;
        position.vy = box.vy + offset.vy;
    }
    iCollisionGobjBasicUpdate_Path(gobj, frame, &position, &motion, 1);
}

/* CollisionGobjBasicUpdate_Path: SYPHON.MAP name; the non-human path update (no hip motion). gcc-2.7.2-psx. */
void CollisionGobjBasicUpdate_Path(uint8_t *gobj)
{
    typedef struct SfPathVector {
        int32_t vx, vy, vz, pad;
    } SfPathVector;
    extern const SfPathVector path_zero_vector __asm__("iCollisionPathZeroVector");
    extern void path_update(uint8_t *gobj, uint8_t *frame, SfPathVector *position, SfPathVector *motion,
                            int32_t human) __asm__("iCollisionGobjBasicUpdate_Path");
    SfPathVector position;
    SfPathVector motion;
    uint8_t *frame;

    motion = path_zero_vector;
    frame = *(uint8_t **)(gobj + 0x0c);
    position = *(SfPathVector *)frame;
    path_update(gobj, frame, &position, &motion, 0);
}
