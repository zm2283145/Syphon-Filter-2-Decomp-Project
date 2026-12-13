#include "sf/recovered.h"

/* Bulk sweep round 41: seven INIT overlay routines and two MOVIE overlay routines. Six INIT routines
 * were written from the SF2 retail disassembly; iInterfaceCreateMultiplayer, movieGetFrameFromStream
 * and MovieOpen are ported from matched SF3 routines. Each is compiled with gcc-2.7.2-psx and checked
 * against its retail overlay file offset and SHA-256; the manifest records any assembler flags. */

/* ===== RestoreSubobjectives (INIT.OVL 0x5470) =====
 * Named by the January 17 SYPHON.MAP init.text order (between iLevelSoundStartAmbients and
 * FinishSettingUpGameObjects, same 0x28C-byte span). For each interact sub-objective it collects
 * up to four matching game objects (by category and type), counts the ones already satisfied
 * (destroyed or flagged), then rebuilds each "objects remaining" message through
 * StringObjectiveObjectsRemaining. */
void RestoreSubobjectives(void)
{
    typedef struct {
        int32_t numObjectives;
        uint8_t pad04[0x20];
        int32_t numInteract;
        uint8_t pad28[0x28];
        int16_t type[10];
        int16_t gobjType[10];
        uint8_t destroyed[10];
        uint8_t pad82[0x76];
        int32_t interactObj[2];
        int32_t total[2];
        int32_t count[2];
        int16_t gobj[2][4];
        uint8_t checkpoint[2];
        uint8_t noFail[2];
        char *msg[2];
    } SfLvl;
    typedef struct {
        uint8_t pad00[0x100];
        int32_t a100[2];
        int32_t a108[2];
        uint8_t pad110[0x14];
        int32_t a124[2];
        int32_t a12C[2];
        int32_t a134[2];
        int32_t a13C[2];
        int32_t a144[2];
        char buf[2][256];
    } SfObj;
    typedef struct { uint8_t pad[0x2A]; uint8_t cat; uint8_t pad2b[0x1F]; int16_t type; } SfGoi;
    extern SfLvl mLevelObjectives;
    extern SfObj *gObjectives;
    extern int32_t gLevelGameObjCount;
    extern void StringObjectiveObjectsRemaining();
#define L mLevelObjectives
    int32_t g, i, n, obj, cat, type;
    uint8_t *gobj;

    if (L.numInteract <= 0)
        return;
    n = L.numInteract;
    for (g = 0; g < gLevelGameObjCount; g++) {
        gobj = (uint8_t *)gGobjArray[g];
        if (gobj == 0)
            continue;
        cat = ((SfGoi *)gameObjectsInfo)[g].cat;
        type = ((SfGoi *)gameObjectsInfo)[g].type;
        for (i = 0; i < n; i++) {
            obj = L.interactObj[i];
            if (L.type[obj] == cat && (L.gobjType[obj] == type || L.gobjType[obj] == -1)) {
                if (L.total[i] >= 4)
                    break;
                L.gobj[i][L.total[i]] = g;
                L.total[i]++;
                if (!L.destroyed[obj]) {
                    if (!(gobj[0] & 0x20))
                        continue;
                } else if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0)
                    continue;
                L.count[i]++;
            }
        }
    }
    for (i = 0; i < L.numInteract; i++) {
        obj = L.interactObj[i];
        if (L.type[obj] != -1 && (L.msg[i][0] != '.' || L.msg[i][1] != 0))
            StringObjectiveObjectsRemaining(gObjectives->buf[i], gObjectives->a124[i], gObjectives->a12C[i],
                gObjectives->a134[i], gObjectives->a108[i], gObjectives->a100[i]);
    }
#undef L
}

/* ===== ObjectRaiseTopOfBoxIfTooShort (INIT.OVL 0x5C70) =====
 * Named by the January 17 SYPHON.MAP init.text order: it follows
 * ObjectMakeMaximumBox and precedes iObjHasPath, with the same 0x200-byte
 * span. The object's rotation is copied with the odd elements negated, and
 * the axis whose rotated vy is largest in magnitude is chosen; if the bounding
 * box on that axis is shorter than minHeight, the edge facing up is moved out
 * by the shortfall (a branchless clamp). The shortfall reuses the
 * largest-magnitude temporary, as the retail register allocation does. */
void ObjectRaiseTopOfBoxIfTooShort(uint8_t *object, int32_t minHeight)
{
    typedef struct { int16_t m[3][3]; int32_t t[3]; } BoxMatrix;
    typedef struct { int32_t vx, vy, vz, pad; } BoxVector;

    BoxMatrix m;
    BoxVector v[3];
    uint8_t *p;
    int16_t *s;
    BoxVector *b;
    int32_t a0, a1, a2, mx, k, t;

    p = *(uint8_t **)(object + 8);
    if (p == 0)
        return;
    s = *(int16_t **)(p + 0xc);
    b = *(BoxVector **)(p + 0x10);
    m.m[0][0] = s[0];
    m.m[0][1] = -s[1];
    m.m[0][2] = s[2];
    m.m[1][0] = -s[3];
    m.m[1][1] = s[4];
    m.m[1][2] = -s[5];
    m.m[2][0] = s[6];
    m.m[2][1] = -s[7];
    m.m[2][2] = s[8];
    v[0].vx = m.m[0][0];
    v[0].vy = m.m[1][0];
    v[0].vz = m.m[2][0];
    v[1].vx = m.m[0][1];
    v[1].vy = m.m[1][1];
    v[1].vz = m.m[2][1];
    v[2].vx = m.m[0][2];
    v[2].vy = m.m[1][2];
    v[2].vz = m.m[2][2];
    a0 = abs(v[0].vy);
    a1 = abs(v[1].vy);
    a2 = abs(v[2].vy);
    t = a1;
    if (t < a2)
        t = a2;
    mx = a0;
    if (mx < t)
        mx = t;
    if (mx == a0) {
        mx = minHeight - (b[1].vx - b[0].vx);
        k = -(mx > 0);
        mx &= k;
        if (v[0].vy >= 0)
            b[1].vx += mx;
        else
            b[0].vx -= mx;
    } else if (mx == a1) {
        mx = minHeight - (b[1].vy - b[0].vy);
        k = -(mx > 0);
        mx &= k;
        if (v[1].vy >= 0)
            b[0].vy -= mx;
        else
            b[1].vy += mx;
    } else if (mx == a2) {
        mx = minHeight - (b[1].vz - b[0].vz);
        k = -(mx > 0);
        mx &= k;
        if (v[2].vy >= 0)
            b[1].vz += mx;
        else
            b[0].vz -= mx;
    }
}

/* ===== InitFunction_0B198 (INIT.OVL 0xB198) =====
 * No January SYPHON.MAP routine has this 0x330-byte span, so it keeps the offset-based name.
 * Clears each player's 0x55C-byte gPlayerInfo record with memset and seeds its default fields. */
void InitFunction_0B198(void)
{
    typedef struct {
        uint8_t pad000[0x10];
        uint32_t flags10;
        int32_t id14;
        uint8_t pad018[0x1C];
        uint32_t flags34;
        uint8_t pad038[0x94];
        int32_t valCC;
        uint8_t pad0D0[0x130];
        uint8_t b200;
        uint8_t pad201[3];
        int32_t w204;
        int32_t w208;
        int32_t w20C;
        int16_t s210[4];
        int16_t s218;
        int16_t s21A;
        uint8_t pad21C[0x48];
        uint8_t b264;
        uint8_t pad265[0x12F];
        int32_t w394;
        uint8_t b398;
        uint8_t b399;
        uint8_t pad39A[2];
        int32_t w39C;
        int16_t s3A0[8];
        int16_t s3B0[8];
        int32_t w3C0;
        int32_t w3C4[8];
        int16_t s3E4[8];
        int16_t s3F4[8];
        int16_t s404[8];
        int16_t s414[8];
        int32_t w424;
        int16_t s428[10];
        int16_t s43C[10];
        uint8_t b450[10];
        uint8_t b45A[10];
        uint8_t b464[10];
        uint8_t pad46E[2];
        int32_t w470[35];
        uint8_t b4FC[35];
        uint8_t pad51F;
        int32_t w520;
        uint8_t b524;
        uint8_t pad525[3];
        int16_t s528;
        int16_t s52A;
        uint8_t pad52C[4];
        int32_t w530;
        int32_t w534;
        int32_t w538;
        uint8_t pad53C[0x10];
        int32_t w54C;
        int32_t w550;
        int32_t w554;
        int32_t w558;
    } SfPlayerInfo;
    extern SfPlayerInfo gPlayerInfo[];
    int32_t i, k;

    for (i = 0; i < 2; i++) {
        memset(&gPlayerInfo[i], 0, sizeof(SfPlayerInfo));
        gPlayerInfo[i].id14 = -1;
        gPlayerInfo[i].valCC = 0;
        gPlayerInfo[i].b200 = 1;
        gPlayerInfo[i].w204 = 0;
        gPlayerInfo[i].w208 = 0;
        gPlayerInfo[i].w20C = 0;
        gPlayerInfo[i].s218 = -1;
        gPlayerInfo[i].s21A = -1;
        gPlayerInfo[i].b264 = 0;
        gPlayerInfo[i].w394 = 0;
        gPlayerInfo[i].b398 = 1;
        gPlayerInfo[i].b399 = 1;
        gPlayerInfo[i].w530 = -1;
        gPlayerInfo[i].w534 = -1;
        gPlayerInfo[i].w538 = -1;
        gPlayerInfo[i].w54C = -1;
        gPlayerInfo[i].w550 = -1;
        gPlayerInfo[i].w554 = -1;
        gPlayerInfo[i].w558 = -1;
        gPlayerInfo[i].flags10 |= 4;
        gPlayerInfo[i].flags34 &= ~0x10000;
        for (k = 0; k < 4; k++) {
            gPlayerInfo[i].s210[k] = -1;
        }
        gPlayerInfo[i].w39C = 0;
        gPlayerInfo[i].w3C0 = 0;
        for (k = 0; k < 8; k++) {
            gPlayerInfo[i].s3B0[k] = 0;
            gPlayerInfo[i].s3A0[k] = -1;
            gPlayerInfo[i].w3C4[k] = -1;
            gPlayerInfo[i].s414[k] = -1;
            gPlayerInfo[i].s3E4[k] = -1;
            gPlayerInfo[i].s3F4[k] = -1;
            gPlayerInfo[i].s404[k] = -1;
        }
        gPlayerInfo[i].w424 = 0;
        for (k = 0; k < 10; k++) {
            gPlayerInfo[i].s428[k] = -1;
            gPlayerInfo[i].b45A[k] = 0;
            gPlayerInfo[i].b450[k] = 0;
            gPlayerInfo[i].s43C[k] = 0;
            gPlayerInfo[i].b464[k] = 0;
        }
        for (k = 0; k < 35; k++) {
            gPlayerInfo[i].w470[k] = -1;
            gPlayerInfo[i].b4FC[k] = 0;
        }
        gPlayerInfo[i].w520 = -1;
        gPlayerInfo[i].b524 = 0;
        gPlayerInfo[i].s528 = -1;
        gPlayerInfo[i].s52A = -1;
    }
}

/* ===== InitFunction_0EE94 (INIT.OVL 0xEE94) =====
 * Camera setup wrapper that follows CameraInit (0x80167510). No January
 * SYPHON.MAP routine has this 0x328-byte span, so it keeps the offset-based
 * InitFunction name. It clears the 0xDC-byte camera, takes its frame and slot
 * buffers from CameraBuffer0/1, defaults the position, angle, distance, kind
 * and mode argument, builds the model through CameraInit unless one is
 * passed, seeds position and angle, resets every frame and applies the mode,
 * activation and display flags. Returns 0 for a null camera or table. */
int32_t InitFunction_0EE94(uint8_t *cam, uint8_t *model, int32_t *pos, int32_t *ang, int32_t dist,
                           int32_t table, uint8_t kind, int32_t extra, int32_t frames, int32_t slots,
                           int32_t mode, int32_t *modeArg, uint8_t activate, uint8_t display)
{
    typedef struct { int32_t v[4]; } Vec4;
    typedef struct { uint8_t data[0x8C]; } FrameBuf;
    typedef struct { uint8_t data[0x144]; } SlotBuf;
    typedef struct {
        uint8_t *model;
        uint8_t pad04[8];
        int32_t first;
        Vec4 pos;
        int32_t vel[3];
        int32_t pad2C;
        int32_t acc[3];
        int32_t pad3C;
        Vec4 ang;
        int32_t angVel[3];
        int32_t pad5C;
        int32_t angAcc[3];
        uint8_t pad6C[0x2C];
        int32_t frames;
        FrameBuf *frameBuf;
        int32_t slots;
        SlotBuf *slotBuf;
    } Cam;
    extern Vec4 D_80158BEC;
    extern FrameBuf CameraBuffer0[];
    extern SlotBuf CameraBuffer1[];
    extern int32_t CameraGlobal1;
    extern int32_t CameraGlobal2;
    extern uint8_t *CameraInit(int32_t *pos, int32_t *ang, int32_t dist, int32_t table, int32_t kind,
                                  int32_t extra);
    extern void CameraResetFrameInfo(Cam *cam, int32_t frame, int32_t a, int32_t b);
    extern void CameraSetMode(Cam *cam, int32_t mode, int32_t *arg);
    extern void CameraActivate(Cam *cam, int32_t on);
    extern void CameraDisplay(Cam *cam, int32_t on);
    Vec4 defPos = D_80158BEC;
    Vec4 defAng = D_80158BEC;
    int32_t defMode[2] = { -1 };
    uint8_t ok = 1;
    int32_t i;

    if (cam == 0 || table == 0) {
        ok = 0;
    } else {
        memset(cam, 0, 0xDC);
        ((Cam *)cam)->frames = frames;
        ((Cam *)cam)->frameBuf = &CameraBuffer0[CameraGlobal1];
        ((Cam *)cam)->slots = slots;
        CameraGlobal1 += frames;
        ((Cam *)cam)->slotBuf = &CameraBuffer1[CameraGlobal2];
        CameraGlobal2 += slots;
        if (pos == 0) {
            pos = defPos.v;
        }
        if (dist < 0) {
            dist = 0x2AA;
        }
        if (kind >= 5) {
            kind = 2;
        }
        if (ang == 0) {
            ang = defAng.v;
        }
        if (modeArg == 0) {
            modeArg = defMode;
        }
        if (model == 0) {
            ((Cam *)cam)->model = CameraInit(pos, ang, dist, table, kind, extra);
        } else {
            ((Cam *)cam)->model = model;
        }
        ((Cam *)cam)->first = *(int32_t *)((Cam *)cam)->model;
        ((Cam *)cam)->pos = *(Vec4 *)pos;
        ((Cam *)cam)->vel[0] = 0;
        ((Cam *)cam)->vel[1] = 0;
        ((Cam *)cam)->vel[2] = 0;
        ((Cam *)cam)->acc[0] = 0;
        ((Cam *)cam)->acc[1] = 0;
        ((Cam *)cam)->acc[2] = 0;
        ((Cam *)cam)->ang = *(Vec4 *)ang;
        ((Cam *)cam)->angVel[0] = 0;
        ((Cam *)cam)->angVel[1] = 0;
        ((Cam *)cam)->angVel[2] = 0;
        ((Cam *)cam)->angAcc[0] = 0;
        ((Cam *)cam)->angAcc[1] = 0;
        ((Cam *)cam)->angAcc[2] = 0;
        for (i = 0; i < ((Cam *)cam)->frames; i++) {
            CameraResetFrameInfo((Cam *)cam, i, 0, 0);
        }
        CameraSetMode((Cam *)cam, mode, modeArg);
        if (activate == 1) {
            CameraActivate((Cam *)cam, 1);
        }
        CameraDisplay((Cam *)cam, display);
    }
    return ok;
}

/*
 * ShadowCreateTexture - INIT.OVL offset 0xF740 (nominal 0x80167FB8), 360 bytes.
 * Whole allocation: the previous routine ends with jr ra/nop at the entry and
 * the next prologue starts directly at the end. Named by the January SYPHON.MAP
 * (same 0x168-byte span between ShadowInit and ShadowLoadTexture) and by the
 * existing ShadowCreateTexture link at this address used by ShadowInit.
 * Builds the 32x16 15-bit shadow texture: radial falloff from
 * EGSMath_VectorModulus, scaled by the Chebyshev distance and clamped to 0..31
 * per channel. SVec mirrors the 16-byte vector the retail frame passes at sp+0x10.
 */
void ShadowCreateTexture(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SVec;
    extern uint16_t shadowTexture_80169798[32][16];
    extern void EGSMath_VectorModulus(SVec *v, int32_t *len);
    SVec v;
    int32_t len;
    int32_t x, y, a, ax, ay, c, tv, rv;

    for (y = 0; y < 32; y++) {
        for (x = 0; x < 16; x++) {
            v.vx = (x - 7) << 9;
            v.vy = y * 256 - 0xF00;
            v.vz = 0;
            EGSMath_VectorModulus(&v, &len);
            a = (0x1000 - len) * 155 / 8192;
            ax = v.vx;
            ay = v.vy;
            c = (ax >= 0) ? ax : -ax;
            ay = (ay >= 0) ? ay : -ay;
            if (c < ay) {
                c = ay;
            }
            a = a * (0x1000 - c / 2) / 4096;
            tv = (0 < a);
            tv = a & -tv;
            if (tv < 31) {
                rv = tv;
            } else {
                rv = 31;
            }
            a = rv;
            shadowTexture_80169798[y][x] = (a << 10) | ((a << 5) | 0x8000) | a;
        }
    }
}

/*
 * InitFunction_085EC - INIT.OVL offset 0x85EC (nominal 0x80160E64), 272 bytes.
 * Whole allocation: the previous routine ends with jr ra/nop at the entry and
 * the next prologue starts directly at the end. No January SYPHON.MAP routine
 * has a 0x110-byte span, so it keeps the offset-based name; the repository
 * already links its callers to func_80160E64. Seeds object byte +1 from the
 * player model or the gameObjectsInfo 6-bit level field, then sets bit 0x40
 * for players and for flag14 objects whose type is not 0x41. The retail return
 * copy (move v0,a2 into each exit) shows the second test was an inlined helper,
 * written here as a GNU nested inline function with a byte return.
 */
void InitFunction_085EC(void *arg)
{
    typedef struct { uint8_t pad0[0x24]; uint16_t level : 6; uint16_t fpad : 8; uint16_t flag14 : 1; uint16_t flag15 : 1; uint8_t pad26[4]; uint8_t type; uint8_t pad2b[0x21]; } ObjInfo;
    typedef struct { uint8_t pad0[0xCC]; int32_t cc; } Model;
    typedef struct { uint8_t b0; uint8_t b1; int16_t index; uint8_t pad4[0x1C]; Model *model; } Obj;
    extern Obj *gPlayerInfo;
    extern Obj *sf_gPlayer2Info;
    Obj *o = arg;
    auto inline uint8_t IsPlayerOrFlagged(Obj *p);
    uint8_t IsPlayerOrFlagged(Obj *p)
    {
        ObjInfo *info;
        int32_t r = 0;

        if (p == gPlayerInfo || p == sf_gPlayer2Info) {
            r = 1;
        } else {
            if (((ObjInfo *)gameObjectsInfo)[p->index].type != 0x41 && ((ObjInfo *)gameObjectsInfo)[p->index].flag14) {
                r = 1;
            }
        }
        return r;
    }


    if (o == gPlayerInfo || o == sf_gPlayer2Info) {
        o->b1 = o->model->cc;
    } else {
        o->b1 = ((ObjInfo *)gameObjectsInfo)[o->index].level;
    }
    if (IsPlayerOrFlagged(o)) {
        o->b1 |= 0x40;
    }
}

/*
 * iInterfaceCreateMultiplayer - INIT.OVL offset 0xC970 (nominal 0x801651E8), 912 bytes.
 * Whole allocation: the previous routine ends with jr ra/nop at the entry and
 * the next prologue starts directly at the end. Named by the January SYPHON.MAP
 * (same 0x390-byte span, between InterfaceInit and InterfaceCreate as in
 * retail). Ported from the SF3 INIT match InitFunction_0CBEC (SF3 INIT.OVL
 * +0xCBEC): same instruction stream once relocations are masked. Builds the
 * multiplayer split-screen interface block read by iInterfaceAnimateMP: frame
 * triangles, boxes, divider and tick lines, the text sprites and the score
 * strings, positioned by gSplitVertical. The constant-false flag keeps the
 * third-string path that retail still carries; with it off, the unused
 * frame, box and tick primitives are deleted again.
 */
void iInterfaceCreateMultiplayer(void)
{
    extern uint8_t *sf_mp_interface_80114a74;
    extern uint8_t gSplitVertical;
    extern char D_80158C64[];
    extern char D_80158C68[];
    extern char D_80158BC8[];
    typedef struct SfMpInterface {
        uint8_t prims[0x2D8];
        uint8_t *strings[3];
        uint8_t sprites[14][16];
    } SfMpInterface;
    extern uint8_t *TextAddPersistentString();
    extern void TextSetStringJustification();
    extern uint8_t *TextReplaceString();
    uint8_t *iface;
    uint8_t *s;
    int32_t i;
    int32_t flag = 0;

    iface = (uint8_t *)EGSMemMalloc(0x3C4);
    sf_mp_interface_80114a74 = iface;
    for (i = 0; i < 6; i++) {
        uint8_t *p = iface + 0x150 + i * 0x24;
        EGSDisplayBuildPoly3G(p, 0, 0x04000400, 0x04000400, 0x04000400, 0x503028, 0x503028);
        EGSDisplayAddPoly((uint8_t *)gTextCamera, p);
        *(int16_t *)(p + 4) = 1;
    }
    for (i = 0; i < 4; i++) {
        uint8_t *p = iface + 0x228 + i * 0x2C;
        EGSDisplayBuildPoly4G(p, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400, 0, 0x503028, 0x503028);
        EGSDisplayAddPoly((uint8_t *)gTextCamera, p);
        *(int16_t *)(p + 4) = 1;
    }
    for (i = 0; i < 2; i++) {
        uint8_t *p = iface + i * 0x18;
        EGSDisplayBuildLineF(p, 0x503028, 0x04000400, 0x04000400);
        EGSDisplayAddPoly((uint8_t *)gTextCamera, p);
        *(int16_t *)(p + 4) = 2;
    }
    for (i = 0; i < 12; i++) {
        uint8_t *p = iface + 0x30 + i * 0x18;
        EGSDisplayBuildLineF(p, 0x78463C, 0x04000400, 0x04000400);
        EGSDisplayAddPoly((uint8_t *)gTextCamera, p);
        *(int16_t *)(p + 4) = 2;
    }
    TextSpriteInitialize(iface + 0x2E4, 14);
    if (gSplitVertical)
        s = TextAddPersistentString(D_80158C64, iface + 0x2E4, -9, -0x69);
    else
        s = TextAddPersistentString(D_80158C64, iface + 0x2E4, -0x93, -8);
    TextSetStringJustification(s, 1);
    ((SfMpInterface *)iface)->strings[0] = TextReplaceString(s, D_80158BC8);
    if (gSplitVertical)
        s = TextAddPersistentString(D_80158C64, iface + 0x314, 8, 0x61);
    else
        s = TextAddPersistentString(D_80158C64, iface + 0x314, 0x93, 0);
    ((SfMpInterface *)iface)->strings[1] = TextReplaceString(s, D_80158BC8);
    if (flag) {
        ((SfMpInterface *)iface)->strings[2] = TextReplaceString(TextAddPersistentString(D_80158C68, iface + 0x344, 0, -4), D_80158BC8);
        TextSetStringJustification(((SfMpInterface *)iface)->strings[2], 0);
    } else {
        for (i = 2; i < 6; i++)
            EGSDisplayDeletePoly((SfAddress)gTextCamera, iface + 0x150 + i * 0x24);
        for (i = 2; i < 4; i++)
            EGSDisplayDeletePoly((SfAddress)gTextCamera, iface + 0x228 + i * 0x2C);
        for (i = 6; i < 12; i++)
            EGSDisplayDeletePoly((SfAddress)gTextCamera, iface + 0x30 + i * 0x18);
        ((SfMpInterface *)iface)->strings[2] = (uint8_t *)-1;
    }
}

/* ===== movieGetFrameFromStream (MOVIE.OVL 0x66C) =====
 * MOVIE.OVL +0x66C (0x801427BC), 528 bytes. Ported from the matched SF3 movieGetFrameFromStream (SF3 MOVIE.OVL +0x66C);
 * name from the January SYPHON.MAP. Divide trap checks need --expand-div. */
typedef struct { unsigned short id; unsigned short type; unsigned short secCount; unsigned short nSectors; unsigned long frameCount; } StHeader; int movieGetFrameFromStream(unsigned long **addr, StHeader **header)
{
    typedef struct {
        unsigned char loc[4];
        unsigned int size;
        int end;
        unsigned char startLoc[4];
    } MovieStream;

    extern MovieStream *gMovieFile;
    extern int gEndFrameNumber;
    extern unsigned int gMovieFrameNumber;
    extern unsigned char gMovieJustOpenedFlag;
    extern unsigned char gEndOfMovieFlag;
    extern unsigned int D_80146724;
    extern unsigned int D_80146728;
    extern int StGetNext(unsigned long **addr, StHeader **header);

    unsigned int i;
    int r;
    unsigned int frame;
    unsigned int limit = 300000;

    if (D_80146728 == D_80146724 && gMovieJustOpenedFlag == 0)
        gEndOfMovieFlag = 1;
    if (gEndOfMovieFlag == 0) {
        r = 1;
        i = 0;
        while (r == 1) {
            if (i++ >= limit)
                break;
            r = StGetNext(addr, header);
        }
        if (r == 1 || (*header)->type != 0x8001 || (*header)->secCount != 0)
            gEndOfMovieFlag = 1;
        if (gEndOfMovieFlag == 0) {
            if (gMovieJustOpenedFlag == 0) {
                frame = (*header)->frameCount;
                if (D_80146724 < frame || D_80146728 >= frame)
                    gEndOfMovieFlag = 1;
            } else if (gEndFrameNumber > 0) {
                D_80146724 = gEndFrameNumber;
            } else {
                D_80146724 = gMovieFile->size / ((*header)->nSectors << 11);
            }
        }
    }
    if (gEndOfMovieFlag == 0)
        frame = (*header)->frameCount;
    else
        frame = 0;
    D_80146728 = frame;
    gMovieFrameNumber = frame;
    return 0;
}

/* ===== MovieOpen (MOVIE.OVL 0xD10) =====
 * MOVIE.OVL +0xD10 (0x80142E60), 584 bytes. Ported from the matched SF3 MovieOpen (SF3 MOVIE.OVL +0xD10). */
int MovieOpen(int startSector, int endSector, int minX, int minY, int endFrame,
    int callback, int buffer, int bufferSize)
{
    typedef struct { unsigned char minute, second, sector, track; } CdlLOC;

    typedef struct {
        CdlLOC loc;
        int size;
        int end;
        CdlLOC startLoc;
    } MovieStream;

    extern MovieStream gMovieFileFake;
    extern MovieStream *gMovieFile;
    extern int gMovieMinXOnScreen, gMovieMinYOnScreen, gEndFrameNumber;
    extern int gEndOfMovieCallbackFunction, gUserSpecifiedBufferRemaining;
    extern int gUserSpecifiedBufferSizeRemaining;
    extern int gRingBuffer, gRingBufferNumSectors, gPartlyDecodedDataBufferIndex;
    extern unsigned char gMovieOpenFlag;
    extern char gMovieJustOpenedFlag, gStartOfMovieFlag, gEndOfFrameFlag;
    extern char gEndOfMovieFlag, gPauseFlag, gMustStartStreamingFlag;
    extern int gMovieColorMode;

    extern int MovieClose(void);
    extern void StClearRing(void);
    extern void DecDCTReset(int mode);
    extern void DecDCToutCallback(void (*fn)());
    extern void movieDrawDecodedStripOfMovieFrame();
    extern void DecDCTvlcBuild3(void);
    extern void StSetStream(int mode, int start, int end, int func1, int func2);
    extern void StSetRing(int buffer, int sectors);

    int r;
    int pos;

    gMovieFile = &gMovieFileFake;
    CdIntToPos(startSector, (uint8_t *)&gMovieFileFake.loc);
    CdIntToPos(startSector, (uint8_t *)&gMovieFileFake.startLoc);
    gMovieFileFake.end = endSector;
    gMovieFileFake.size = (endSector - startSector) << 11;
    if (minX < 0 || minY < 0)
        return 1;
    if (gMovieOpenFlag != 0) {
        r = MovieClose();
        if (r != 0) {
            MovieClose();
            return r;
        }
    }
    gMovieMinXOnScreen = minX;
    gMovieMinYOnScreen = minY;
    gEndFrameNumber = endFrame;
    if (endFrame <= 0)
        gEndFrameNumber = -1;
    gEndOfMovieCallbackFunction = callback;
    gUserSpecifiedBufferRemaining = buffer;
    gUserSpecifiedBufferSizeRemaining = bufferSize;
    gPartlyDecodedDataBufferIndex = 0;
    gMovieJustOpenedFlag = 1;
    gStartOfMovieFlag = 1;
    gEndOfFrameFlag = 1;
    gEndOfMovieFlag = 0;
    gPauseFlag = 0;
    gMustStartStreamingFlag = 1;
    EGSDeviceGraphicsGetColorMode((uint32_t *)&gMovieColorMode);
    DecDCTvlcBuild3();
    pos = gUserSpecifiedBufferRemaining;
    gRingBuffer = pos;
    gUserSpecifiedBufferRemaining = pos + (gRingBufferNumSectors << 11);
    gUserSpecifiedBufferSizeRemaining -= gRingBufferNumSectors << 11;
    if (gUserSpecifiedBufferSizeRemaining < 0) {
        MovieClose();
        return 0x1F;
    }
    StSetRing(pos, gRingBufferNumSectors);
    StClearRing();
    StSetStream(gMovieColorMode == 1, 1, gEndFrameNumber, 0, 0);
    DecDCTReset(0);
    DecDCToutCallback(movieDrawDecodedStripOfMovieFrame);
    gMovieOpenFlag = 1;
    return 0;
}
