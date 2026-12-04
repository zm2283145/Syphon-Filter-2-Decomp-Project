#include "sf/recovered.h"

/* CollisionGetBox / CollisionHumanSphere2Cylinder: SYPHON.MAP names (retail 0x8009C7C4 and 0x8009C908, both 324 bytes; Sphere2Cylinder calls CollisionGetHumanSphereCenter, EGSFrameTransformPoint, CollisionGetBox as in SF2). CollisionGetBox copies the model box, flips Y and swaps min/max Y through the engine's inlined generic swap; the cylinder radius falls back to the largest box extent via a max helper. */

void CollisionGetBox(uint8_t *gobj, SfCollisionBox *box)
{
    *box = **(SfCollisionBox **)(*(uint8_t **)(gobj + 8) + 0x10);
    box->min[1] = -box->min[1];
    box->max[1] = -box->max[1];
    iCollisionSwap(&box->min[1], &box->max[1], 4);
}

int32_t CollisionHumanSphere2Cylinder(uint8_t *human, int32_t radius, int32_t cylinder_radius, uint8_t *gobj)
{
    typedef struct SfSphereCenter { int32_t x, y, z, pad; } SfSphereCenter;
    SfSphereCenter center;
    SfCollisionBox box;
    int32_t r;
    int32_t hit = 0;

    CollisionGetHumanSphereCenter(human, radius, &center.x);
    EGSFrameTransformPoint((uint32_t *)&center, 0, *(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), (uint32_t *)&center);
    CollisionGetBox(gobj, &box);
    if (center.y >= box.min[1] - radius && center.y <= box.max[1] + radius) {
        r = cylinder_radius;
        if (r < 0)
            r = iCollisionMax(iCollisionMax(iCollisionMax(-box.min[0], box.max[0]), -box.min[2]), box.max[2]);
        if (center.x * center.x + center.z * center.z <= (r + radius) * (r + radius))
            hit = 1;
    }
    return hit;
}

/* CollisionHumanSphere2Box (SYPHON.MAP; port of SF3 main-b): the human sphere center, in the gobj's frame, against
 * the gobj's box grown by radius + extra. */
uint8_t CollisionHumanSphere2Box(uint8_t *human, int32_t radius, int32_t extra, uint8_t *gobj)
{
    typedef struct SfSphereCenter { int32_t x, y, z, pad; } SfSphereCenter;
    SfSphereCenter center;
    SfCollisionBox box;
    uint8_t inside;

    CollisionGetHumanSphereCenter(human, radius, &center.x);
    EGSFrameTransformPoint((uint32_t *)&center, 0, *(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), (uint32_t *)&center);
    CollisionGetBox(gobj, &box);
    iCollisionIsPointInBox(&center.x, &box, radius + extra, &inside);
    return inside;
}