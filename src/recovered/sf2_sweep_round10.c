#include "sf/recovered.h"

/* Bulk sweep round 10: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iTargetProbLos: Updates a target line-of-sight hit value from the visibility flags and lock time, scaled by level and difficulty and capped per weapon; resets it when the target is not visible. */
void iTargetProbLos(uint8_t *gobj)
{
    #define TARGET_GOBJ(i) ({ int16_t _i = (i); gGobjArray[_i]; })

    extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Info_gobj __asm__("sf_gPlayer2Info");
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gDifficultyHard;
    extern uint8_t gSuperAmmo;
    extern uint8_t *gLevData;
    uint8_t *t = *(uint8_t **)(gobj + 20);
    int32_t visible = 0;

    if (gobj == gPlayerInfo_gobj || gobj == gPlayer2Info_gobj) {
        uint8_t *o = TARGET_GOBJ(*(int16_t *)t);
        if ((*(uint32_t *)t & 0x20000) && *(int16_t *)(o + 2) == *(int16_t *)(t + 64))
            visible = 1;
    } else if ((*(uint32_t *)t & 0x20000) && *(int16_t *)t == *(int16_t *)(t + 64)) {
        uint32_t *st = *(uint32_t **)(gobj + 28);
        if ((st[0] & 0x40) && (!(st[1] & 1) || (st[0] & 0x800)))
            visible = 1;
    }
    if (visible) {
        if (gobj != gPlayerInfo_gobj && gobj != gPlayer2Info_gobj) {
            uint32_t b;
            int32_t k;

            visible = *(int32_t *)(t + 224);
            if (visible < 0) {
                int32_t now = gExeTick;

                b = visible & 0x7FFFFFFF;
                visible = now - ((int32_t *)t)[55];
                if (visible < 40)
                    ((int32_t *)t)[55] = now - ((b << 2) * (40 - visible)) / 40;
                else
                    ((int32_t *)t)[55] = now;
            }
            b = (uint32_t)(gExeTick - ((int32_t *)t)[55]) >> 2;
            if (b > 1024)
                b = 1024;
            *(int32_t *)(t + 224) = b;
            if (*(int16_t *)t == *(int16_t *)(gPlayerInfo_gobj + 2) || (gMultiPlayerFlag && *(int16_t *)t == *(int16_t *)(gPlayer2Info_gobj + 2))) {
                k = *(int16_t *)(gLevData + 76)
                    + ((int32_t)(*(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) << 20) >> 28);
                if (k < 0)
                    k = 0;
            } else {
                k = 3;
            }
            if (gDifficultyHard
                && (*(int16_t *)t == *(int16_t *)(gPlayerInfo_gobj + 2) || (gMultiPlayerFlag && *(int16_t *)t == *(int16_t *)(gPlayer2Info_gobj + 2)))
                && !(*(uint32_t *)(*(uint8_t **)(gobj + 28) + 4) & 1)) {
                if (sf2_level_index[0] == 0)
                    k += 5;
                else
                    k += 6;
            }
            *(int16_t *)(t + 46) = k * b;
            if (*(int16_t *)(t + 46) > *(int16_t *)(*(uint8_t **)(t + 28) + 26))
                *(int16_t *)(t + 46) = *(int16_t *)(*(uint8_t **)(t + 28) + 26);
        } else if (gSuperAmmo) {
            *(int16_t *)(t + 46) = 200;
        }
    } else {
        int32_t seen = ((int32_t *)t)[56];
        *(int16_t *)(t + 46) = *(uint16_t *)(*(uint8_t **)(t + 28) + 40);
        if (seen >= 0) {
            ((uint32_t *)t)[56] = seen | 0x80000000;
            ((int32_t *)t)[55] = gExeTick;
        }
    }
}

/* NPCDeactivate: Deactivates an NPC: removes it from movement, collision, radar and NPC lists, drops its weapon, stops its XA, frees its grenade and runs the deactivate callback. */
void NPCDeactivate(int32_t id)
{
    typedef struct SfNpcDeactInfo {
    uint32_t flags;
    uint32_t flags2;
} SfNpcDeactInfo;
    typedef struct SfNpcDeactGenerator {
    uint32_t active : 11;
    uint32_t rest : 21;
    uint8_t pad_04[12];
} SfNpcDeactGenerator;

    extern uint8_t **D_sGobjArray[] __asm__("gGobjArray");
    extern uint8_t *D_sObjectsInfo[] __asm__("gameObjectsInfo");
    extern SfNpcDeactGenerator *D_sGenerators[] __asm__("generatorInfo");
    extern uint8_t *D_sPlayer[] __asm__("gPlayerInfo");
    extern int32_t D_8011F6EC[];
    extern int16_t gNPCNightVisionStringsGobjID;
    extern uint8_t gNPCNightVisionStringsOn;
    extern int16_t NPCPopRemoveID;
    extern int16_t D_8011F8D8;
    extern int16_t aimID;
    extern uint8_t NPCNumActive;
    extern uint8_t npcDeathfallScreamFlag;
    extern void (*sDeactCb)(int16_t id) __asm__("mNPCDeactivateCallback");
    extern void NPCRadarRemove(int32_t id);
    extern void CASReset(int32_t id);
    extern int32_t NPCGetGeneratorIndex(int32_t id);
    extern void EGSDisplayHMDCache(uint8_t *model, int32_t mode);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void WeaponDrop(uint8_t *gobj, int32_t mode);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    extern void NPCSetLOSFirstSeen(uint8_t *gobj, int32_t seen);
    extern void NPCListDelete(uint8_t *gobj);
    extern void NPCPutFireOnNPCHide(int32_t id);
    extern void SysStopGobjXA(int32_t id);
    extern void TargetAcquire(uint8_t *player, int32_t mode);
    extern void npcFreeGrenade(uint8_t *gobj);
    uint8_t *gobj = D_sGobjArray[0][id];
    SfNpcDeactInfo *npc = *(SfNpcDeactInfo **)(gobj + 28);
    uint32_t flags;

    if (npc == 0 || !(npc->flags & 0x80)) {
        return;
    }
    if (gNPCNightVisionStringsGobjID != -1 && gNPCNightVisionStringsOn) {
        SysPostMessage(4, 5, id, gNPCNightVisionStringsGobjID, 0, 0, 0, 0);
    }
    if (NPCPopRemoveID == id) {
        NPCPopRemoveID = -1;
    }
    NPCRadarRemove(id);
    if ((npc->flags2 & 0x400) && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 388)) {
        SysPostMessage(17, 5, id, D_8011F6EC[0], 0, 0, 0, 0);
        CASReset(id);
    }
    if (npc->flags & 4) {
        *(int32_t *)(D_sObjectsInfo[0] + id * 76 + 44) = 0;
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
            D_sGenerators[0][NPCGetGeneratorIndex(id)].active++;
        }
    }
    EGSDisplayHMDCache(*(uint8_t **)(gobj + 8), 0);
    MovementRemoveGobj(gobj);
    WeaponDrop(gobj, 0);
    CobjRemoveBulletCollisionBoxGobj(gobj);
    if (npc->flags & 0x8000) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        npc->flags &= ~0x8000;
    }
    NPCSetLOSFirstSeen(gobj, 0);
    NPCListDelete(gobj);
    flags = npc->flags;
    npc->flags = flags & ~0x80;
    if (flags & 2) {
        NPCPutFireOnNPCHide(id);
    }
    if (!(npc->flags & 4) && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) == -1) {
        gobj[39] |= 2;
    }
    if (D_8011F8D8 == id) {
        D_8011F8D8 = -1;
    }
    if (npc->flags2 & 0x80000000) {
        SysStopGobjXA(id);
        npcDeathfallScreamFlag = 0;
        npc->flags2 &= 0x7FFFFFFF;
    }
    if (sDeactCb) {
        sDeactCb(id);
    }
    if (id == **(int16_t **)(D_sPlayer[0] + 20)) {
        TargetAcquire(D_sPlayer[0], 2);
    }
    npcFreeGrenade(gobj);
    if (id == aimID) {
        aimID = -1;
    }
    NPCNumActive--;
}

/* ParticleGrenadeLauncher: Allocates a grenade-launcher particle at the weapon tip and sets its normalised direction from the tip-to-target distance. */
uint8_t *ParticleGrenadeLauncher(int32_t id, int32_t *target)
{
    typedef struct { int32_t word[4]; } SfGrenadeDir;
    typedef struct { int32_t pos[4]; SfGrenadeDir dir; int16_t h32, h34, h36, h38, h40, h42; } SfGrenadeData;
    extern uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags, int32_t size);
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    SfGrenadeDir dir;
    int32_t tip[4];
    int32_t dist;
    int32_t steps;
    uint8_t *particle;
    SfGrenadeData *data;

    WeaponGetTip((uint8_t *)gGobjArray[id], tip);
    dir.word[0] = target[0] - tip[0];
    dir.word[1] = target[1] - tip[1];
    dir.word[2] = target[2] - tip[2];
    GTEMath_VectorNormal((const uint32_t *)&dir, (uint32_t *)&dir);
    EGSGeometry_GetFuzzyDistancePoint2Point(tip, target, &dist);
    steps = dist / 128;
    if (steps <= 0)
        steps = 1;
    dir.word[0] <<= 7;
    dir.word[1] <<= 7;
    dir.word[2] <<= 7;
    particle = ParticlePoolAllocate(1, 0, 76);
    if (particle != 0) {
        *(int32_t *)(particle + 8) = 0x2000000;
        *(int16_t *)(particle + 12) = target[0];
        *(int16_t *)(particle + 14) = target[1];
        *(int16_t *)(particle + 16) = target[2];
        *(int16_t *)(particle + 32) = -1;
        *(int32_t *)(particle + 52) = 6;
        *(int32_t *)(particle + 56) = 5;
        *(int16_t *)(particle + 34) = id;
        particle[47] = steps;
        *(int16_t *)(particle + 40) = 2;
        data = *(SfGrenadeData **)particle;
        data->pos[0] = tip[0] << 12;
        data->pos[1] = tip[1] << 12;
        data->pos[2] = tip[2] << 12;
        data->dir = dir;
        data->h38 = 1;
        *(int16_t *)(particle + 36) = dist >> 5;
        data->h36 = 0;
        data->h42 = 2048 / steps;
    }
    return particle;
}

/* NPCViewConeCheck: Checks whether a target is within the NPC visibility distance and view cone, and records player sightings. */
int32_t NPCViewConeCheck(uint8_t *obj, int32_t id)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVcVec;
    typedef struct { int32_t vx, vy, vz, flag; } SfVcLos;
    typedef struct { uint8_t pad_00[4]; uint32_t flags; int32_t *seen; uint32_t w12; } SfVcNpc;
    typedef struct { uint8_t pad_00[12]; int16_t *frame; uint8_t pad_10[8]; int16_t **frames; } SfVcAnim;
    extern int32_t npcVisibilityDistance;
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Info_l[] __asm__("gPlayer2Info");
    extern uint8_t gMultiPlayerFlag_l[] __asm__("gMultiPlayerFlag");
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    extern SfVcVec pcPos_l[] __asm__("pcPos");
    extern SfVcVec npcPos_l[] __asm__("npcPos");
    extern SfVcLos mLosOverride_l[] __asm__("mLosOverride");
    extern int32_t NPCGetVisibilityDistance(int32_t awareness);
    extern void GTEMath_VectorNormal_l(SfVcVec *in, SfVcVec *out) __asm__("GTEMath_VectorNormal");
    extern int32_t TargetViewConeCheck_l(int32_t id, SfVcVec *origin, SfVcVec *dir, int32_t range, int32_t cone, SfVcVec *eye) __asm__("TargetViewConeCheck");
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
#define SF_VC_PLAYER(i) ((i) == *(int16_t *)(gPlayerInfo_l[0] + 2) || (gMultiPlayerFlag_l[0] && (i) == *(int16_t *)(gPlayer2Info_l[0] + 2)))
#define SF_VC_TARGET (**(int16_t **)(obj + 20))
#define SF_VC_DIST (*(int16_t *)((uint8_t *)npc + 14))
    int32_t seen = 0;
    SfVcVec *eye = pcPos_l;
    SfVcNpc *npc = *(SfVcNpc **)(obj + 28);
    int32_t aw;
    int32_t range;
    int32_t cone;
    uint32_t p;
    int32_t bit;
    int32_t mask;
    int32_t idx;
    int32_t s;
    int32_t *m;
    int16_t *f;
    int16_t *g;
    SfVcVec dir;
    SfVcVec tpos;

    if (SF_VC_DIST < npcVisibilityDistance - 160 || !SF_VC_PLAYER(id)) {
        aw = npc->w12 >> 4;
        aw &= 3;
        if (id != SF_VC_TARGET)
            aw = 0;
        range = NPCGetVisibilityDistance(aw);
        if (aw == 0) {
            cone = 682;
            if (id >= 0 && SF_VC_PLAYER(id)) {
                p = *(uint32_t *)(obj + 16);
                bit = 1;
                mask = 1;
                if (p & 3) {
                    bit = (p & 3) * 8 + 1;
                    p &= ~3;
                }
                idx = bit >> 5;
                s = bit & 31;
                if ((((int32_t *)p)[idx] & (mask << s)) && SF_VC_DIST < 320)
                    cone = 1934;
            }
            if (id != SF_VC_TARGET) {
                cone >>= 1;
                range >>= 1;
            }
        } else {
            cone = 1934;
        }
        if (aw == 2) {
            if (id >= 0 && !SF_VC_PLAYER(id)) {
            m = *(int32_t **)(*(uint8_t **)(gGobjArray_l[0][id] + 8) + 12);
            tpos.vx = m[5];
            tpos.vy = m[6];
            tpos.vz = m[7];
            eye = &tpos;
            tpos.vy = -tpos.vy;
            dir.vx = tpos.vx - npcPos_l[0].vx;
            dir.vy = tpos.vy - npcPos_l[0].vy;
            dir.vz = tpos.vz - npcPos_l[0].vz;
            GTEMath_VectorNormal_l(&dir, &dir);
            } else if (SF_VC_PLAYER(id) && (npc->flags & 0x1000)) {
            dir.vx = (*(SfVcNpc **)(obj + 28))->seen[0] - npcPos_l[0].vx;
            dir.vy = (*(SfVcNpc **)(obj + 28))->seen[1] - npcPos_l[0].vy;
            dir.vz = (*(SfVcNpc **)(obj + 28))->seen[2] - npcPos_l[0].vz;
            GTEMath_VectorNormal_l(&dir, &dir);
            } else {
                goto neg;
            }
        } else if (npc->flags & 0x80000) {
        neg:
            f = *(*(SfVcAnim **)(obj + 8))->frames;
            dir.vx = f[2];
            dir.vy = f[5];
            dir.vz = f[8];
            dir.vy = -dir.vy;
            dir.vx = -dir.vx;
            dir.vy = -dir.vy;
            dir.vz = -dir.vz;
        } else {
            g = (*(SfVcAnim **)(obj + 8))->frame;
            dir.vx = g[2];
            dir.vy = g[5];
            dir.vz = g[8];
            dir.vy = 0;
        }
        if (SF_VC_PLAYER(id) && mLosOverride_l[0].flag >= 0
            && (*(uint8_t **)(obj + 28) == 0 || (*(uint32_t *)(*(uint8_t **)(obj + 28) + 12) & 0x30) || mLosOverride_l[0].flag > 0)) {
            tpos.vx = mLosOverride_l[0].vx;
            tpos.vy = mLosOverride_l[0].vy;
            tpos.vz = mLosOverride_l[0].vz;
            eye = &tpos;
        }
        seen = TargetViewConeCheck_l(*(int16_t *)(obj + 2), npcPos_l, &dir, range, cone, eye);
    }
    if (seen)
        NPCRecordPlayerSighting(obj);
    return seen;
}

/* GameCameraSetMode: Sets the game camera mode: finds and handles a matching fixed camera, applies the mode parameters and updates the camera frame matrix. */
void GameCameraSetMode(uint8_t *ctx, int32_t idx, int32_t a2, int32_t a3, int32_t *pos, int16_t *mtx, uint8_t *cam, uint8_t flag, uint8_t a8)
{
    typedef struct { int32_t x, y, z; } SfVec;
    typedef struct { int16_t m[3][3]; int16_t pad; SfVec t; } SfMat;
    typedef struct { int32_t id; SfMat mat; } SfFixedCam;
    typedef struct { uint32_t flags; uint8_t pad[220]; } SfCamMode;
    typedef struct { int32_t mode; int32_t pad[3]; int32_t f16; int32_t f20; int32_t pad2[9]; } SfCamEnt;
    typedef struct {
        SfMat **frame;
        uint8_t pad4[216];
        int32_t f220, f224;
        uint8_t pad228[4];
        SfMat *cur;
        uint8_t pad236[36];
        SfMat mat;
        int32_t f304;
        uint8_t pad308[8];
        uint8_t state[48];
        SfCamMode modes[14];
        uint8_t pad3500[180];
        SfCamEnt ent[8];
    } SfCam;
    extern uint8_t iGameCameraHandleFixedCam(uint8_t *ctx, uint8_t *flag, int32_t idx, SfMat *mtx, uint8_t **cam);
    extern uint8_t iGameCameraSetModeParams(uint8_t *ctx, int32_t idx, int32_t a2, int32_t a3, SfMat *mtx, uint8_t a8);
    extern uint8_t SetOrClearState(uint8_t *state, int32_t kind, int32_t idx, uint8_t flag, int32_t *out);
    extern void EGSFrameSetMatrix(SfMat *dst, int32_t a1, SfMat *src);
    extern int iGameCameraSetMode(uint8_t *ctx, int32_t mode, uint8_t flag, uint8_t a8);
#define CTX ((SfCam *)ctx)
#define POS ((SfVec *)pos)
#define MTX ((SfMat *)mtx)
    SfVec vec;
    SfMat mat;
    int32_t out;
    uint32_t w;
    uint8_t b0;
    uint8_t b1;
    uint8_t ok;
    SfMat *src;
    SfMat *dst;

    w = CTX->modes[CTX->ent[idx].mode].flags;
    b0 = w & 1;
    b1 = (w >> 1) & 1;
    if (idx == 0 && !flag)
        return;
    if (b0 || b1) {
        if (b0) {
            if (flag && pos == 0) {
                src = *CTX->frame;
                vec.x = src->t.x;
                vec.y = src->t.y;
                vec.z = src->t.z;
                vec.y = -vec.y;
                pos = (int32_t *)&vec;
            }
            if (pos) {
                mat.t.x = POS->x;
                mat.t.y = POS->y;
                mat.t.z = POS->z;
                mtx = (int16_t *)&mat;
            }
        } else {
            if (flag && mtx == 0) {
                src = *CTX->frame;
                mat.m[0][0] = src->m[0][0];
                mat.m[0][1] = -src->m[0][1];
                mat.m[0][2] = src->m[0][2];
                mat.m[1][0] = -src->m[1][0];
                mat.m[1][1] = src->m[1][1];
                mat.m[1][2] = -src->m[1][2];
                mat.m[2][0] = src->m[2][0];
                mat.m[2][1] = -src->m[2][1];
                mat.m[2][2] = src->m[2][2];
                mat.t.x = src->t.x;
                mat.t.y = -src->t.y;
                mat.t.z = src->t.z;
                mtx = (int16_t *)&mat;
            }
        }
        if (!iGameCameraHandleFixedCam(ctx, &flag, idx, MTX, &cam))
            return;
        if (cam)
            mtx = (int16_t *)(cam + 4);
    }
    if (flag)
        ok = iGameCameraSetModeParams(ctx, idx, a2, a3, MTX, a8);
    else
        ok = 0;
    if (!SetOrClearState(CTX->state, 18, idx, flag, &out)) {
        if (!ok)
            return;
        if (out != idx)
            return;
    }
    if (!flag) {
        cam = iGameCameraFindFirstFixedCamWithMatchingCameraMode((const uint8_t *)ctx, out);
        mtx = 0;
        if (cam)
            mtx = (int16_t *)(cam + 4);
        iGameCameraSetModeParams(ctx, out, a2, a3, MTX, a8);
    }
    if (mtx) {
        dst = &CTX->mat;
        if (CTX->f304 == 0) {
            dst->m[0][0] = MTX->m[0][0];
            dst->m[0][1] = -MTX->m[0][1];
            dst->m[0][2] = MTX->m[0][2];
            dst->m[1][0] = -MTX->m[1][0];
            dst->m[1][1] = MTX->m[1][1];
            dst->m[1][2] = -MTX->m[1][2];
            dst->m[2][0] = MTX->m[2][0];
            dst->m[2][1] = -MTX->m[2][1];
            dst->m[2][2] = MTX->m[2][2];
            dst->t.x = MTX->t.x;
            dst->t.y = -MTX->t.y;
            dst->t.z = MTX->t.z;
        } else
            EGSFrameSetMatrix(dst, 0, MTX);
        CTX->cur = &CTX->mat;
    }
    CTX->f220 = CTX->ent[out].f16;
    CTX->f224 = CTX->ent[out].f20;
    iGameCameraSetMode(ctx, out, flag, a8);
#undef CTX
#undef POS
#undef MTX
}

/* InterfaceAddMarker: Adds an on-screen interface marker: reuses or picks a free marker slot, fills its type, target and text, and refreshes both interfaces. */
int32_t InterfaceAddMarker(uint8_t *iface, int32_t type, int32_t str, int32_t dur) {
    typedef struct { int32_t str; int32_t type; uint8_t lines[48]; } Mk;
    extern uint8_t gInterface[];
    extern int32_t D_8011F14C;
    extern int32_t TextIsStringShowing();
    extern int32_t TextReplaceString();
    extern void TextChangeStringDuration();
    extern int32_t TextAddMovableString();
    extern void iCreateLines();
    extern void iInterfaceUpdateMarkers();
#define MK ((Mk *)(gInterface + 0x220))
#define IF ((uint8_t **)gInterface)
    Mk *m;
    int32_t i;
    int32_t start;

    if (iface == 0) {
        iface = IF[0];
    }
    {
    int32_t k;
    for (k = 0; k < 6; k++) {
        Mk *p = &MK[k];
        if (type == p->type && EGSListFind(iface + 0x2E0, 0, (uint32_t)p) != 0) {
            if (TextIsStringShowing(p->str) != 0) {
                str = TextReplaceString(p->str, str);
                TextChangeStringDuration(str, dur);
                p->str = str;
                return str;
            }
        }
    }
    }
    str = TextAddMovableString(str, dur);
    if (str != -1) {
        start = D_8011F14C;
        m = &MK[start];
        while (m->type != 0) {
            if (TextIsStringShowing(m->str) == 0) {
                break;
            }
            if (++D_8011F14C >= 6) {
                D_8011F14C = 0;
            }
            m = &MK[D_8011F14C];
            if (D_8011F14C == start) {
                TextChangeStringDuration(m->str, 0);
                for (i = 0; i < 2; i++) {
                    if (IF[i] != 0) {
                        iInterfaceUpdateMarkers(IF[i]);
                    }
                }
                break;
            }
        }
        m->str = str;
        m->type = type;
        EGSListAdd((SfAddress *)(iface + 0x2E0), (uint32_t)m);
        iCreateLines(m->lines, 2, *(int32_t *)(iface + 0xC64), 0, 0);
        if (++D_8011F14C >= 6) {
            D_8011F14C = 0;
        }
    }
    return str;
#undef MK
#undef IF
}

/* LevelCheckObjectives: Evaluates the level objectives each frame: destroyed and interacted object counts, completion messages, checkpoints and failure. */
void LevelCheckObjectives(uint8_t *gobj, int32_t kind, int32_t destroyed) {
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
        uint8_t pad110[0x10];
        uint8_t checkpoint[2];
        uint8_t noFail[2];
        char *msg[2];
    } SfLvl;
    typedef struct {
        uint8_t pad00[0x14];
        uint32_t active;
        uint8_t pad18[0xE8];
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
    typedef struct { uint8_t pad[0x4A]; int16_t type; } SfGoi;
    typedef struct { uint8_t pad[12]; uint8_t state; } SfPs;
    typedef struct { uint8_t pad[16]; SfPs *state; uint8_t pad2[4]; uint8_t *health; } SfPg;
    extern SfLvl mLevelObjectives;
    extern SfObj *gObjectives;
    extern char D_80127BA0[];
    extern uint8_t gMissionFailed[];
    extern SfPg *gPlayerInfo[];
    extern void StringObjectiveObjectsRemaining();
    extern void StringInteractObjectsRemaining();
    extern void LevelCheckpointMsg();
    extern void SaveCreateContinue();
    extern void LevelObjectiveFail();
#define L mLevelObjectives
    int32_t i;
    int32_t obj;
    int32_t gtype;
    int32_t n;

    gtype = ((SfGoi *)gameObjectsInfo)[*(int16_t *)(gobj + 2)].type;
    n = L.numInteract;
    for (i = 0; i < n; i++) {
        obj = L.interactObj[i];
        if (L.type[obj] == kind && (L.gobjType[obj] == gtype || L.gobjType[obj] == -1)
            && L.destroyed[obj] == (uint8_t)destroyed) {
            L.count[i]++;
            if (L.msg[i][0] != '.' || L.msg[i][1] != 0) {
                StringObjectiveObjectsRemaining(gObjectives->buf[i], gObjectives->a124[i], gObjectives->a12C[i],
                    gObjectives->a134[i], gObjectives->a108[i], gObjectives->a100[i]);
            }
            if (L.count[i] < L.total[i]) {
                if (L.msg[i][0] != '.' || L.msg[i][1] != 0) {
                    StringInteractObjectsRemaining(D_80127BA0, gObjectives->a13C[i], gObjectives->a144[i],
                        gObjectives->a100[i] - gObjectives->a108[i]);
                }
                if (L.checkpoint[i] && !L.noFail[i] && gObjectives && (gObjectives->active & (1 << obj))
                    && !gMissionFailed[0] && *(int16_t *)(gPlayerInfo[0]->health + 8) > 0
                    && gPlayerInfo[0]->state->state != 6) {
                    LevelCheckpointMsg();
                    SaveCreateContinue();
                }
            } else if (!L.noFail[i] && gObjectives && (gObjectives->active & (1 << obj))) {
                LevelObjectiveFail((int16_t)obj);
            }
            return;
        }
    }
    n = L.numObjectives;
    for (obj = 0; obj < n; obj++) {
        if (L.type[obj] == kind && (L.gobjType[obj] == gtype || L.gobjType[obj] == -1)
            && L.destroyed[obj] == (uint8_t)destroyed && gObjectives && (gObjectives->active & (1 << obj))) {
            LevelObjectiveFail((int16_t)obj);
            return;
        }
    }
#undef L
}

/* ParticleSparkShower: Emits a spark shower burst with a fading point-source light at the impact position. */
uint8_t *ParticleSparkShower(uint8_t *gobj, int32_t mask, int32_t color) {
    typedef struct { int32_t w[4]; } SfDir;
    typedef struct { int32_t on; uint8_t pad04[0x28]; SfFrame *frame; } SfPtSrc;
    extern SfDir D_8010A850;
    extern int16_t gSysInfo[];
    extern int16_t gTaserGobjID[];
    extern int32_t particleInitFlag;
    extern int32_t D_80133374[];
    extern int32_t mPointSrcLights[];
    extern SfPtSrc D_80133350;
    extern int32_t ParticleFindFloor();
    extern void ParticleInitEmitterMask();
    extern void ParticleInitEmitterPoint();
    extern void ParticleInitLifeColorFade();
    extern void ParticleInitDirection();
    extern uint8_t *ParticleStart();
    SfDir dir;
    int32_t n;
    int32_t floor;
    uint8_t *p;

    dir = D_8010A850;
    n = (rand() & 7) + 1;
    if (gSysInfo[0] == 15 || gSysInfo[0] == 16 || gSysInfo[0] == 17) {
        floor = ParticleFindFloor(*(int32_t *)(gobj + 4) - 320);
    } else {
        floor = ParticleFindFloor(*(int32_t *)(gobj + 4));
    }
    if (mask != 0) {
        ParticleInitEmitterMask(gobj, mask);
    } else {
        ParticleInitEmitterPoint(gobj);
    }
    ParticleInitLifeColorFade((rand() & 7) + 6, color);
    particleInitFlag = 0x850;
    ParticleInitDirection(&dir, ((rand() & 3) << 15) | 0x7FFF, 0);
    p = ParticleStart(n, 7, 1);
    if (gTaserGobjID[0] < 0) {
        EGSFrameSetPosition(D_80133350.frame, 0, (const uint32_t *)gobj);
        if (D_80133350.on == 0 || D_80133374[0] < n * 32) {
            D_80133374[0] = n * 32;
            EGSDisplayPointSourceParams((uint8_t *)&D_80133350, 500, (((n * 32) << 16) + ((n * 16) << 8)) + (n * 16));
            if (D_80133350.on == 0) {
                EGSDisplayPointSourceOn((uint32_t *)&D_80133350);
                mPointSrcLights[0] = 1;
            }
        }
    }
    if (p != 0) {
        p[0x2E] = 20;
        *(int16_t *)(p + 0x26) = floor;
    }
    return p;
}

/* SysPlayXA: Starts an XA stream (cut-scene or multiplayer trash talk) when the stream is free or at higher priority, otherwise queues it, and sets up subtitles and the XA callback. */
void SysPlayXA(int32_t id, uint8_t *gobj, int32_t priority, int32_t unused, int32_t volume) {
    typedef struct {
        int32_t state;
        int16_t a;
        int16_t b;
        int16_t id;
        int16_t pad;
        uint8_t c;
        uint8_t d;
        uint8_t pad2[2];
    } SfSndCB;
    extern SfSndCB mSndCallbackInfo[];
    extern uint8_t gMultiPlayerFlag_far[] __asm__("gMultiPlayerFlag");
    extern uint8_t *gPlayerInfo[];
    extern int32_t gSystemState_far[] __asm__("gSystemState");
    extern int32_t mXAScenes;
    extern int32_t mXATrash;
    extern uint32_t D_8011F91C;
    extern uint32_t D_8011F914;
    extern int32_t StreamLock();
    extern int32_t snd_PlayingXA();
    extern void SysStopXA();
    extern void iSndCalcVolPan();
    extern void CdReadyCallback();
    extern int32_t snd_PlayXAStream();
    extern uint32_t snd_GetXAPos();
    extern void SubtitleXAStart();
    extern void iSndXACB();
    extern void SysPostMessage();
    SfSndCB *cb = mSndCallbackInfo;
    int16_t vol;
    int16_t pan;
    int32_t file;

    if (!gMultiPlayerFlag_far[0] && *(int16_t *)(*(uint8_t **)(gPlayerInfo[0] + 24) + 8) <= 0)
        return;
    if (gobj != 0 && gobj[38] == 2 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0
        && *(int32_t *)(*(uint8_t **)(gobj + 28) + 4) >= 0)
        return;
    if ((uint8_t)StreamLock() || (snd_PlayingXA() && cb->c != 1 && priority == 1)) {
        if (snd_PlayingXA())
            SysStopXA();
        cb->d = volume;
        iSndCalcVolPan(4, -1, gobj, 0, &vol, &pan);
        if (gMultiPlayerFlag_far[0])
            file = mXATrash;
        else
            file = mXAScenes;
        CdReadyCallback(0);
        if (snd_PlayXAStream(file, id, vol, pan, 2, 1, 0, 100) != 0)
            return;
        cb->state = -1;
        cb->id = id;
        cb->a = -1;
        cb->c = priority;
        cb->d = volume;
        D_8011F91C = snd_GetXAPos();
        D_8011F914 = 0;
        if (vol >= 21)
            SubtitleXAStart(id);
        if (gobj != 0)
            cb->b = *(int16_t *)(gobj + 2);
        else
            cb->b = -1;
        if (mSndCallbackInfo[1].state == -4) {
            int16_t a;
            int16_t b;

            mSndCallbackInfo[1].state = -1;
            a = mSndCallbackInfo[1].a;
            b = mSndCallbackInfo[1].b;
            mSndCallbackInfo[1].id = -1;
            mSndCallbackInfo[1].a = -1;
            mSndCallbackInfo[1].b = -1;
            mSndCallbackInfo[1].c = 0xFF;
            mSndCallbackInfo[1].d = 0x50;
            cb->a = a;
            cb->b = b;
        }
        if (mSndCallbackInfo[2].state == -2) {
            mSndCallbackInfo[2].state = -1;
            mSndCallbackInfo[2].id = -1;
            mSndCallbackInfo[2].a = -1;
            mSndCallbackInfo[2].b = -1;
            mSndCallbackInfo[2].c = 0xFF;
            mSndCallbackInfo[2].d = 0x50;
        }
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 5, 0xE0C00000);
    } else {
        if (priority == 0)
            return;
        if (gSystemState_far[0] != 7) {
            mSndCallbackInfo[2].state = -2;
            mSndCallbackInfo[2].id = id;
            mSndCallbackInfo[2].a = -1;
            mSndCallbackInfo[2].c = priority;
            mSndCallbackInfo[2].d = volume;
            mSndCallbackInfo[2].b = gobj != 0 ? *(int16_t *)(gobj + 2) : -1;
            EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 5, 0xE0C00000);
        } else {
            SysStopXA();
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (id & 0xFFFF) | 0x50000, 0, 0, 0);
        }
    }
}
