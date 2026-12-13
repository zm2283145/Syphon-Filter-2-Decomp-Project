#include "sf/recovered.h"

void iHwayUpdate_8E0(int32_t unused)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { Vec pos; int16_t distance, id; } Nearby;
    typedef struct { SfFrame *frame; int16_t x, y, z, pad; } Item;
    typedef struct {
        uint32_t tag;
        uint16_t depth, unknown;
        uint32_t flags, color, xy0, uv0, xy1, uv1, xy2, uv2, xy3, uv3;
    } Poly;
    extern uint8_t *gPlayerInfo[];
    extern Item mHwayFrames_18F8[];
    extern Poly mHwayPolys_2840[];
    extern uint8_t mHwayLights_1C58[][44];
    extern Vec mHwayDirections_1F40[], mHwayPositions_23C0[];
    extern uint8_t mHwayFlag_1EC4;
    extern int32_t mHwayLightState_1F18[];
    extern int32_t iHwayRandomColor_7EC(void);
    extern void iHwayRemovePoly_678(int32_t, int32_t *, SfAddress);
    extern int32_t npcGetActive(int32_t, int32_t);
    extern void NPCPutFireOnNPCMove(int32_t);
    extern int32_t EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *, int32_t *, int32_t *);
    extern void EGSDisplaySetupTransformWorldToScreen(uint8_t *);
    extern void EGSDisplayTransformWorldToScreen(Vec *, Vec *);
    extern int rand(void);
    int32_t i, j, count = 0;
    uint8_t *display;
    uint8_t active = 0;
    int32_t *player = *(int32_t **)(gPlayerInfo[0] + 12);
    int32_t floor = *(int16_t *)((uint8_t *)player + 0x106);
    Nearby nearby[5];
    int32_t distance;
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define READ_POS(v, f) do { \
    SfFrame *src = (f); \
    (v).x = src->x_14; \
    (v).y = src->y_18; \
    (v).z = src->z_1c; \
    (v).y = -(v).y; \
} while (0)
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))

    /* Sort candidates by horizontal distance so the inner loop can stop early. */
    nearby[count].id = npcGetActive(0, 5);
    while (nearby[count].id >= 0) {
        uint8_t *npc = (uint8_t *)gGobjArray[nearby[count].id];
        if (!(**(uint32_t **)(npc + 28) & 1)) {
            nearby[count].pos = **(Vec **)(npc + 12);
            EGSGeometry_GetFuzzyXZDistancePoint2Point(&nearby[count].pos.x, player, &distance);
            nearby[count].distance = distance;
            count++;
        }
        nearby[count].id = npcGetActive(-1, 5);
    }
    for (i = count; i > 1; i--) {
        int32_t max = nearby[0].distance;
        int32_t index = 0;
        for (j = 1; j < i; j++) {
            if (nearby[j].distance > max) {
                max = nearby[j].distance;
                index = j;
            }
        }
        iCollisionSwap(&nearby[index], &nearby[i - 1], sizeof(Nearby));
    }

    display = **(uint8_t ***)(*(uint8_t **)(gPlayerInfo[0] + 32) + 224);
    EGSDisplaySetupTransformWorldToScreen(display);
    for (i = 0; i < 72; i++) {
        Vec p, q;
        int32_t range, delta;
        Poly *poly = &mHwayPolys_2840[i];
        Poly *next = &mHwayPolys_2840[i + 1];
        Item *item;
        SfFrame *frame;
        int16_t dx, dy;
        int32_t depth, red, green;
        if (!poly->tag)
            continue;
        item = &mHwayFrames_18F8[i];
        if (!active)
            active = 1;
        item->y -= 2;
        {
            SfFrame *src = item->frame;
            p.x = src->x_14;
            p.y = src->y_18;
            p.z = src->z_1c;
            p.y = -p.y;
        }
        if (item->y < 0 && p.y < floor) {
            iHwayRemovePoly_678(i, &p.x, (SfAddress)display);
            continue;
        }
        if (ABS(item->x / 2) > ABS((int32_t)item->frame->x_14 - mHwayPositions_23C0[i].x) ||
            ABS(item->y / 2) > ABS((int32_t)item->frame->y_18 - mHwayPositions_23C0[i].y) ||
            ABS(item->z / 2) > ABS((int32_t)item->frame->z_1c - mHwayPositions_23C0[i].z)) {
            p.x = item->x;
            p.y = item->y;
            p.z = item->z;
            EGSGeometry_VectorReflectAboutUnitNormal((uint32_t *)&p, (uint32_t *)&mHwayDirections_1F40[i], (uint32_t *)&p);
            mHwayDirections_1F40[i].x = 0;
            mHwayDirections_1F40[i].y = 0;
            mHwayDirections_1F40[i].z = 0;
            item->x = p.x >> 2;
            item->y = p.y >> 2;
            item->z = p.z >> 2;
        }
        READ_POS(p, item->frame);
        if (i < 71 && next->tag) {
            int32_t x, y, z;
            READ_POS(q, (mHwayFrames_18F8 + 1)[i].frame);
            x = ABS(q.x - p.x) >> 3;
            y = ABS(q.y - p.y) >> 3;
            z = ABS(q.z - p.z) >> 3;
            if (ABS(item->x) < x || ABS(item->y) < y || ABS(item->z) < z) {
                q.x -= p.x;
                q.y -= p.y;
                q.z -= p.z;
                q.x /= 4;
                q.y /= 4;
                q.z /= 4;
                q.x = p.x + q.x;
                q.y = p.y + q.y;
                q.z = p.z + q.z;
            }
        } else {
            q.x = p.x;
            q.y = p.y;
            q.z = p.z;
        }
        EGSDisplayTransformWorldToScreen(&q, &q);
        p.x += item->x;
        p.y += item->y;
        p.z += item->z;
        frame = item->frame;
        if (!frame->node) {
            frame->x_14 = p.x;
            frame->y_18 = -p.y;
            frame->z_1c = p.z;
        } else
            EGSFrameSetPosition(frame, 0, (uint32_t *)&p);
        if (q.z <= 0) {
            poly->xy0 = poly->xy1 = poly->xy2 = poly->xy3 = 0x04000400;
            continue;
        }
        p.x += item->x >> 1;
        p.y += item->y >> 1;
        p.z += item->z >> 1;
        EGSGeometry_GetFuzzyXZDistancePoint2Point(&p.x, player, &range);
        for (j = 0; j < count; j++) {
            Nearby *n = &nearby[j];
            if (ABS(n->distance - range) < 72) {
                EGSGeometry_GetFuzzyDistancePoint2Point(&p.x, &n->pos.x, &delta);
                if (delta < 72) {
                    NPCPutFireOnNPCMove(n->id);
                    n->distance = -72;
                }
            } else if (n->distance > range)
                break;
        }
        EGSDisplayTransformWorldToScreen(&p, &p);
        dx = p.x - q.x;
        dy = p.y - q.y;
        if (!mHwayDirections_1F40[i].x && !mHwayDirections_1F40[i].y && !mHwayDirections_1F40[i].z) {
            dy >>= 1;
            dx >>= 1;
        } else {
            dy >>= 2;
            dx >>= 2;
        }
        depth = q.z;
        if (p.z < depth)
            depth = p.z;
        {
            int32_t positive;
            register int32_t z __asm__("$2") = depth >> 2;
            positive = z > 0;
            __asm__("" : "=r"(positive) : "0"(positive));
            poly->depth = z & -positive;
        }
        /* Keep depth scaling and signed edge offsets in the retail registers. */
        {
            register int32_t adjusted __asm__("$2") = poly->depth * 3;
            adjusted /= 4;
            __asm__("" : "=r"(adjusted) : "0"(adjusted));
            {
                register int32_t y __asm__("$5") = dy;
                register int32_t x __asm__("$4") = dx;
                __asm__("" : "=r"(y), "=r"(x) : "0"(y), "1"(x));
                poly->depth = adjusted;
                {
                    int32_t width = y, height = x;
                    poly->xy0 = XY(q.x - width, -q.y - height);
                    poly->xy1 = XY(q.x + width, height - q.y);
                    poly->xy2 = XY(p.x - width, -p.y - height);
                    poly->xy3 = XY(p.x + width, height - p.y);
                }
            }
        }
        __asm__("" : : "r"(poly));
        red = rand() & 127;
        green = rand() & 207;
        {
            int32_t color;
            register int32_t packed __asm__("$2");
            if (*(uint16_t *)(display + 6) & 16)
                color = (green + 48) << 8;
            else {
                color = ((rand() & 255) << 16) + ((green + 48) << 8);
                color += 128;
                color += red;
            }
            packed = color;
            __asm__("" : "=r"(packed) : "0"(packed));
            poly->color = 0x2c000000 | packed;
        }
        ((uint8_t *)poly)[15] |= 2;
    }
    for (i = 0; i < 9; i++) {
        if (mHwayLightState_1F18[i])
            EGSDisplayPointSourceParams(mHwayLights_1C58[i], 100, iHwayRandomColor_7EC());
    }
    if (!mHwayFlag_1EC4 && active)
        EGSDisplayQueueInterrupt((SfAddress)iHwayUpdate_8E0, 1, 0);
#undef XY
#undef READ_POS
#undef ABS
}
