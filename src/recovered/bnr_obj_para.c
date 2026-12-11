#include "sf/recovered.h"

/* OBJ_PARA.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_para_* section symbols. */

/* AUTHORED name: OBJ_PARA.BNR +0x01BC (no SYPHON.MAP symbol). Clears two MAIN globals; bal caller +0x2358. */
void OBJ_PARA_01BC(void)
{
    extern SfAddress D_8011F67C;
    extern SfAddress D_8011F644;
    D_8011F67C = 0;
    D_8011F644 = 0;
}

/* AUTHORED name: OBJ_PARA.BNR +0x02A8 (no SYPHON.MAP symbol). Sets the chute state (low 7 bits) and its frame from mChuteStateFrames; bal callers +0x1F0, +0x28C, +0x37C. */
void OBJ_PARA_02A8(uint8_t *chute, int32_t state)
{
    extern int32_t mChuteStateFrames[];
    chute[1] = (chute[1] & 0x80) | (state & 0x7F);
    chute[0] = mChuteStateFrames[state];
}

/* AUTHORED name: OBJ_PARA.BNR +0x29F4 (no SYPHON.MAP symbol). Same body as OBJ_HELI_0E54; bal callers +0x19DC, +0x1AB0, +0x2598. */
void OBJ_PARA_29F4(uint8_t *gobj, SfOffset4 *out)
{
    *out = *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 0x130);
}

/* AUTHORED name: OBJ_PARA.BNR +0x2A24 (no SYPHON.MAP symbol). Returns data+0x124; bal caller +0x1A80. */
int32_t OBJ_PARA_2A24(uint8_t *gobj)
{
    return *(int32_t *)(*(uint8_t **)(gobj + 12) + 0x124);
}

/* AUTHORED name: OBJ_PARA.BNR +0x2A38 (no SYPHON.MAP symbol). Same body as OBJ_HELI_0E84; bal caller +0x1A0C. */
int32_t OBJ_PARA_2A38(uint8_t *gobj)
{
    uint8_t *data = *(uint8_t **)(gobj + 12);
    return *(int32_t *)(data + 0x128) >= *(int32_t *)(data + 0x140);
}

/* AUTHORED name: OBJ_PARA.BNR +0x025C (no SYPHON.MAP symbol). Hides the chute anim and resets its state (via +0x2A8); bal caller +0xF4. */
void OBJ_PARA_025C(uint8_t *chute)
{
    extern void EGSAnimHideDetailDef(uint8_t *anim);
    extern void OBJ_PARA_02A8(uint8_t *chute, int32_t state);
    *(int32_t *)(*(uint8_t **)(chute + 8) + 16) = *(int32_t *)(chute + 4);
    EGSAnimHideDetailDef(*(uint8_t **)(chute + 8));
    OBJ_PARA_02A8(chute, 0);
}

/* AUTHORED name: OBJ_PARA.BNR +0x2410 (no SYPHON.MAP symbol). Same body as OBJ_HELI_0870; bal caller +0x271C. */
int32_t OBJ_PARA_2410(uint8_t *path, int32_t mode, int32_t index)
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

/* AUTHORED name: OBJ_PARA.BNR +0x01D4 (no SYPHON.MAP symbol). Chute init: state reset (via +0x2A8), movement/physics init, list add; bal caller +0x190. */
void OBJ_PARA_01D4(uint8_t *chute)
{
    extern SfAddress D_8011F644;
    extern void OBJ_PARA_02A8(uint8_t *chute, int32_t state);
    extern void MovementGobjInit(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void PhysicsGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b);
    chute[1] &= 0x7F;
    OBJ_PARA_02A8(chute, 0);
    *(int32_t *)(chute + 4) = *(int32_t *)(*(uint8_t **)(chute + 8) + 16);
    *(int32_t *)(chute + 12) = 0;
    MovementGobjInit(chute, 0, 0, 0, 0);
    PhysicsGobjBasicInit(chute, 0x1000, 1);
    (*(uint8_t **)(chute + 12))[0x102] = 0;
    EGSListAdd(&D_8011F644, (uint32_t)(uintptr_t)chute);
}

/* AUTHORED name: OBJ_PARA.BNR +0x2374 (no SYPHON.MAP symbol). Same body as OBJ_HELI_07D4; bal callers +0x2740, +0x2754, +0x28B8. */
void OBJ_PARA_2374(uint8_t *path, int32_t mode, int32_t index, int32_t *out)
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

/* AUTHORED name: OBJ_PARA.BNR +0x1F8C (no SYPHON.MAP symbol). Moves a chute from the active to the idle list and posts message 4; bal caller +0x42C. */
void OBJ_PARA_1F8C(uint8_t *chute)
{
    extern SfAddress D_8011F67C;
    extern SfAddress D_8011F644;
    extern void MovementRemoveGobj(uint8_t *gobj);
    SfAddress *list = &D_8011F67C;
    uint8_t *node = EGSListFind((uint8_t *)list, 0, (uint32_t)(uintptr_t)chute);
    if (node) {
        int32_t index;
        EGSListRemove(list, (SfListNode *)node);
        EGSListAdd(&D_8011F644, (uint32_t)(uintptr_t)chute);
        MovementRemoveGobj(chute);
        chute[1] &= 0x7F;
        index = *(int16_t *)(chute + 2);
        SysPostMessage(4, 4, index, index, 0, 0, 0, 0);
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x246C (no SYPHON.MAP symbol). Same body as OBJ_HELI_08CC; bal callers +0x19F8, +0x29A0. */
uint8_t OBJ_PARA_246C(uint8_t *gobj, int32_t mode, int32_t value)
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

/* AUTHORED name: OBJ_PARA.BNR +0x292C (no SYPHON.MAP symbol). Same body as OBJ_HELI_0D8C (via +0x246C, +0x26C0, +0x2810); bal callers +0x19D0, +0x2564. */
uint8_t OBJ_PARA_292C(uint8_t *gobj, int32_t mode, int32_t selector)
{
    extern uint8_t OBJ_PARA_246C(uint8_t *gobj, int32_t mode);
    extern uint8_t OBJ_PARA_26C0(uint8_t *gobj, int32_t mode, int32_t flag);
    extern void OBJ_PARA_2810(uint8_t *gobj, int32_t mode);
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
    if (value >= max && !OBJ_PARA_246C(gobj, mode))
        result = OBJ_PARA_26C0(gobj, mode, 0);
    else
        OBJ_PARA_2810(gobj, mode);
    return result;
}

/* OBJ_PARA.BNR +0x2028: detaches the object if it has a parent. */
void OBJ_PARA_2028(uint8_t *gobj)
{
    extern void MovementGobjDetachFromParent(uint8_t *gobj);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t *position);
    register int32_t stackAddress __asm__("$29");
    uint8_t *data;
    uint8_t *parent;
    int32_t id;

    {
        register uint8_t *objectData __asm__("$2") = *(uint8_t **)(gobj + 12);
        __asm__("" : "=r"(objectData) : "0"(objectData));
        parent = *(uint8_t **)(objectData + 0x184);
    }
    if (parent) {
        id = *(int16_t *)(parent + 2);
        SysPostMessage(15, 4, id, id, 0, 0, 0, 0);
        MovementGobjDetachFromParent(gobj);
        data = *(uint8_t **)(gobj + 12);
        *(uint32_t *)(data + 0x104) |= 0x200;
        SysPostMessage(1, 2, 0xffff, 0xffff, 0x170000 | *(uint16_t *)(gobj + 2), 0, 0, 0);
        CASRequestAction(*(int16_t *)(gobj + 2), 134);
        if (stackAddress < 0) {
            /* Keep argument setup out of the retail stack-address guard's delay slot. */
            __asm__ volatile("" : : : "$4");
            SysPlaySong(0, 36, (int32_t)(uintptr_t)gobj, 0);
        }
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x20F4 (no SYPHON.MAP symbol). Transforms the module offset static +0x2A88 ($s7 base) through the attached object's frame; bal caller +0x223C. */
void OBJ_PARA_20F4(uint8_t *gobj)
{
    extern const SfOffset4 OBJ_PARA_D_2A88;
    uint8_t *attached;
    SfOffset4 offset;
    attached = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x184);
    offset = OBJ_PARA_D_2A88;
    if (attached != 0) {
        offset.word[2] = 0x16F20;
        offset.word[1] = -0x2000;
        EGSFrameTransformVector((uint32_t *)&offset, *(SfFrame **)(*(uint8_t **)(attached + 8) + 0xC), 0, (uint32_t *)&offset);
        *(SfOffset4 *)(*(uint8_t **)(attached + 0xC) + 0x60) = offset;
    }
}

void OBJ_PARA_2524(uint8_t *gobj, int32_t mode, uint8_t updateVelocity)
{
    extern int32_t OBJ_PARA_26C0(uint8_t *gobj, int32_t mode, uint8_t restart);
    extern uint8_t OBJ_PARA_292C(uint8_t *gobj, int32_t mode, int32_t selector);
    extern void OBJ_PARA_29F4(uint8_t *gobj, SfOffset4 *out);
    SfOffset4 current, target, velocity;

    OBJ_PARA_26C0(gobj, mode, 1);
    if (updateVelocity) {
        OBJ_PARA_292C(gobj, mode, -(mode == 1));
        current = **(SfOffset4 **)(gobj + 12);
        OBJ_PARA_29F4(gobj, &target);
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

/* AUTHORED name: OBJ_PARA.BNR +0x26C0 (no SYPHON.MAP symbol). Path segment setup (twin of OBJ_HELI_0B20; callees +0x2410/+0x2374); bal callers +0x2544, +0x29B8. */
int32_t OBJ_PARA_26C0(uint8_t *gobj, int32_t mode, uint8_t restart)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *length);
    extern int32_t OBJ_PARA_2410(uint8_t *path, int32_t mode, int32_t index);
    extern void OBJ_PARA_2374(uint8_t *path, int32_t mode, int32_t index, int32_t *out);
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
    next = OBJ_PARA_2410(points, mode, index);
    if (next < 0) {
        next = index;
        done = 1;
    }
    OBJ_PARA_2374(points, mode, index, &from.x);
    OBJ_PARA_2374(points, mode, next, &to.x);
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

/* AUTHORED name: OBJ_PARA.BNR +0x0450 (no SYPHON.MAP symbol). Parachute update: rider action via +0x5B8, drift by the module vector static +0x2A78 ($s7 base) when riderless, then +0x8C0; arms itself when a player boards; bal caller +0x78. */
void OBJ_PARA_0450(uint8_t *chute)
{
    extern const SfOffset4 OBJ_PARA_D_2A78;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void MovementAddGobj(uint8_t *gobj);
    extern uint8_t OBJ_PARA_05B8(uint8_t *rider);
    extern void OBJ_PARA_08C0(uint8_t *chute, uint8_t *rider);
    int32_t flags;
    uint8_t *rider;
    SfOffset4 drift;
    flags = chute[1];
    rider = *(uint8_t **)(*(uint8_t **)(chute + 0xC) + 0x188);
    if (flags & 0x80) {
        if (OBJ_PARA_05B8(rider))
            CASRequestAction(*(int16_t *)(rider + 2), 0x73);
        if (rider == 0) {
            drift = OBJ_PARA_D_2A78;
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x70) += drift.word[0];
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x74) += drift.word[1];
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x78) += drift.word[2];
        }
        OBJ_PARA_08C0(chute, rider);
    } else if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(chute + 2) * 76 + 0x4A) == 0
               && rider != 0 && (rider == gPlayerInfo || rider == sf_gPlayer2Info)) {
        chute[1] = flags | 0x80;
        MovementAddGobj(chute);
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x02D4 (no SYPHON.MAP symbol). Parachute stage step: countdown, stage change via +0x2A8 with the plane's anim frame, message 15, or release via +0x1F8C; bal caller +0xBC. */
void OBJ_PARA_02D4(uint8_t *chute)
{
    extern int32_t D_8011F6EC;
    extern uint8_t *gameObjectsModelInfo;
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void OBJ_PARA_02A8(uint8_t *chute, int32_t state);
    extern void OBJ_PARA_1F8C(uint8_t *chute);
    int32_t stage;
    uint8_t *plane;
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + D_8011F6EC * 76) * 20 + 4) != 0) {
        if (chute[0] == 0) {
            stage = (chute[1] & 0x7F) + 1;
            plane = (uint8_t *)(uintptr_t)gGobjArray[D_8011F6EC];
            OBJ_PARA_02A8(chute, stage);
            if (stage == 1) {
                *(int32_t *)(*(uint8_t **)(chute + 8) + 0x10) = *(int32_t *)(*(uint8_t **)(plane + 8) + 0x10);
            } else if (stage == 2) {
                *(int32_t *)(*(uint8_t **)(chute + 8) + 0x10) = *(int32_t *)(*(uint8_t **)(plane + 8) + 0x10);
                if ((*(uint8_t **)(chute + 8))[0xA] & 8)
                    EGSAnimShowDetailDef(*(uint8_t **)(chute + 8));
            }
            if (stage < 3)
                SysPostMessage(15, 4, *(int16_t *)(chute + 2), *(int16_t *)(chute + 2), 0, 0, 0, 0);
            else
                OBJ_PARA_1F8C(chute);
        } else {
            chute[0]--;
            SysPostMessage(15, 4, *(int16_t *)(chute + 2), *(int16_t *)(chute + 2), 0, 0, 0, 0);
        }
    } else {
        OBJ_PARA_1F8C(chute);
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x2810 (no SYPHON.MAP symbol). Aims the paratrooper carrier at its target object (same shape as OBJ_HELI_0C70) and hands the vector to OBJ_PARA_2374. */
void OBJ_PARA_2810(uint8_t *gobj, int32_t arg)
{
    typedef struct { int32_t x, y, z, pad; } ParaVec;
    extern void sf_func_8002D3A8(int16_t id, int32_t *first, int32_t *second);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void OBJ_PARA_2374(int32_t data, int32_t arg, int32_t c, ParaVec *out);
    ParaVec d;
    ParaVec r;
    ParaVec v;
    ParaVec w;
    int32_t t[3];
    int32_t c;
    int32_t m;

    sf_func_8002D3A8(*(int16_t *)(gobj + 2), &t[0], &t[1]);
    gobj = *(uint8_t **)(gobj + 0xC);
    c = *(int32_t *)(gobj + 0x124);
    m = *(int32_t *)(gobj + 0x140);
    v = *(ParaVec *)(gobj + 0x144);
    t[2] = EGSMathFIXDiv(m - *(int32_t *)(gobj + 0x128), m);
    w.x = EGSMathFIXMul(v.x, t[2]);
    w.y = EGSMathFIXMul(v.y, t[2]);
    w.z = EGSMathFIXMul(v.z, t[2]);
    OBJ_PARA_2374(t[1], arg, c, &r);
    d.x = r.x - w.x;
    d.y = r.y - w.y;
    d.z = r.z - w.z;
    *(ParaVec *)(gobj + 0x130) = d;
}

/* AUTHORED name: OBJ_PARA.BNR +0x0000 (no SYPHON.MAP symbol). PARA message dispatcher: kill (9), init (0xF), spawn/update and player-contact messages for objects not of type 0x6C. */
void OBJ_PARA_0000(uint8_t *msg)
{
    extern uint8_t D_80120900[];
    extern void sf_func_80012CD4(uint8_t *list, int32_t id);
    extern void sf_func_80012D70(uint8_t *list, int32_t id);
    extern void sf_func_80042CF4(int16_t id, int32_t sound);
    extern void sf_func_8015BB50(int16_t id, int32_t value);
    extern void OBJ_PARA_01D4(uint8_t *gobj);
    extern void OBJ_PARA_025C(uint8_t *gobj);
    extern void OBJ_PARA_02D4(uint8_t *gobj);
    extern void OBJ_PARA_0450(uint8_t *gobj);
    extern void OBJ_PARA_21A0(uint8_t *msg);
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *gobj = (uint8_t *)gGobjArray[value];
    int32_t type;
    uint8_t *q;

    if (gameObjectsInfo[value * 76 + 0x2A] != 0x6C) {
    type = *(uint16_t *)msg;
    if (type == 9) {
        SF_SCRATCHPAD_ASM_CALL1(OBJ_PARA_0450, gobj);
        SysPostMessage(9, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
    } else if (type == 0xF) {
        OBJ_PARA_02D4(gobj);
    } else if (type == 5) {
        gobj[0x27] = (gobj[0x27] | 1) & ~2;
        sf_func_80012CD4(D_80120900, *(int32_t *)(gobj + 8));
        OBJ_PARA_025C(gobj);
    } else if (type == 4) {
        gobj[0x27] = (gobj[0x27] | 2) & ~1;
        sf_func_80012D70(D_80120900, *(int32_t *)(gobj + 8));
    } else if (type == 0x10) {
        q = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x188);
        if (q)
            sf_func_80042CF4(*(int16_t *)(q + 2), 0x73);
    } else if (type == 2) {
        gobj[0x26] = 0;
        sf_func_8015BB50(*(int16_t *)(gobj + 2), 0);
        gobj[0x25] = 0xFF;
        gobj[0x27] |= 2;
        OBJ_PARA_01D4(gobj);
    }
    } else
        OBJ_PARA_21A0(msg);
}

/* AUTHORED name: OBJ_PARA.BNR +0x21A0 (no SYPHON.MAP symbol). PARA attach/detach handler: on 0x10/0x11 attaches the player (or partner) to the chute, switches joystick mode and queues the camera callback. */
void OBJ_PARA_21A0(uint8_t *msg)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *D_8012AAD0;
    extern uint8_t *D_8011F59C;
    extern int32_t D_8011F6EC;
    extern void OBJ_PARA_01BC(void);
    extern void OBJ_PARA_1B74(uint8_t *g, int32_t f);
    extern void OBJ_PARA_2028(uint8_t *g);
    extern void OBJ_PARA_20F4(uint8_t *g);
    extern void sf_func_80056530(uint8_t *g, int32_t a, int32_t b);
    extern void sf_func_80041920();
    extern void sf_func_80013610(void (*fn)(), int32_t a, uint8_t *g);
    extern void sf_func_8015BB50(int32_t id, int32_t a);
    int32_t type = *(uint16_t *)msg;
    uint8_t *g;
    if (type == 0x10) {
        g = (uint8_t *)gGobjArray[*(int32_t *)(msg + 4)];
        if (g == gPlayerInfo || g == D_8012AAD0) {
            OBJ_PARA_1B74(g, 0);
            sf_func_80056530(g, 1, 0);
            sf_func_80013610(sf_func_80041920, 1, g);
        } else
            OBJ_PARA_1B74(g, 1);
        OBJ_PARA_20F4(g);
    } else if (type == 0x11) {
        g = (uint8_t *)gGobjArray[*(int32_t *)(msg + 4)];
        OBJ_PARA_2028(g);
        if (g == gPlayerInfo || g == D_8012AAD0)
            sf_func_80056530(g, 0, 0);
    } else if (type == 2) {
        int32_t id = *(int32_t *)(msg + 8);
        uint8_t *p = *(uint8_t **)(D_8011F59C + *(int32_t *)(gameObjectsInfo + id * 76) * 20 + 4);
        D_8011F6EC = id;
        if (*p) {
            g = (uint8_t *)gGobjArray[id];
            g[0x26] = 0;
            sf_func_8015BB50(*(int16_t *)(g + 2), 0);
            (*(uint8_t **)(g + 8))[8] |= 8;
            OBJ_PARA_01BC();
        }
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x1980 (no SYPHON.MAP symbol). Proximity test: checks the object lies within a 0xE0-unit box around the anchor point and writes the result point. */
void OBJ_PARA_1980(uint8_t *gobj, uint8_t *o, int32_t *out)
{
    typedef struct { int32_t x, y, z, pad; } ParaVec;
    extern uint8_t OBJ_PARA_246C(uint8_t *o, int32_t a, int32_t b);
    extern uint8_t OBJ_PARA_292C(uint8_t *o, int32_t a, int32_t b);
    extern void OBJ_PARA_29F4(uint8_t *o, ParaVec *v);
    extern int32_t OBJ_PARA_2A24(uint8_t *o);
    extern uint8_t OBJ_PARA_2A38(uint8_t *o);
    ParaVec c;
    ParaVec s;
    ParaVec e;
    uint8_t *q;

    s = **(ParaVec **)(o + 0xC);
    OBJ_PARA_292C(o, 2, 5);
    OBJ_PARA_29F4(o, &c);
    c.y += 0x180;
    if (OBJ_PARA_246C(o, 2, 5) && OBJ_PARA_2A38(o)
        && (uint32_t)(s.x - c.x + 0x70) < 0xE1
        && (uint32_t)(s.y - c.y + 0x70) < 0xE1
        && (uint32_t)(s.z - c.z + 0x70) < 0xE1) {
        SysPostMessage(0x18, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), OBJ_PARA_2A24(o), 0, 0, 0);
        OBJ_PARA_29F4(o, &e);
        q = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
        *(int32_t *)(q + 0x40) = (*(int32_t *)(q + 0x40) | 0x40) & ~0x80;
        *(ParaVec *)(q + 0x44) = e;
        *(ParaVec *)(q + 0x54) = e;
    }
    out[0] = c.x - s.x;
    out[1] = c.y - s.y;
    out[2] = c.z - s.z;
}
