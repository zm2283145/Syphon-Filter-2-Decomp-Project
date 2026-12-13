#include "sf/recovered.h"

/* Bulk sweep round 12: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* EGSGeometry_VectorAlignAlongPlane: Projects a vector onto a plane by removing its component along the plane normal. */
int32_t EGSGeometry_VectorAlignAlongPlane(int32_t *vector, const int32_t *normal,
                                         int32_t *output)
{
    auto inline void scalePlaneNormal(int32_t factor, int32_t *dot,
                                        const int32_t *normal, int32_t *scaled)
    {
        extern int32_t EGSMath_VectorModulus(int32_t *vector, int32_t *length);
        int32_t x = normal[0];
        *dot = factor;
        scaled[0] = EGSMathFIXMul(x, factor);
        scaled[1] = EGSMathFIXMul(normal[1], *dot);
        scaled[2] = EGSMathFIXMul(normal[2], *dot);
    }
    int32_t direction[4];
    int32_t scaled[4];
    int32_t dot;
    int32_t length;
    int32_t factor = EGSMathFIXMul(vector[0], normal[0])
                   + EGSMathFIXMul(vector[1], normal[1])
                   + EGSMathFIXMul(vector[2], normal[2]);

    scalePlaneNormal(factor, &dot, normal, scaled);
    direction[0] = vector[0] - scaled[0];
    direction[1] = vector[1] - scaled[1];
    direction[2] = vector[2] - scaled[2];

    if (direction[0] == 0 && direction[1] == 0 && direction[2] == 0) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
        return 1;
    }

    GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
    EGSMath_VectorModulus(vector, &length);
    output[0] = EGSMathFIXMul(direction[0], length);
    output[1] = EGSMathFIXMul(direction[1], length);
    output[2] = EGSMathFIXMul(direction[2], length);
    return 0;
}

/* WeaponUpdate: Per-frame weapon pickup update: animates dropped weapons and hands them to nearby players. */
void WeaponUpdate(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfWuVec;

    extern int32_t mWeaponUsed[30];
    extern uint8_t *mWeaponAnimPool[30];
    extern uint8_t mWeaponFramePool[];
    extern uint8_t *gTerrSector_b __asm__("gTerrSector");
    extern struct { uint8_t pad[14]; uint8_t ammo; uint8_t rest[21]; } gWeaponInfo[30];
    extern void EGSDisplayAddAnim(uint8_t *display, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(uint8_t *display, uint8_t *anim);
    extern void PickupSetDataIDs_s(uint32_t packed, int16_t *a, int16_t *b) __asm__("PickupSetDataIDs");
    extern void PickupObjectSet(int32_t id, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern uint8_t PickupObjectTake(int32_t id, int32_t a);
    uint8_t **disp = *(uint8_t ***)(*(uint8_t **)(gobj + 32) + 224);
    int32_t i;
    SfWuVec pos;
    int32_t dist;
    int16_t id1;
    int16_t id2;
    int32_t ammo;

    for (i = 0; i < 30; i++) {
        uint8_t *anim = mWeaponAnimPool[i];

        if (mWeaponUsed[i] < 0)
            continue;
        if (**(int32_t **)(gTerrSector_b + mWeaponUsed[i] * 64) != 0) {
            if (*(uint8_t **)(anim + 12) == 0) {
                *(uint8_t **)(anim + 12) = mWeaponFramePool + i * 36;
                EGSDisplayAddAnim(*disp, anim);
            }
            pos = *(SfWuVec *)*(uint8_t **)(gobj + 12);
            pos.vy = -pos.vy;
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.vx, (int32_t *)(*(uint8_t **)(anim + 12) + 20), &dist);
            if (dist < 192) {
                PickupSetDataIDs_s(anim[22], &id1, &id2);
                if (id2 != 0)
                    ammo = gWeaponInfo[id2].ammo;
                else
                    ammo = 0;
                PickupObjectSet(*(int16_t *)(gobj + 2), -1, id1, id2, ammo, 0);
                if (PickupObjectTake(*(int16_t *)(gobj + 2), 0)) {
                    mWeaponUsed[i] = -1;
                    EGSDisplayDeleteAnim(gCameraArray, anim);
                }
            }
        } else if (*(uint8_t **)(anim + 12) != 0) {
            *(uint8_t **)(anim + 12) = 0;
            EGSDisplayDeleteAnim(*disp, anim);
        }
    }
}

/* iMovementGobjUpdateParentChildTranslation: Moves a child game object's frame along with its parent when the parent is not frozen. */
void iMovementGobjUpdateParentChildTranslation(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfPcVec;

    extern const SfPcVec D_8010A7BC;
    extern uint8_t imovementGobjIsFrozen_p(uint8_t *gobj, uint8_t *mi) __asm__("imovementGobjIsFrozen");
    extern void EGSFrameUpdateNode_p(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfPcVec c;
    SfPcVec d;
    SfPcVec prev;
    SfPcVec cur;
    uint8_t *frame;

    if (imovementGobjIsFrozen_p(gobj, mi)) {
        uint8_t *f = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
        prev = D_8010A7BC;
        EGSFrameUpdateNode_p(f);
        *(SfPcVec *)(mi + 356) = prev;
        return;
    }
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    prev = *(SfPcVec *)mi;
    EGSFrameUpdateNode_p(frame);
    cur.vx = *(int32_t *)(frame + 20);
    cur.vy = *(int32_t *)(frame + 24);
    cur.vz = *(int32_t *)(frame + 28);
    cur.vy = -cur.vy;
    d.vx = cur.vx - prev.vx;
    d.vy = cur.vy - prev.vy;
    d.vz = cur.vz - prev.vz;
    d.vx = d.vx << 12;
    d.vy = d.vy << 12;
    d.vz = d.vz << 12;
    *(SfPcVec *)(mi + 356) = d;
    c.vx = *(int32_t *)(*(uint8_t **)(gobj + 12) + 96) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 112);
    c.vy = *(int32_t *)(*(uint8_t **)(gobj + 12) + 100) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 116);
    c.vz = *(int32_t *)(*(uint8_t **)(gobj + 12) + 104) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 120);
    prev.vx = d.vx - c.vx;
    prev.vy = d.vy - c.vy;
    prev.vz = d.vz - c.vz;
    *(int32_t *)(mi + 112) += prev.vx;
    *(int32_t *)(mi + 116) += prev.vy;
    *(int32_t *)(mi + 120) += prev.vz;
}

/* iFriendlyGetFuzzyDistancePoint2Point: Approximate distance between two points used by friendly AI. */
int32_t iFriendlyGetFuzzyDistancePoint2Point(int32_t *p0, int32_t *p1)
{
    #define FRIENDLY_SWAP(x, y) { \
        uint8_t *pa_ = (uint8_t *)&(x); \
        uint8_t *pb_ = (uint8_t *)&(y); \
        uint32_t n_ = sizeof(x); \
        int32_t unit_; \
        uint32_t al_ = (uint32_t)pa_ | (uint32_t)pb_ | n_; \
        if (al_ & 1) unit_ = 1; \
        else if (al_ & 2) unit_ = 2; \
        else unit_ = 4; \
        n_ /= unit_; \
        while (n_-- != 0) { \
            switch (unit_) { \
            case 4: { uint32_t t_ = *(uint32_t *)pa_; *(uint32_t *)pa_ = *(uint32_t *)pb_; *(uint32_t *)pb_ = t_; } break; \
            case 2: { uint16_t t_ = *(uint16_t *)pa_; *(uint16_t *)pa_ = *(uint16_t *)pb_; *(uint16_t *)pb_ = t_; } break; \
            case 1: { uint8_t t_ = *pa_; *pa_ = *pb_; *pb_ = t_; } break; \
            } \
            pa_ += unit_; \
            pb_ += unit_; \
        } \
    }

    int32_t d[3];
    int32_t a[3];

    d[0] = p0[0] - p1[0];
    d[1] = p0[1] - p1[1];
    a[0] = __builtin_abs(d[0]);
    d[2] = p0[2] - p1[2];
    a[1] = __builtin_abs(d[1]);
    a[2] = __builtin_abs(d[2]);
    if (a[0] < a[1]) FRIENDLY_SWAP(a[0], a[1]);
    if (a[0] < a[2]) FRIENDLY_SWAP(a[0], a[2]);
    return a[0] + ((a[1] + a[2]) >> 2);
}

/* iShadowBuildSlot: Builds the screen-space shadow polygons for one shadow slot. */
uint8_t iShadowBuildSlot(uint8_t *camera, uint8_t *gobj, uint8_t *poly, int32_t count)
{
    #define NULL ((void *)0)
    typedef struct SfShadowVertex {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t pad;
} SfShadowVertex;
    extern uint8_t iShadowCalculateVertices(uint8_t *gobj, SfShadowVertex *center, SfShadowVertex *verts, int32_t count);
    extern uint8_t iShadowGetColor(uint8_t *gobj, uint8_t *color);
    extern void EGSDisplaySetupTransformLocalToScreen(uint8_t *camera, uint8_t *matrix);
    extern void EGSDisplayTransformWorldToScreen(SfShadowVertex *in, SfShadowVertex *out);
    extern int32_t iShadowBuildAndAddPolys(uint8_t *camera, uint8_t *gobj, uint8_t *poly, uint8_t *view, SfShadowVertex *v,
                                       int32_t count, uint8_t *color);

    SfShadowVertex center;
    SfShadowVertex view;
    SfShadowVertex verts[4];
    SfShadowVertex screen[4];
    uint8_t color[8];
    int32_t i;

    if (gobj != NULL && *(uint8_t **)(gobj + 12) != NULL && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) != NULL
        && iShadowCalculateVertices(gobj, &center, verts, count) && iShadowGetColor(gobj, color)) {
        view.x = 0;
        view.y = 0;
        view.z = *(int32_t *)(poly + 56);
        EGSDisplaySetupTransformLocalToScreen(camera, *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 372);
        if (view.z > 0) {
            for (i = 0; i < count; i++) {
                EGSDisplayTransformWorldToScreen(&verts[i], &screen[i]);
            }
#ifdef SF_PS1_MATCHING
            {
                 
                register uint8_t *cameraArg __asm__("$4") = camera;
                register uint8_t *gobjArg __asm__("$5") = gobj;
                register uint8_t *polyArg __asm__("$6") = poly;
                register uint8_t *viewArg __asm__("$7") = (uint8_t *)&view;
                __asm__("" : : "r"(cameraArg), "r"(gobjArg), "r"(polyArg), "r"(viewArg));
                return iShadowBuildAndAddPolys(cameraArg, gobjArg, polyArg, viewArg, screen, count, color);
            }
#else
            return iShadowBuildAndAddPolys(camera, gobj, poly, (uint8_t *)&view, screen, count, color);
#endif
        }
    }
    return 0;
}

/* ssEvaluateIf: Evaluates a level script IF condition against the script condition table. */
uint8_t ssEvaluateIf(uint16_t *pc)
{
    typedef struct SfScriptView {
        uint8_t pad_00[12];
        uint16_t *vars_0c;
        int16_t *timers_10;
    } SfScriptView;
    typedef struct SfCondEntry {
        uint8_t (*func_00)(uint32_t arg, uint32_t param);
        int16_t pad_04;
        int16_t param_06;
    } SfCondEntry;
    extern SfScriptView *ssLevelScript;
    extern SfScriptView *ssCurrentScript;
    extern SfCondEntry ssCondArray[];
#define SS_RESOLVE_VAR(v) \
    if ((v) & 0x2000) { \
        SfScriptView *script_; \
        if ((v) & 0x8000) { \
            script_ = ssLevelScript; \
        } else { \
            script_ = ssCurrentScript; \
        } \
        (v) = script_->vars_0c[(v) & 0xff]; \
    }
#define SS_EVAL_ARG(value) do { result = cond->func_00((value), param); } while (0)
    uint8_t result = 0;
    uint32_t param;

    for (;;) {
        uint32_t arg;
        uint32_t op;
        uint32_t flags;
        uint8_t isAnd;
        uint8_t isOr;
        uint32_t cmd;
        SfCondEntry *cond;

        param = 0;
        arg = pc[1];
        op = pc[0];
        pc += 2;
        flags = op << 16;
        isAnd = (flags >> 22) & 1;
        isOr = (flags >> 21) & 1;
        cmd = op >> 8;
        if (isOr && result)
            return 1;
        if (isAnd && !result)
            return 0;
        if (!(cmd & 0x80) || cmd >= 249)
            break;
        cond = &ssCondArray[cmd & 0x3f];
        if (cond->param_06 != 255)
            param = *pc++;
        SS_RESOLVE_VAR(param);
        if (flags & 0xC0000) {
            uint32_t any = flags & 0x40000;
            uint32_t base;
            uint32_t count;
            uint32_t i;

            SS_RESOLVE_VAR(arg);
            base = arg & 0xff;
            result = 0;
            count = (arg >> 8) & 0x7f;
            for (i = 0; i < count; i++) {
                SS_EVAL_ARG(ssCurrentScript->vars_0c[base++]);
                if (result) {
                    if (any)
                        break;
                } else if (!any) {
                    break;
                }
            }
        } else {
            SS_RESOLVE_VAR(arg);
            SS_EVAL_ARG(arg);
        }
        if (flags & 0x800000)
            result = !result;
    }
    return result;
}

/* sf_func_80074288: Sets up the highway texture sprite page and transparency. */
void sf_func_80074288(uint8_t *arg0, int32_t arg1)
{
    typedef struct { uint8_t pad[8]; uint8_t trans; uint8_t tex; uint8_t pad2[2]; } Entry;
    typedef struct { uint8_t pad[0xC]; int32_t flags; int16_t x, y; uint16_t w, h; uint8_t pad2[4]; uint16_t u, v; uint8_t pad3[0xC]; } Tex;
    typedef struct { int32_t code; uint8_t pad[4]; uint16_t w, h; int16_t tpage; uint8_t pad2; uint8_t v; uint16_t a, b; uint8_t pad3[4]; int16_t cx, cy; } Spr;
    extern Entry D_80114C98[];
    extern Tex *gHwayTexture_8011468C;
    Entry *ent = &D_80114C98[arg1];
    Spr *s = (Spr *)(arg0 + 0x30);
    Tex *t;
    int32_t mode, shift, tp, x;

    EGSTextureSetSpriteTransparency(s, ent->trans);
    t = &gHwayTexture_8011468C[ent->tex];
    mode = t->flags & 3;
    shift = 2 - mode;
    tp = GetTPage(mode, 0, t->x, t->y) & 0x1F;
    if (tp < 0x10) {
        arg0[0x3E] = (t->x - (tp << 6)) << shift;
    } else {
        arg0[0x3E] = (t->x - ((tp - 0x10) << 6)) << shift;
    }
    s->v = t->y;
    s->tpage = tp;
    s->w = t->w << shift;
    s->h = t->h;
    s->cx = s->w >> 1;
    s->cy = s->h >> 1;
    s->a = t->u;
    s->b = t->v;
    s->code |= 0x80000000 | (mode << 24);
}

/* InterfaceWeaponSelect: Drives the HUD weapon-select menu: opens and closes it, scrolls the weapon sprites and commits the selected weapon. */
void InterfaceWeaponSelect(uint8_t *iface, int32_t open, int32_t dir)
{
    typedef struct { int16_t x; uint8_t rest[10]; } Spr;
    extern uint8_t D_8011F144[4];
    extern int32_t JoystickSetMode(uint8_t *joy, int32_t mode);
    extern void WeaponSelect(uint8_t *gobj, int32_t mode, int32_t quiet);
    extern void InterfaceWeaponDisplayUpdate(uint8_t *iface);
    extern void SpriteHideMulti(uint8_t *display, uint8_t *multi);
    extern void iMakeWeaponMenuSprites(uint8_t *iface);
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iRotateWeaponMenu(uint8_t *iface, int32_t dir);
    extern void iDestroyWeaponMenuSprites(uint8_t *iface);
    extern void iDeleteDoodads(uint8_t *iface);
    extern void WeaponReload(uint8_t *gobj, int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void InterfaceWeaponChange(uint8_t *iface);
    uint8_t *gobj = **(uint8_t ***)(iface + 0x20);
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC);
    uint8_t *m = iface + 0xA28;
    int32_t state;
    int32_t d;
    int32_t n;
    int32_t weapon;
    int32_t ok;

    if ((int32_t)WeaponNumAvailable(gobj) < 2)
        return;
    if ((uint8_t)open && (*(int32_t *)(iface + 0xB20) == -5 ||
                          *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC) + 8) != 6))
        *(int32_t *)(iface + 0xB78) = JoystickSetMode(joy, 6);
    if (*(int32_t *)(m + 0xF8) <= 0) {
        if (*(int32_t *)(iface + 0xCC8)) {
            ok = 1;
            goto have;
        }
        if (*(int32_t *)(iface + 0x1028)) {
            ok = 1;
            goto have;
        }
    }
    ok = *(int32_t *)(iface + 0x64) != 1;
have:
    if (ok) {
        state = *(int32_t *)(m + 0xF8);
        if (state <= 0) {
            if (!(uint8_t)open) {
            if (state < -4)
                return;
            WeaponSelect(gobj, 35, 0);
            *(int32_t *)m = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
            InterfaceWeaponDisplayUpdate(iface);
            *(int32_t *)(m + 0xF8) = -5;
            if (*(int32_t *)(m + 0x150) != 6)
                *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
            return;
            }
            if (state < 0)
                *(int32_t *)(m + 0xF8) = state + 1;
            return;
        }
        open = 0;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state >= 0) {
        if ((uint8_t)open) {
            if (state == 0) {
                EGSDisplayBuildLineF(iface + 0xCC8, 0x808080, ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xC8);
                EGSDisplayBuildLineF(iface + 0xCE0, 0x808080, ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xC8);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + 0xCC8);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + 0xCE0);
                EGSDisplayBuildPoly4F(iface + 0x1028, 0x503028, ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xC8,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xC8);
                EGSDisplayBuildPoly4F(iface + 0x1048, 0x503028, ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0x30,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0x30);
                iface[0x1037] |= 2;
                iface[0x1057] |= 2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + 0x1028);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + 0x1048);
                SpriteHideMulti(*(uint8_t **)(iface + 0x1C), iface + 0xAB0);
                iMakeWeaponMenuSprites(iface);
                *(int32_t *)(m + 0xF4) = TextReplaceString(*(int32_t *)(m + 0xF4), D_8011F144);
            }
            if (*(int16_t *)(m + 0x120) != 0) {
                d = *(int16_t *)(m + 0x120);
                if ((uint32_t)(d + 32) > 64)
                    d >>= 2;
                else
                    d >>= 1;
                if (d == 0) {
                    d = -1;
                    if (*(int16_t *)(m + 0x120) > 0)
                        d = 1;
                }
                for (n = 0; n < 7; n++)
                    SpriteSetMultiXY((SfSpriteMulti *)(m + 0xFC + n * 12), ((Spr *)(m + 0xFC))[n].x - d,
                                     *(int32_t *)(iface + 0x10) + 20);
            }
            if (dir != 0) {
                for (n = dir; n > 0; n--)
                    WeaponSelect(gobj, 35, 1);
                for (; n < 0; n++)
                    WeaponSelect(gobj, 36, 1);
                iRotateWeaponMenu(iface, dir);
            }
        } else if (state > 0) {
            iDestroyWeaponMenuSprites(iface);
            iDeleteDoodads(iface);
        }
    }
    if ((uint8_t)open) {
        *(int32_t *)(m + 0xF8) += 1;
        return;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state < -4)
        return;
    if (state < 2) {
        WeaponSelect(gobj, 35, 0);
    } else {
        weapon = *(int32_t *)(*(uint8_t **)(iface + 0x20) + 0xCC);
        if (weapon != *(int32_t *)m) {
            WeaponReload(gobj, weapon);
            CASRequestAction(*(int16_t *)(gobj + 2), 38);
        }
    }
    *(int32_t *)(m + 0xF8) = -5;
    InterfaceWeaponChange(iface);
    if (*(int32_t *)(m + 0x150) != 6)
        *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
}
