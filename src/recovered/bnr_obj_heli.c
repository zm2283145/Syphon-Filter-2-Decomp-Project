#include "sf/recovered.h"

/* OBJ_HELI.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_heli_* section symbols. */

/* AUTHORED name: OBJ_HELI.BNR +0x0E54 (no SYPHON.MAP symbol). Copies the 16-byte block at data+0x130 to out; bal callers +0x9F8, +0xF1C. */
void OBJ_HELI_0E54(uint8_t *gobj, SfOffset4 *out)
{
    *out = *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 0x130);
}

/* AUTHORED name: OBJ_HELI.BNR +0x0E84 (no SYPHON.MAP symbol). data+0x128 >= data+0x140; bal caller +0x122C. */
int32_t OBJ_HELI_0E84(uint8_t *gobj)
{
    uint8_t *data = *(uint8_t **)(gobj + 12);
    return *(int32_t *)(data + 0x128) >= *(int32_t *)(data + 0x140);
}

/* AUTHORED name: OBJ_HELI.BNR +0x1668 (no SYPHON.MAP symbol). State nibble of word +4 clamped to 1 unless forced; bal callers +0x1748, +0x1950. */
int32_t OBJ_HELI_1668(uint8_t *gobj, int32_t force)
{
    int32_t state = (*(uint32_t *)(gobj + 4) & 0xF000) >> 12;
    if (!force && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && state >= 2)
        state = 1;
    return state;
}

/* AUTHORED name: OBJ_HELI.BNR +0x16AC (no SYPHON.MAP symbol). ParticleFireMove or ParticleFireShow by the fifth argument; bal callers +0x182C, +0x18AC. */
void OBJ_HELI_16AC(int32_t index, int32_t *position, int32_t value, int32_t mode, uint8_t move)
{
    extern void ParticleFireMove(int16_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    if (move)
        ParticleFireMove(index, position, value, mode);
    else
        ParticleFireShow(index, position, value, mode);
}

/* AUTHORED name: OBJ_HELI.BNR +0x18E4 (no SYPHON.MAP symbol). Sets flag 0x10 once and calls +0x16F0; bal caller +0x19E8. */
uint8_t OBJ_HELI_18E4(uint8_t *gobj, int32_t mode)
{
    extern void OBJ_HELI_16F0(uint8_t *gobj, int32_t mode, int32_t flag);
    if (!(gobj[0] & 0x10)) {
        gobj[0] |= 0x10;
        OBJ_HELI_16F0(gobj, mode, 0);
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_HELI.BNR +0x0870 (no SYPHON.MAP symbol). Path index step: next index (or -1 at the end) or the entry's signed byte; bal caller +0xB7C. */
int32_t OBJ_HELI_0870(uint8_t *path, int32_t mode, int32_t index)
{
    switch (mode) {
    case 1:
        if (index == *(int32_t *)path - 1)
            return -1;
        return index + 1;
    case 2:
        return *(int8_t *)(path + index * 12 + 8);
    }
    return -1;
}

/* AUTHORED name: OBJ_HELI.BNR +0x19D8 (no SYPHON.MAP symbol). Starts the small or medium fire sound once (via +0x18E4); bal callers +0x220, +0x7AC, +0x1B30, +0x1FB0. */
void OBJ_HELI_19D8(uint8_t *gobj)
{
    extern uint8_t OBJ_HELI_18E4(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void ObjectMedFireSndStart(uint8_t *gobj);
    if (OBJ_HELI_18E4(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStart(gobj);
            else
                ObjectMedFireSndStart(gobj);
        }
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1A40 (no SYPHON.MAP symbol). Stops the small or medium fire sound once (via +0x1924); bal callers +0x2B4, +0x1F84. */
void OBJ_HELI_1A40(uint8_t *gobj)
{
    extern uint8_t OBJ_HELI_1924(uint8_t *gobj, int32_t mode);
    extern void ObjectSmallFireSndStop(uint8_t *gobj);
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    if (OBJ_HELI_1924(gobj, 2)) {
        uint8_t kind = gobj[0x26];
        if (kind != 7) {
            if (kind != 17)
                ObjectSmallFireSndStop(gobj);
            else
                ObjectMedFireSndStop(gobj);
        }
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x0568 (no SYPHON.MAP symbol). Destroys the referenced object when it is alive and not the caller; bal callers +0x790, +0x7A4. */
void OBJ_HELI_0568(uint8_t *attacker, uint8_t *gobj, int32_t unused, int32_t ref)
{
    extern uint8_t *ObjectMatchToRefID(int32_t id, int16_t ref);
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    uint8_t *target = ObjectMatchToRefID(*(int16_t *)(gobj + 2), ref);
    if (*(int16_t *)(target + 2) != *(int16_t *)(gobj + 2)
        && *(int16_t *)(*(uint8_t **)(target + 0x18) + 8) > 0)
        DamageGOBJDestroy(target, attacker, 16);
}

/* AUTHORED name: OBJ_HELI.BNR +0x1C08 (no SYPHON.MAP symbol). Moving-object kill of a player (gNotKilledByMovingObject bookkeeping); bal caller +0x318. */
void OBJ_HELI_1C08(uint8_t *attacker, uint8_t *gobj)
{
    extern uint8_t gNotKilledByMovingObject;
    extern uint8_t D_8011F68C;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int32_t type);
    if (gNotKilledByMovingObject) {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            gNotKilledByMovingObject = 0;
            if (D_8011F68C)
                D_8011F68C = 2;
        }
        DamageGOBJDestroy(gobj, attacker, 18);
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x07D4 (no SYPHON.MAP symbol). Path point fetch by mode (pointer table or inline 12-byte entries); bal callers +0xBA0, +0xBB4, +0xD18. */
void OBJ_HELI_07D4(uint8_t *path, int32_t mode, int32_t index, int32_t *out)
{
    switch (mode) {
    case 1:
        out[0] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8);
        out[1] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 2);
        out[2] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 4);
        break;
    case 2:
        out[0] = *(int16_t *)(path + index * 12);
        out[1] = *(int16_t *)(path + index * 12 + 2);
        out[2] = *(int16_t *)(path + index * 12 + 4);
        break;
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x08CC (no SYPHON.MAP symbol). Path node test by mode (LevelGetPathInfo); bal callers +0xE00, +0x1208. */
uint8_t OBJ_HELI_08CC(uint8_t *gobj, int32_t mode, int32_t value)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    int32_t count;
    uint8_t *points;
    uint8_t *data;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    data = *(uint8_t **)(gobj + 12);
    switch (mode) {
    case 1:
        return value == *(int32_t *)(data + 0x124);
    case 2:
        if (value == 0)
            return 0;
        return value == (*(uint16_t *)(points + *(int32_t *)(data + 0x124) * 12 + 6) & 0xF);
    }
    return 0;
}

/* AUTHORED name: OBJ_HELI.BNR +0x0D8C (no SYPHON.MAP symbol). Advances the path position (clamped) and continues via +0xC70 or finishes via +0xB20; retail calls +0x8CC with only two arguments set. bal callers +0x9C4, +0xF0C. */
uint8_t OBJ_HELI_0D8C(uint8_t *gobj, int32_t mode, int32_t selector)
{
    extern uint8_t OBJ_HELI_08CC(uint8_t *gobj, int32_t mode);
    extern uint8_t OBJ_HELI_0B20(uint8_t *gobj, int32_t mode, int32_t flag);
    extern void OBJ_HELI_0C70(uint8_t *gobj, int32_t mode);
    uint8_t *data = *(uint8_t **)(gobj + 12);
    uint8_t result = 0;
    int32_t value;
    int32_t max;
    (void)selector;
    value = *(int32_t *)(data + 0x128);
    value += *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x28);
    max = *(int32_t *)(data + 0x140);
    if (value >= max)
        value = max;
    *(int32_t *)(data + 0x128) = value;
    if (value >= max && !OBJ_HELI_08CC(gobj, mode))
        result = OBJ_HELI_0B20(gobj, mode, 0);
    else
        OBJ_HELI_0C70(gobj, mode);
    return result;
}

/* AUTHORED name: OBJ_HELI.BNR +0x1924 (no SYPHON.MAP symbol). Hides the fire particles once (count from +0x1668); bal caller +0x1A50. */
uint8_t OBJ_HELI_1924(uint8_t *gobj, int32_t mode)
{
    extern int32_t OBJ_HELI_1668(uint8_t *gobj, int32_t force);
    extern void ParticleFireHide(int16_t index);
    if (gobj[0] & 0x10) {
        int32_t count;
        int32_t i;
        gobj[0] &= ~0x10;
        count = OBJ_HELI_1668(gobj, mode);
        if (count != 0) {
            for (i = 1; i <= count; i++)
                ParticleFireHide((*(uint16_t *)(gobj + 2) & 0xFFF) | ((i & 0xF) << 12));
        } else
            ParticleFireHide(*(int16_t *)(gobj + 2));
        return 1;
    }
    return 0;
}

/* AUTHORED name: OBJ_HELI.BNR +0x1AA8 (no SYPHON.MAP symbol). Fire start by flags (associated fire object, +0x19D8 or +0x1B58); bal caller +0x1FC0. */
void OBJ_HELI_1AA8(uint8_t *gobj, int32_t flags)
{
    extern void ObjectSmallFireSndStart(uint8_t *gobj);
    extern void OBJ_HELI_19D8(uint8_t *gobj);
    extern void OBJ_HELI_1B58(uint8_t *gobj);
    if (!(flags & 8)) {
        int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
        if (index != -1) {
            uint8_t *fire = (uint8_t *)(uintptr_t)gGobjArray[index];
            *(int16_t *)(*(uint8_t **)(fire + 0x18) + 8) = 1;
            fire[0x27] &= ~2;
            ObjectSmallFireSndStart(fire);
        } else
            OBJ_HELI_19D8(gobj);
    } else
        OBJ_HELI_1B58(gobj);
}

/* AUTHORED name: OBJ_HELI.BNR +0x1B58 (no SYPHON.MAP symbol). Shows the fire particle at the associated object's position; bal caller +0x1B40. */
void OBJ_HELI_1B58(uint8_t *gobj)
{
    extern void ParticleFireShow(int16_t index, int32_t *position, int32_t value, int32_t mode);
    int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
    if (index != -1) {
        int32_t position[3];
        int32_t *source = *(int32_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[index] + 8) + 12);
        position[0] = source[5];
        position[1] = source[6];
        position[2] = source[7];
        position[1] = -position[1];
        ParticleFireShow(*(uint16_t *)(gobj + 2) & 0xFFF, position, 0x4CC, 0);
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1C88 (no SYPHON.MAP symbol). Posts message 12 when a point is within range on XZ; bal callers +0x1DF4, +0x1E18. */
void OBJ_HELI_1C88(uint8_t *gobj, int32_t *point, uint32_t range)
{
    extern int32_t EGSGeometry_GetFuzzyXZDistancePoint2Point(const int32_t *left, const int32_t *right, uint32_t *output);
    extern uint8_t D_8011F68C;
    SfOffset4 position;
    uint32_t distance;
    position = **(SfOffset4 **)(gobj + 12);
    EGSGeometry_GetFuzzyXZDistancePoint2Point(point, (int32_t *)&position, &distance);
    if (distance < range && *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0 && !D_8011F68C)
        SysPostMessage(12, 4, 0x29A, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
}

void OBJ_HELI_0984(uint8_t *gobj, int32_t mode, uint8_t updateVelocity)
{
    extern int32_t OBJ_HELI_0B20(uint8_t *gobj, int32_t mode, uint8_t restart);
    extern uint8_t OBJ_HELI_0D8C(uint8_t *gobj, int32_t mode, int32_t selector);
    extern void OBJ_HELI_0E54(uint8_t *gobj, SfOffset4 *out);
    SfOffset4 current, target, velocity;

    OBJ_HELI_0B20(gobj, mode, 1);
    if (updateVelocity) {
        OBJ_HELI_0D8C(gobj, mode, -(mode == 1));
        current = **(SfOffset4 **)(gobj + 12);
        OBJ_HELI_0E54(gobj, &target);
        velocity.word[0] = target.word[0] - current.word[0];
        velocity.word[1] = target.word[1] - current.word[1];
        velocity.word[2] = target.word[2] - current.word[2];
        GTEMath_VectorNormal(velocity.word, velocity.word);
        {
            int32_t x = EGSMathFIXMul(velocity.word[0],
                *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
            register int32_t id __asm__("$5") = *(int16_t *)(gobj + 2);
            register int32_t y __asm__("$4") = velocity.word[1];
            int32_t factor;
            /* The retail schedule stores the scaled X in the second call's delay slot. */
            __asm__("" : "=r"(id), "=r"(y) : "0"(id), "1"(y));
            factor = *(int16_t *)(gameObjectsInfo + id * 76 + 40);
            velocity.word[0] = x;
            velocity.word[1] = EGSMathFIXMul(y, factor);
        }
        velocity.word[2] = EGSMathFIXMul(velocity.word[2],
            *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
        *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 96) = velocity;
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x0B20 (no SYPHON.MAP symbol). Path segment setup: next node via +0x870, endpoints via +0x7D4, delta and length into the object data; bal callers +0x9A4, +0xE18. Byte-identical twin OBJ_PARA_26C0. */
int32_t OBJ_HELI_0B20(uint8_t *gobj, int32_t mode, uint8_t restart)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *length);
    extern int32_t OBJ_HELI_0870(uint8_t *path, int32_t mode, int32_t index);
    extern void OBJ_HELI_07D4(uint8_t *path, int32_t mode, int32_t index, int32_t *out);
    struct V4 { int32_t x, y, z, pad; };
    struct V4 from;
    struct V4 to;
    struct V4 delta;
    int32_t count;
    uint8_t *points;
    int32_t length;
    int32_t index;
    int32_t next;
    int32_t done;
    uint8_t *data;
    done = 0;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    index = 0;
    data = *(uint8_t **)(gobj + 0xC);
    if (!restart)
        index = *(int32_t *)(data + 0x124);
    next = OBJ_HELI_0870(points, mode, index);
    if (next < 0) {
        next = index;
        done = 1;
    }
    OBJ_HELI_07D4(points, mode, index, &from.x);
    OBJ_HELI_07D4(points, mode, next, &to.x);
    delta.x = to.x - from.x;
    delta.y = to.y - from.y;
    delta.z = to.z - from.z;
    EGSMath_VectorModulus(&delta, &length);
    *(int32_t *)(data + 0x124) = next;
    *(struct V4 *)(data + 0x130) = from;
    *(int32_t *)(data + 0x140) = length;
    *(struct V4 *)(data + 0x144) = delta;
    *(int32_t *)(data + 0x128) = 0;
    return done;
}

/* AUTHORED name: OBJ_HELI.BNR +0x1D50 (no SYPHON.MAP symbol); bal caller +0x1EE4. */
void OBJ_HELI_1D50(uint8_t *gobj, uint32_t range, int32_t extra)
{
    extern void particleFireMoveForObject(int16_t index, int32_t *position)
        __asm__("ParticleFireMove");
    extern void ParticleFireFade(int16_t index);
    extern void OBJ_HELI_16F0(uint8_t *gobj, int32_t mode, int32_t flag);
    extern void OBJ_HELI_1C88(uint8_t *player, int32_t *point, uint32_t range);
    extern void SysSoundGetSongVolPan(int32_t bank, int32_t song, uint8_t *gobj,
                                     int16_t *volume, int16_t *pan);
    extern void SysSoundPlaySongVolPan(int32_t bank, int32_t song,
                                      int16_t volume, int16_t pan);
    extern uint8_t gNotKilledByMovingObject;
    extern uint8_t *gPlayerInfo, *D_8012AAD0;
    int32_t position[3];
    int16_t volume, pan;
    int32_t *source;
    /* The sound path reuses the saved range register after the player checks. */
    register uint32_t savedRange __asm__("$17") = range;
    register int32_t scale __asm__("$17");
    register uint8_t *info __asm__("$3");
    register int32_t kind __asm__("$3");
    register int32_t *where __asm__("$5");
    register int32_t soundVolume __asm__("$2");

    (void)extra;
    source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    kind = gobj[38];
    where = position;
    if (kind == 7)
        particleFireMoveForObject(*(int16_t *)(gobj + 2), where);
    else if (kind == 17)
        OBJ_HELI_16F0(gobj, 0, 1);
    if (gNotKilledByMovingObject) {
        OBJ_HELI_1C88(gPlayerInfo, position, savedRange);
        if (gMultiPlayerFlag)
            OBJ_HELI_1C88(D_8012AAD0, position, savedRange);
    }
    info = *(uint8_t **)(gobj + 12);
    if (*(uint32_t *)(info + 0x154) & 2) {
        scale = *(int32_t *)(info + 0x24);
        kind = gobj[38];
        if (kind == 7)
            ParticleFireFade(*(int16_t *)(gobj + 2));
        SysSoundGetSongVolPan(0, 16, gobj, &volume, &pan);
        soundVolume = volume;
        scale >>= 9;
        volume = soundVolume * scale >> 7;
        SysSoundPlaySongVolPan(0, 16, volume, pan);
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x1EC0 (no SYPHON.MAP symbol). Per-frame update via +0x1D50; when stopped, puts out the fire or the medium fire, runs +0x19D8/+0x1AA8 and removes the object; bal caller +0x1A8. Byte-identical twin OBJ_VEH_27D8. */
void OBJ_HELI_1EC0(uint8_t *gobj, int32_t flags, uint8_t *done, uint32_t range, int32_t extra)
{
    extern void ObjectMedFireSndStop(uint8_t *gobj);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void OBJ_HELI_1D50(uint8_t *gobj, uint32_t range, int32_t extra);
    extern void OBJ_HELI_19D8(uint8_t *gobj);
    extern void OBJ_HELI_1A40(uint8_t *gobj);
    extern void OBJ_HELI_1AA8(uint8_t *gobj, int32_t flags);
    OBJ_HELI_1D50(gobj, range, extra);
    if ((uint8_t)movementGobjIsStopMovingAndRotating(gobj)) {
        if (gobj[0x26] == 7) {
            int32_t fire = *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x48);
            if (fire != -1) {
                uint8_t *flame = (uint8_t *)(uintptr_t)gGobjArray[fire];
                flame[0] &= ~0x40;
                ObjectMedFireSndStop(flame);
            }
        } else if (gobj[0x26] == 0x11) {
            OBJ_HELI_1A40(gobj);
        }
        if (gobj[0] & 0x40) {
            if (gobj[0x26] != 7)
                OBJ_HELI_19D8(gobj);
            else
                OBJ_HELI_1AA8(gobj, flags);
        }
        MovementRemoveGobj(gobj);
        gobj[0] &= ~8;
        gobj[0x24] |= 0x80;
        *done = 1;
    }
}

/* AUTHORED name: OBJ_HELI.BNR +0x0C70 (no SYPHON.MAP symbol). Aims the helicopter at its target object: reads the target position, scales the offset with FIX multiply/divide and hands it to OBJ_HELI_07D4. */
void OBJ_HELI_0C70(uint8_t *gobj, int32_t arg)
{
    typedef struct { int32_t x, y, z, pad; } HeliVec;
    extern void sf_func_8002D3A8(int16_t id, int32_t *first, int32_t *second);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void OBJ_HELI_07D4(int32_t data, int32_t arg, int32_t c, HeliVec *out);
    HeliVec d;
    HeliVec r;
    HeliVec v;
    HeliVec w;
    int32_t t[3];
    int32_t c;
    int32_t m;

    sf_func_8002D3A8(*(int16_t *)(gobj + 2), &t[0], &t[1]);
    gobj = *(uint8_t **)(gobj + 0xC);
    c = *(int32_t *)(gobj + 0x124);
    m = *(int32_t *)(gobj + 0x140);
    v = *(HeliVec *)(gobj + 0x144);
    t[2] = EGSMathFIXDiv(m - *(int32_t *)(gobj + 0x128), m);
    w.x = EGSMathFIXMul(v.x, t[2]);
    w.y = EGSMathFIXMul(v.y, t[2]);
    w.z = EGSMathFIXMul(v.z, t[2]);
    OBJ_HELI_07D4(t[1], arg, c, &r);
    d.x = r.x - w.x;
    d.y = r.y - w.y;
    d.z = r.z - w.z;
    *(HeliVec *)(gobj + 0x130) = d;
}

/* AUTHORED name: OBJ_HELI.BNR +0x05E0 (no SYPHON.MAP symbol). Computes an aim vector from the helicopter frame matrix and the selected target point. */
void OBJ_HELI_05E0(uint8_t *gobj, int32_t idx)
{
    typedef struct { int32_t x, y, z, pad; } HeliVec;
    extern uint8_t D_80114030[];
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void sf_func_80017F3C(uint8_t *obj);
    extern void sf_func_800171C0(uint8_t *gobj);
    extern void sf_func_800463C0(HeliVec *pos, int32_t a, int32_t idx);
    extern void sf_func_80070520(int32_t a, HeliVec *pos, uint8_t *tab, int32_t b, int32_t c);
    extern void OBJ_HELI_0568(uint8_t *other, uint8_t *gobj, int32_t a, int32_t b);
    extern void OBJ_HELI_19D8(uint8_t *gobj);
    HeliVec d;
    HeliVec a;
    HeliVec t;
    HeliVec r;
    uint8_t *p;
    uint8_t *o;

    p = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
    a.x = *(int32_t *)(p + 0x14);
    a.y = *(int32_t *)(p + 0x18);
    a.z = *(int32_t *)(p + 0x1C);
    a.y = -a.y;
    gobj[0] |= 0x80;
    if ((*(uint8_t **)(gobj + 8))[0xA] & 8) {
        sf_func_80017F3C(*(uint8_t **)(gobj + 8));
        sf_func_800171C0(gobj);
    }
    sf_func_800463C0(&a, 0x1000, idx);
    p = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
    r.x = *(int16_t *)(p + 4);
    r.y = *(int16_t *)(p + 0xA);
    r.z = *(int16_t *)(p + 0x10);
    r.y = -r.y;
    d.x = EGSMathFIXMul(r.x, 0x100);
    d.y = EGSMathFIXMul(r.y, 0x100);
    d.z = EGSMathFIXMul(r.z, 0x100);
    t.x = a.x + d.x;
    t.y = a.y + d.y;
    t.z = a.z + d.z;
    sf_func_80070520(-1, &t, D_80114030, 0x1000, 0);
    t.x = a.x - d.x;
    t.y = a.y - d.y;
    t.z = a.z - d.z;
    sf_func_80070520(-1, &t, D_80114030, 0x1000, 0);
    o = (uint8_t *)gGobjArray[idx];
    OBJ_HELI_0568(o, gobj, 0, 0x19);
    OBJ_HELI_0568(o, gobj, 0, 0x2E);
    OBJ_HELI_19D8(gobj);
}
