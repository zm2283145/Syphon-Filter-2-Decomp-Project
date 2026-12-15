#include "sf/recovered.h"

/* SF2 mission overlay routines (agent ovl-b), round 3. Function and global
 * names are the January 2000 prototype SYPHON.MAP names; struct tags and
 * field names are authored observations only. */
void iHwayDamageDestroyedCallback(int16_t index, int16_t killer)
{
    extern int32_t gLevelGameObjCount;
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 93) {
        int32_t group = ((SF2MissionEntry76 *)gameObjectsInfo)[index].group;
        int32_t i;
        for (i = 0; i < gLevelGameObjCount; i++) {
            SF2MissionActor *actor = (SF2MissionActor *)gGobjArray[i];
            if (actor == 0)
                continue;
            if (actor->kind == 4 && actor->health->current > 0
                && (actor->flags & 2)
                && ((SF2MissionEntry76 *)gameObjectsInfo)[i].group == group) {
                actor->health->current = -1;
                SysPostMessage(12, 5, killer, i, 0, 0, 0, 0);
            } else if (actor->kind == 5
                       && ((SF2MissionEntry76 *)gameObjectsInfo)[i].group == group) {
                actor->flags_27 &= ~2;
                actor->health->current = actor->health->maximum;
            } else if (((SF2MissionEntry76 *)gameObjectsInfo)[i].kind == 93
                       && actor->health->current > 0) {
                actor->health->current = -1;
                SysPostMessage(12, 5, killer, i, 0, 0, 0, 0);
            }
        }
        ((SF2MissionActor *)gGobjArray[index])->flags_27 |= 2;
    }
}

void iHwayFinishTGTSpecialInit(SF2MissionActor *actor, int32_t kind)
{
    extern int32_t gLevelGameObjCount;
    if (kind == 93) {
        int32_t group = ((SF2MissionEntry76 *)gameObjectsInfo)[actor->id].group;
        int32_t i;
        for (i = 0; i < gLevelGameObjCount; i++) {
            SF2MissionActor *other = (SF2MissionActor *)gGobjArray[i];
            if (other && other->health->current > 0 && other->kind == 5
                && ((SF2MissionEntry76 *)gameObjectsInfo)[i].group == group) {
                other->flags_27 |= 2;
                other->health->current = -1;
            }
        }
    }
}

void HwayInit(void)
{
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern void iHwayFinishTGTSpecialInit(SF2MissionActor *actor, int32_t kind);
    extern void iHwaySetup_384(void);
    extern void iHwayDamageDestroyedCallback(int16_t index, int16_t killer);
    DamageSetDestroyedCallback((uint32_t)iHwayDamageDestroyedCallback);
    gLevelSpecificFinishGobjInitCallback = (SfAddress)iHwayFinishTGTSpecialInit;
    iHwaySetup_384();
}

void iHwaySetup_384(void)
{
    typedef struct { uint8_t unknown_00[48]; } SF2HwayPoly48;
    typedef struct { SfAddress frame; uint8_t unknown_04[8]; } SF2HwayFrame12;
    typedef struct { uint8_t unknown_00[4]; SfAddress frame; uint8_t unknown_08[36]; } SF2HwayLight44;
    extern SF2HwayPoly48 mHwayPolys_2840[72];
    extern uint8_t *gHwayTexture_8011468C;
    extern SF2HwayFrame12 mHwayFrames_18F8[72];
    extern SF2HwayLight44 mHwayLights_1DE8[];
    extern int32_t mHwayLightState_1F18[];
    extern int32_t mHwayLightId_1EF0[];
    extern SF2HwayLight44 mHwayLights_1C58[9];
    extern SfAddress mHwayFrames_1EC8[9];
    extern SF2HwayLight44 mHwayLight_1E98;
    extern uint8_t mHwayFlag_1EC4;
    extern uint8_t mHwayFlag_1EC5;
    extern SfAddress mHwayPlayerFrame_1E9C;
    extern SF2PlayerInfoView gPlayerInfo;
    extern void EGSDisplayBuildPoly4FT(SF2HwayPoly48 *packet, uint32_t color,
                                       uint32_t xy0, uint32_t xy1, uint32_t xy2,
                                       uint32_t xy3, uint8_t *texture,
                                       uint32_t mode);
    extern void EGSFrameCreate(void *frame);
    int32_t i;
    int32_t mode;
    SF2HwayPoly48 *poly = mHwayPolys_2840;
    for (i = 0, mode = 1; i < 72; i++) {
        EGSDisplayBuildPoly4FT(poly, 0, 0, 0, 0, 0,
                               (uint8_t *)((SF2HwayLight44 *)gHwayTexture_8011468C + 2 + (i & 1)), mode);
        *(int32_t *)poly = 0;
        poly++;
    }
    for (i = 0; i < 72; i++) {
        EGSFrameCreate(&mHwayFrames_18F8[i]);
        if (i & 15) {
            int32_t index = i / 16;
            mHwayLightState_1F18[index] = 0;
            mHwayLightId_1EF0[index] = -1;
            EGSDisplayPointSourceInit((uint8_t *)&mHwayLights_1DE8[index]);
            EGSDisplayPointSourceFrame((uint32_t *)&mHwayLights_1DE8[index],
                                       mHwayFrames_18F8[i].frame);
        }
    }
    for (i = 0; i < 9; i++) {
        EGSFrameCreate(&mHwayFrames_1EC8[i]);
        mHwayLights_1C58[i].frame = mHwayFrames_1EC8[i];
        EGSDisplayPointSourceInit((uint8_t *)&mHwayLights_1C58[i]);
    }
    EGSDisplayPointSourceInit((uint8_t *)&mHwayLight_1E98);
    mHwayFlag_1EC4 = 0;
    mHwayFlag_1EC5 = 0;
    mHwayPlayerFrame_1E9C = (SfAddress)(*(SF2MissionActor **)&gPlayerInfo)->node->frame;
}

uint8_t iHwaySetAlarm_560(uint8_t on)
{
    extern uint8_t mHwayFlag_1EC4;
    extern int32_t mHwayLightState_1F18[];
    extern int32_t mHwayLightId_1EF0[];
    extern void iHwayInterruptA_15EC(void);
    extern void iHwayInterruptB_15C0(void);
    extern void ParticleFireFade(int16_t id);
    extern void SysStopSong(int32_t a, int32_t b);
    extern int32_t SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    uint8_t old = mHwayFlag_1EC4;
    if (on) {
        if (!old) {
            EGSDisplayQueueInterrupt((SfAddress)iHwayInterruptA_15EC, 30, 0);
            EGSDisplayQueueInterrupt((SfAddress)iHwayInterruptB_15C0, 30, 0);
        }
    } else {
        int32_t i;
        for (i = 0; i < 9; i++) {
            if (mHwayLightState_1F18[i]) {
                ParticleFireFade(mHwayLightState_1F18[i]);
                SysStopSong(0, mHwayLightId_1EF0[i]);
                mHwayLightState_1F18[i] = 0;
                mHwayLightId_1EF0[i] = -1;
            }
        }
        SysStopSong(0, 32);
        SysPlaySong(0, 33, 0, 0);
    }
    mHwayFlag_1EC4 = on;
    return old;
}

void iHwayRemovePoly_678(int32_t index, int32_t *position, SfAddress display)
{
    typedef uint32_t Light[11];
    typedef uint32_t Poly[12];
    extern int32_t mHwayLightState_1F18[], mHwayLightId_1EF0[];
    extern uint8_t mHwayFlag_1EC4;
    extern Light mHwayLights_1DE8[];
    extern Poly mHwayPolys_2840[];
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern void ParticleFireHide(int16_t);
    extern int32_t ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
    extern void SysStopSong(int32_t, int32_t);
    int32_t slot, *state;

    if (mHwayFlag_1EC4 && !(index & 7)) {
        int32_t *states = mHwayLightState_1F18;
        slot = index >> 3;
        state = &states[slot];
        if (*state) {
            ParticleFireHide(*state);
            SysStopSong(0, mHwayLightId_1EF0[slot]);
        }
        *state = index | (gExeTick << 8);
        if (ParticleFireShow(*state, position, 2048, 2))
            mHwayLightId_1EF0[slot] = SysPlaySong(0, 37, 0, position);
        else
            *state = 0;
    }
    slot = index / 16;
    if (index & 15) {
        Light *lights = mHwayLights_1DE8;
        uint32_t *light = lights[slot];
        if (*light)
            EGSDisplayPointSourceOff(light);
    }
    EGSDisplayDeletePoly(display, (uint8_t *)&mHwayPolys_2840[index]);
}

int32_t iHwayRandomColor_7EC(void)
{
    extern int rand(void);
    int32_t red = rand() & 4095;
    int32_t green = rand() & 4095;
    int32_t blue = rand() & 4095;
    int32_t temp;
    if (red < green) {
        temp = green;
        green = red;
        red = temp;
    }
    if (red < blue) {
        temp = blue;
        blue = red;
        red = temp;
    }
    if (green < blue) {
        temp = blue;
        blue = green;
        green = temp;
    }
    red = red * 180 / 4096 + 75;
    green = green * 160 / 4096 + 75;
    blue = blue * 120 / 4096 + 75;
    return (blue << 16) + (green << 8) + red;
}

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

void iHwayVelocity_1418(int32_t *origin, int32_t *end, int32_t *out)
{
    extern int32_t SquareRoot0(int32_t);
    int32_t height, dist, speed, value, angle;
    out[0] = end[0] - origin[0];
    out[1] = end[1] - origin[1];
    out[2] = end[2] - origin[2];
    height = out[1];
    out[1] = 0;
    dist = EGSMath_VectorGetModulusAndNormalize((SfOffset4 *)out, (uint32_t *)out);
    speed = 0x19a1000;
    speed -= height * 20736;
    value = speed - 4 * (dist * dist);
    if (value >= 0)
        speed = SquareRoot0(value);
    else {
        dist = SquareRoot0(speed / 4);
        speed = 0;
    }
    angle = ratan2(EGSMathFIXDiv(speed - 0x1440, -(dist * 2)), 4096);
    speed = rcos(angle) * 72;
    out[0] = EGSMathFIXMul(out[0], speed);
    out[1] = EGSMathFIXMul(out[1], speed);
    out[2] = EGSMathFIXMul(out[2], speed);
    speed = rsin(angle) * 72;
    out[0] /= 4096;
    out[1] = speed / 4096;
    out[2] /= 4096;
}

void iHwayInterruptB_15C0(void)
{
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    SysPlaySong(0, 32, 0, 0);
}

void iHwayInterruptA_15EC(void)
{
    typedef struct { SfFrame *frame; int16_t x, y, z, pad; } Item;
    typedef uint32_t Poly[12];
    typedef uint32_t Light[11];
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern uint8_t *gPlayerInfo[];
    extern Item mHwayFrames_18F8[];
    extern Poly mHwayPolys_2840[];
    extern Light mHwayLights_1DE8[], mHwayLight_1E98;
    extern Vec mHwayDirections_1F40[], mHwayPositions_23C0[];
    extern uint8_t mHwayFlag_1EC4;
    extern int32_t mHwayIndex_18F0;
    extern void WeaponGetTip(uint8_t *, int32_t *);
    extern Vec *SniperGetTarget(uint8_t *, int32_t);
    extern void iHwayVelocity_1418(int32_t *, int32_t *, int32_t *);
    extern int32_t iHwayRandomColor_7EC(void);
    extern void iHwayUpdate_8E0(int32_t);
    extern int rand(void);
    int32_t origin[4], velocity[4];
    Vec *target, *p, *dir;
    SfFrame *frame;
    Item *item = &mHwayFrames_18F8[mHwayIndex_18F0];
    Poly *poly = &mHwayPolys_2840[mHwayIndex_18F0];
    if (!(*poly)[0])
        EGSDisplayAddPoly(**(uint8_t ***)(*(uint8_t **)(gPlayerInfo[0] + 32) + 224), (uint8_t *)poly);
    WeaponGetTip(gPlayerInfo[0], origin);
    target = SniperGetTarget(gPlayerInfo[0], 0);
    p = &mHwayPositions_23C0[mHwayIndex_18F0];
    p->x = target->x;
    p->y = target->y;
    p->z = target->z;
    dir = &mHwayDirections_1F40[mHwayIndex_18F0];
    dir->x = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0] + 20) + 0x6c);
    dir->y = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0] + 20) + 0x70);
    dir->z = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0] + 20) + 0x74);
    iHwayVelocity_1418(origin, &p->x, velocity);
    item->x = velocity[0];
    item->y = velocity[1];
    item->z = velocity[2];
    frame = item->frame;
    if (!frame->node) {
        frame->x_14 = origin[0];
        frame->y_18 = -origin[1];
        frame->z_1c = origin[2];
    } else {
        register uint32_t *pos __asm__("$6") = (uint32_t *)origin;
        __asm__("" : "=r"(pos) : "0"(pos));
        EGSFrameSetPosition(frame, 0, pos);
    }
    ((uint32_t *)poly)[4] = ((uint32_t *)poly)[6] =
        ((uint32_t *)poly)[8] = ((uint32_t *)poly)[10] = 0x04000400;
    if (mHwayIndex_18F0 & 15) {
        Light *light = &mHwayLights_1DE8[mHwayIndex_18F0 / 16];
        int32_t value;
        EGSDisplayPointSourceOn(*light);
        value = (rand() & 255) + 256;
        EGSDisplayPointSourceParams((uint8_t *)light, value, iHwayRandomColor_7EC());
    }
    if (++mHwayIndex_18F0 >= 72)
        mHwayIndex_18F0 = 0;
    if (mHwayFlag_1EC4) {
        iHwayUpdate_8E0(0);
        EGSDisplayQueueInterrupt((SfAddress)iHwayInterruptA_15EC, 1, 0);
        if (!mHwayLight_1E98[0])
            EGSDisplayPointSourceOn(mHwayLight_1E98);
        else
            EGSDisplayPointSourceParams((uint8_t *)&mHwayLight_1E98, 200, iHwayRandomColor_7EC());
    } else {
        EGSDisplayQueueInterrupt((SfAddress)iHwayUpdate_8E0, 1, 0);
        EGSDisplayPointSourceOff(mHwayLight_1E98);
    }
}
