#include "sf/recovered.h"

int32_t sf_func_800162A8(uint8_t *obj, int32_t bone, uint32_t *in, uint32_t *out, uint8_t anim) {
    extern void GsSetProjection(int32_t);
    extern uint32_t EGSDisplayFindAnimBoneVertexNearAndFacing(uint8_t *, int32_t, uint32_t *, uint32_t *);
    extern uint32_t EGSDisplayFindHMDBoneNormalFacing(uint8_t *, int32_t, uint32_t *, uint8_t *);
    uint8_t *hmd;
    int32_t *list;
    uint8_t *ent;
    uint8_t *mat;
    uint32_t r;
    uint32_t t;
    int32_t i;
    int32_t j;
    int32_t n;
    int32_t k;
    
    hmd = *(uint8_t **)(*(uint8_t **)(obj + 0x10) + 0x20);
    list = *(int32_t **)(hmd + 0x10);
    for (i = 0; i < gCameraID; i++) {
        uint8_t *cam = gCameraArray + i * 0x1E0;
        if (obj == *(uint8_t **)(cam + 0x9C)) {
            list = (int32_t *)(cam + 0x134);
        }
    }
    GsSetProjection(300);
    if (list != 0) {
        for (i = 0; i < list[0]; i++) {
            ent = (uint8_t *)list[1] + i * 0x3C;
            if (*(int32_t *)(ent + 4) == *(int32_t *)(obj + 0x18)) {
                mat = ((uint8_t **)*(int32_t *)(ent + 4))[bone];
                if (anim) {
                    t = EGSDisplayFindAnimBoneVertexNearAndFacing(obj, bone, in, out);
                } else {
                    t = EGSDisplayFindHMDBoneNormalFacing(hmd, bone, in, obj);
                }
                if (t == 0) {
                    return 0;
                }
                j = 0;
                n = *(int32_t *)(ent + 0xC);
                r = t;
                if (!anim) {
                    ApplyMatrixLV(mat, in, out);
                    out[0] += *(int32_t *)(mat + 0x14);
                    out[1] += *(int32_t *)(mat + 0x18);
                    out[2] += *(int32_t *)(mat + 0x1C);
                    out[1] = -out[1];
                }
                if (n == 10) {
                    return 0;
                }
                for (; j < n; j++) {
                    if (r == ((uint32_t *)(ent + 0x10))[j]) {
                        return 0;
                    }
                    if (r < ((uint32_t *)(ent + 0x10))[j]) {
                        break;
                    }
                }
                for (k = n; j < k; k--) {
                    ((uint32_t *)(ent + 0x10))[k] = ((uint32_t *)(ent + 0x10))[k - 1];
                }
                ((uint32_t *)(ent + 0x10))[j] = r;
                *(int32_t *)(ent + 0xC) += 1;
                return 1;
            }
        }
    }
    return 0;
}

void sf_func_80029194(uint8_t *s, int32_t *a, int32_t *b) {
    typedef struct { int32_t x, y, z, w; } Quat;
    typedef struct { Quat q0; Quat q1; int32_t angle; int32_t sn; int32_t flags; Quat ref; } Slerp;
    extern int32_t EGSMathArccos(int32_t);
    extern int rsin(int);
    Slerp *sl = (Slerp *)s;
    int32_t dot;
    int32_t d0;
    int32_t d1;
    uint8_t neg;

    sl->q0 = *(Quat *)a;
    sl->q1 = *(Quat *)b;
    neg = 0;
    dot = (a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]) / 4096;
    if (sl->flags & 2) {
        d0 = (a[0] * sl->ref.x + a[1] * sl->ref.y + a[2] * sl->ref.z + a[3] * sl->ref.w) / 4096;
        d1 = (b[0] * sl->ref.x + b[1] * sl->ref.y + b[2] * sl->ref.z + b[3] * sl->ref.w) / 4096;
        if ((d0 < 0 && d1 > 0) || (d0 > 0 && d1 < 0)) {
            neg = 1;
        }
    } else if (dot < 0) {
        neg = 1;
    }
    if (neg) {
        dot = -dot;
        sl->q1.x = -sl->q1.x;
        sl->q1.y = -sl->q1.y;
        sl->q1.z = -sl->q1.z;
        sl->q1.w = -sl->q1.w;
    }
    if (dot < 0xFD8 && (sl->sn = rsin(sl->angle = EGSMathArccos(dot))) != 0) {
        sl->flags |= 1;
    } else {
        sl->flags &= ~1;
    }
}

void sf_func_8003B5FC(int16_t id) {
    typedef struct { int32_t w[4]; } FootPos;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t gSysInfo;
    extern uint8_t *gLevData2;
    extern int16_t D_8011F6B0;
    extern uint8_t D_8011F828;
    extern void *CollisionGobjGetFaceBelow(uint8_t *);
    extern int32_t CollisionAnimFaceGetTextureClass(void *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void EGSDisplayRegisterFootprint(uint8_t *, uint8_t *, FootPos *);
    uint8_t *gobj;
    FootPos pos;
    uint8_t deep;
    void *face;
    int32_t cls;
    int32_t pad;

    gobj = (uint8_t *)gGobjArray[id];
    pos = *(FootPos *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x88);
    deep = 0;
    if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
        face = CollisionGobjGetFaceBelow(gobj);
        if (face != 0) {
            cls = CollisionAnimFaceGetTextureClass(face);
            SysPlaySong(0, ((uint8_t *)&gSysInfo)[cls + 0x68] + 2, gobj, 0);
            if ((cls == 3 || cls == 0x13) && gSysInfo == 8) {
                deep = 1;
            } else if (D_8011F6B0 != -1 && (cls == 0x12 || D_8011F828 == 1)) {
                SysPostMessage(0x18, 4, 1, D_8011F6B0, 0, 0, 0, 0);
            }
        } else if (D_8011F6B0 != -1 && D_8011F828 == 1) {
            SysPostMessage(0x18, 4, 1, D_8011F6B0, 0, 0, 0, 0);
        }
        pad = (gobj != gPlayerInfo) * 4;
        if (*(*(uint8_t **)(gobj + 0x10) + 0xC) == 6) {
            EGSDeviceControllerVibrate(0, pad, 1, 3);
        }
        EGSDeviceControllerVibrate(1, pad, 200, 3);
    } else {
        SysPlaySong(0, ((uint8_t *)&gSysInfo)[gLevData2[0x13] + 0x68] + 2, gobj, 0);
    }
    if (deep || D_8011F828 == 2) {
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x1C), SpriteFootFxTextureGet(0), &pos);
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 4), SpriteFootFxTextureGet(1), &pos);
    }
}

void sf_func_80042484(uint8_t *gobj, uint8_t *cas, uint8_t *anim, int32_t arg3) {
    extern uint8_t *CASGetAnimSequence(uint8_t *, int32_t, int32_t);
    extern void BFClear(uint8_t *, uint8_t *, int32_t);
    extern uint8_t *gCASAnimDataList[];
#define BFT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
#define BFC(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] &= ~mask_; \
    })
    int32_t *q;
    uint8_t *seq;
    uint8_t *e;
    uint8_t found;

    q = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x10) + 0x10) + 8);
    found = 0;
    if (q[0] != -1 && q[q[0] + 4] == 2) {
        seq = CASGetAnimSequence(cas, anim[1], arg3);
        if (seq != 0) {
            if (seq[6] != 0xFF && (e = gCASAnimDataList[seq[6]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 0x10), (uint32_t *)(e + 8), 0x2B);
                found = 1;
                BFClear(*(uint8_t **)(gobj + 0x10), e + 0x10, 0x2B);
            }
            if (seq[7] != 0xFF && (e = gCASAnimDataList[seq[7]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 0x10), (uint32_t *)(e + 8), 0x2B);
                found = 1;
                BFClear(*(uint8_t **)(gobj + 0x10), e + 0x10, 0x2B);
            }
            if (seq[8] != 0xFF && (e = gCASAnimDataList[seq[8]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 0x10), (uint32_t *)(e + 8), 0x2B);
                found = 1;
                BFClear(*(uint8_t **)(gobj + 0x10), e + 0x10, 0x2B);
            }
        }
    }
    if (!found) {
        BFSet(*(uint32_t **)(gobj + 0x10), (uint32_t *)(cas + 0x20), 0x2B);
        BFClear(*(uint8_t **)(gobj + 0x10), cas + 0x28, 0x2B);
    }
    if (anim[0] == 1) {
        uint8_t *bits = *(uint8_t **)(gobj + 0x10);
        if (BFT(bits, 20) && !BFT(bits, 38)) {
            BFC(bits, 20);
        }
    }
}

void sf_func_8004CF8C(int16_t id, int32_t msg) {
    typedef struct { uint8_t pad[0x24]; uint16_t weapon : 6; uint16_t rest : 10; uint8_t pad2[0x4C - 0x26]; } ObjInfo;
    typedef struct { uint8_t flag; uint8_t pad[0x23]; } AmmoEntry;
    extern ObjInfo *gObjInfoA[] __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArrayA[] __asm__("gGobjArray");
    extern AmmoEntry gWeaponPickupAmmo[];
    extern uint8_t *gPlayerInfoA[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2InfoA[] __asm__("sf_gPlayer2Info");
    extern int32_t D_80138590;
    extern void TargetAcquire(uint8_t *, int32_t);
    extern int32_t TextIsStringShowing(int32_t);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern void TextRemoveString(int32_t);
    extern int32_t InterfaceMessage(int32_t, int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    uint8_t *gobj;
    uint8_t *info;
    int16_t *tgt;
    int32_t str;
    uint8_t bad;
    int32_t w;
    uint8_t *flags;
    uint8_t *cur;

    gobj = gGobjArrayA[0][id];
    info = *(uint8_t **)(gobj + 0x20);
    flags = info + 0x548;
    if (msg == 3) {
        if (flags[1] != 0) {
            flags[0] = 1;
            TargetAcquire(gobj, 1);
            flags[1] = 0;
            return;
        }
        TargetAcquire(gobj, 0);
        cur = *(uint8_t **)(gobj + 0x20);
        if (cur[0x548] == 0) {
            return;
        }
        tgt = *(int16_t **)(gobj + 0x14);
        str = *(int32_t *)(cur + 0x54C);
        bad = 0;
        if (*tgt < 0 || (gMultiPlayerFlag != 0 && !(*(int32_t *)tgt & 0x800000))) {
            bad = 1;
        }
        if (TextIsStringShowing(str) != 0) {
            if (bad) {
                TextChangeStringDuration(str, 0x28);
            } else {
                TextRemoveString(str);
            }
            return;
        }
        if (bad && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xE0) + 0x134) != 0x11) {
            if (gobj == gPlayerInfoA[0] || gobj == gPlayer2InfoA[0]) {
                w = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
            } else {
                w = gObjInfoA[0][*(int16_t *)(gobj + 2)].weapon;
            }
            if (gWeaponPickupAmmo[w].flag != 0) {
                *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x54C) = InterfaceMessage(*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xD8), D_80138590, 0);
            }
        }
    } else if (msg == 4) {
        flags[2] = 0;
        if (flags[0] != 0) {
            flags[1] = 1;
            return;
        }
        if ((gobj == gPlayerInfoA[0] || gobj == gPlayer2InfoA[0]) && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x204) != 0) {
            CASRequestAction(id, 0xE);
        }
        **(int16_t **)(gobj + 0x14) = -1;
        flags[0] = 1;
    }
}

void sf_func_8007C7E0(int32_t id, int32_t weapon) {
    typedef struct { uint8_t pad[0x24]; uint16_t weapon : 6; uint16_t rest : 10; uint8_t pad2[0x4C - 0x26]; } ObjInfo;
    extern ObjInfo *gObjInfo __asm__("gameObjectsInfo");
    extern int32_t npcReserveGrenade(uint8_t *);
    extern void npcFreeGrenade(uint8_t *);
    extern void CASRequestAction(int32_t, int32_t);
    extern void WeaponDrop(uint8_t *, int32_t);
    extern void WeaponReplace(uint8_t *);
    uint8_t *gobj;
    uint8_t *ai;
    int32_t reserved;
    ObjInfo *info;
    int32_t cur;

    gobj = (uint8_t *)gGobjArray[id];
    ai = *(uint8_t **)(gobj + 0x1C);
    reserved = 0;
    if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0) {
        cur = gObjInfo[*(int16_t *)(gobj + 2)].weapon;
        if (*(uint32_t *)ai & 0x80) {
            if (weapon == 0x16 || weapon == 0x17) {
                if (!npcReserveGrenade(gobj)) {
                    return;
                }
                reserved = 1;
            }
            if (weapon != cur) {
                CASRequestAction(id, 0x2D);
                if (!reserved && (cur == 0x16 || cur == 0x17)) {
                    npcFreeGrenade(gobj);
                }
                if (weapon == 0) {
                    WeaponDrop(gobj, 0);
                    gObjInfo[*(int16_t *)(gobj + 2)].weapon = 0;
                } else {
                    gObjInfo[*(int16_t *)(gobj + 2)].weapon = weapon;
                    WeaponReplace(gobj);
                }
                CASRequestAction(id, 0x26);
                *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x24) &= 0xFFE0FFFF;
            }
        } else {
            gObjInfo[*(int16_t *)(gobj + 2)].weapon = weapon;
            *(uint32_t *)(ai + 4) |= 0x100000;
        }
        if (!(cur == 0x16 || cur == 0x17)) {
            ai[0x18] = cur;
        }
    }
}

void sf_func_8007CAD0(uint8_t *gobj, uint32_t *target) {
    typedef struct { uint8_t pad[0x24]; uint16_t weapon : 6; uint16_t rest : 10; uint8_t pad2[0x4C - 0x26]; } ObjInfo;
    extern ObjInfo *gObjInfoA[] __asm__("gameObjectsInfo");
    extern uint32_t pathInfo;
    extern uint8_t *gPlayerInfoA[] __asm__("gPlayerInfo");
    extern uint32_t gExeTickA[] __asm__("gExeTick");
    extern uint8_t *gPlayer2InfoA[] __asm__("sf_gPlayer2Info");
    extern uint8_t *npcFindGrenade(uint8_t *);
    extern void NPCChangeWeapon(int32_t, int32_t);
    extern void MovementGobjSetOrientationXZ(uint8_t *, uint8_t *, int32_t);
    extern void npcSetGrenadeDestination(uint8_t *, uint32_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern void NPCSetLOSFirstSeen(uint8_t *, int32_t);
    extern int32_t WeaponGetFireRate(int32_t);
    extern int rand(void);
#define BFT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
    uint8_t *ai;
    uint8_t *st;
    int32_t cur;
    uint8_t *g;
    int32_t w;
    int32_t ok;

    ai = *(uint8_t **)(gobj + 0x1C);
    st = *(uint8_t **)(ai + 8);
    cur = gObjInfoA[0][*(int16_t *)(gobj + 2)].weapon;
    g = npcFindGrenade(gobj);
    ok = 0;
    if (cur == 0x16 || cur == 0x17) {
        ok = 1;
    }
    if (g == 0 || !ok) {
        if (ok) {
            NPCChangeWeapon(*(int16_t *)(gobj + 2), cur);
        } else {
            NPCChangeWeapon(*(int16_t *)(gobj + 2), 0x16);
        }
        NPCPathDeltaToAction(pathInfo, gobj, target, (uint32_t *)(st + 0x10));
        return;
    }
    if (*g != 0 && !BFT(*(uint8_t **)(gobj + 0x10), 0x18)) {
        MovementGobjSetOrientationXZ(gobj, st + 0x10, 0);
        *(uint32_t *)(st + 0x24) &= 0xFFE0FFFF;
        *(int32_t *)(g + 4) = cur;
        npcSetGrenadeDestination(g, target, 1);
        CASRequestAction(*(int16_t *)(gobj + 2), 0x74);
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x1C) = gExeTickA[0];
        NPCSetLOSFirstSeen(gobj, 1);
        if (gobj == gPlayerInfoA[0] || gobj == gPlayer2InfoA[0]) {
            w = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            w = gObjInfoA[0][*(int16_t *)(gobj + 2)].weapon;
        }
        st[0x38] = WeaponGetFireRate(w) + 0x14 + (rand() & 0x1F);
        *(uint32_t *)(ai + 4) &= ~0x800;
    }
}

/* sf_func_800B36A0: script event dispatcher (other rows link it as iScriptEvent; that name is
 * already taken by the published 0x800B3644 row). Sets ssThis/ssData from the event payload,
 * ticks script timers on event 0 (re-dispatching event 8 on expiry), then scans the script's
 * trigger list and runs the first matching handler. gcc-2.7.2-psx, --dont-force-G0. */
void sf_func_800B36A0(uint8_t *script, int32_t event, uint32_t data) {
    extern uint8_t *ssLevelScript;
    extern void PushScriptState(uint8_t *, int32_t);
    extern void iScriptEvent(uint32_t);
    extern uint8_t evgobjCheck(uint32_t, uint32_t);
    extern uint8_t evgenCheck(uint32_t, uint32_t);
    extern void func_800B3158(uint16_t *);
    extern void PopScriptState(void);
    uint16_t *p;
    int32_t kind;
    uint32_t hdr;
    uint32_t key;
    uint32_t type;
    int32_t i;
    int32_t n;
    int16_t *t;
    int32_t v;

    p = *(uint16_t **)(script + 8);
    kind = event & 0xFFFF;
    PushScriptState(script, event);

    if (kind == 5 && script == ssLevelScript) {
        iScriptEvent(data);
    } else if (kind == 0x24) {
        ssData = data;
    } else if (kind == 6) {
        ssThis = data >> 6;
        data &= 0x3F;
        ssData = data;
    } else if (kind == 9 || kind == 0x19 || kind == 0x1D) {
        ssData = data >> 9;
        data &= 0x1FF;
        ssThis = data;
    } else {
        ssThis = data;
        ssData = 0;
    }
    if (kind == 0) {
        n = script[3];
        for (i = 0; i < n; i++) {
            t = (int16_t *)(i * 2 + *(int32_t *)(script + 0x10));
            v = *t - 1;
            if (v >= -1) {
                *t = v;
            }
            if (v == 0) {
                sf_func_800B36A0(script, 8, i);
            }
        }
    }
    for (;; p += hdr & 0xFF) {
        hdr = p[0];
        key = p[1];
        type = hdr >> 8;
        if (key == 0x3FFF) {
            key = data;
        } else if (kind == 5) {
            key &= 0xFFF;
            data &= 0xFFF;
        }
        if (type == 0xFF) {
            break;
        }
        if ((type & 0x3F) != kind) {
            continue;
        }
        if (key == data || ((key & 0x8000) && evgobjCheck(data, key)) || ((key & 0x4000) && evgenCheck(data, key))) {
            func_800B3158(p + 2);
            break;
        }
    }
    PopScriptState();
}
