#include "sf/recovered.h"

/* Bulk-sweep round 1: SF3 bodies whose normalized instruction shape matches an
 * unrecovered SF2 routine, rebuilt at the SF2 address with SF2 relocations, plus
 * one m2c draft that compiled exactly. */

/* SF3 GUESSED name (no SF2 SYPHON.MAP entry): a second copy of
 * AnimFaceCalculateUnitNormal in the EGSAnim block with the operands of
 * OuterProduct0 swapped. */
void EGSAnimFaceCalculateUnitNormal(uint8_t *face)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
    extern void LOSVectorNormal(int32_t *in, int32_t *out);
    int32_t a[4];
    int32_t b[4];
    int32_t n[4];
    int16_t *normal = *(int16_t **)(face + 8);
    a[0] = (*(int16_t **)(face + 0x20))[0] - (*(int16_t **)(face + 0x1C))[0];
    a[1] = (*(int16_t **)(face + 0x20))[1] - (*(int16_t **)(face + 0x1C))[1];
    a[2] = (*(int16_t **)(face + 0x20))[2] - (*(int16_t **)(face + 0x1C))[2];
    b[0] = (*(int16_t **)(face + 0x18))[0] - (*(int16_t **)(face + 0x1C))[0];
    b[1] = (*(int16_t **)(face + 0x18))[1] - (*(int16_t **)(face + 0x1C))[1];
    b[2] = (*(int16_t **)(face + 0x18))[2] - (*(int16_t **)(face + 0x1C))[2];
    OuterProduct0(b, a, n);
    LOSVectorNormal(n, n);
    normal[0] = n[0];
    normal[1] = n[1];
    normal[2] = n[2];
}

/* SYPHON.MAP 0x80022D44 (324 bytes); retail +0x5C8 like
 * EGSMath_VectorGetModulusAndNormalize. Re-orthonormalises an int16 3x3
 * rotation matrix about its Y column. */
int32_t EGSMath_RotationMatrixOrthonormalizeYXZ(int16_t *m, int16_t *out)
{
    extern void OuterProduct12(int32_t *a, int32_t *b, int32_t *r);
    int32_t c0[4];
    int32_t c1[4];
    int32_t c2[4];

    c0[0] = m[0];
    c0[1] = m[3];
    c0[2] = m[6];
    c1[0] = m[1];
    c1[1] = m[4];
    c1[2] = m[7];
    c2[0] = m[2];
    c2[1] = m[5];
    c2[2] = m[8];
    GTEMath_VectorNormal((uint32_t *)c1, (uint32_t *)c1);
    OuterProduct12(c0, c1, c2);
    GTEMath_VectorNormal((uint32_t *)c2, (uint32_t *)c2);
    OuterProduct12(c1, c2, c0);
    out[0] = c0[0];
    out[3] = c0[1];
    out[6] = c0[2];
    out[1] = c1[0];
    out[4] = c1[1];
    out[7] = c1[2];
    out[2] = c2[0];
    out[5] = c2[1];
    out[8] = c2[2];
#ifdef SF_PS1_MATCHING
    /* Retail finishes writing the matrix before clearing the return register. */
    __asm__("" ::: "memory", "$2");
#endif
    return 0;
}

/* SYPHON.MAP 0x80055000, 0xC0 after _LOSPointAlongDirection as in retail.
 * Rotates the unit Z vector by YXZ angles, scales it by the distance and runs
 * _LOSPoint2Point from the start point to the resulting end point. */
int32_t _LOSPointAlongAngleDirectionYXZ(void *los_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfLosVec;
    typedef struct {
        int32_t *from;
        int32_t *to;
        void *source;
        int32_t target;
        int32_t *direction;
        void *angles;
        int32_t distance;
    } LOSInfo;
    extern const SfLosVec sf_los_unit_z_8010A460;
    extern int32_t EGSGeometry_VectorRotateYXZ(void *v, void *angles, void *out);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t _LOSPoint2Point(LOSInfo *los);
#define los ((LOSInfo *)los_arg)
    int32_t end[4];
    SfLosVec dir = sf_los_unit_z_8010A460;
    int32_t *p = &dir.vx;

    EGSGeometry_VectorRotateYXZ(&dir, los->angles, &dir);
    p[0] = EGSMathFIXMul(dir.vx, los->distance);
    p[1] = EGSMathFIXMul(dir.vy, los->distance);
    p[2] = EGSMathFIXMul(dir.vz, los->distance);
    end[0] = los->from[0] + dir.vx;
    end[1] = los->from[1] + dir.vy;
    end[2] = los->from[2] + dir.vz;
    los->to = end;
    los->target = -1;
    return (uint8_t)_LOSPoint2Point(los);
#undef los
}

/* Authored name: an 8-byte stub returning zero (same shape as ssXAIsDone). */
uint32_t sf_return_zero_8005E98C(void)
{
    return 0;
}

/* Authored name (no SYPHON.MAP entry): on hard difficulty before level 0x15,
 * shows string-table message 0 for 0x50 frames. No static caller was found. */
void sf_hard_difficulty_notice_80038C50(void)
{
    extern uint8_t gDifficultyHard;
    extern int32_t gStringTable[];
    extern int16_t gSysInfo;
    extern int32_t InterfaceMessage(int32_t a, int32_t message, int32_t b);
    if ((gDifficultyHard != 0) && (gSysInfo < 0x15)) {
        InterfaceMessage(0, gStringTable[0], 0x50);
    }
}

/* Authored name; no SYPHON.MAP entry (the prototype has SniperModeHasScope
 * directly before iTargetProbDistance). True unless the owner's mode word at
 * +0x204 of its info block is 2 or 3. */
int32_t sf_sniper_mode_outside_2_3_8004ABC4(uint8_t *owner)
{
    return (uint32_t)(*(int32_t *)(*(uint8_t **)(owner + 0x20) + 0x204) - 2) >= 2U;
}

/* SYPHON.MAP EdgeGobjUpdateAfterDisplay: 0x800b7498, after
 * iFriendlyGobjHandleEdges12 and before EdgeGobjUpdateBeforeCollision as in
 * retail (prototype 772 bytes, retail 780). Releases the 18 edge slots' bits in
 * the owner's mask at +0x154, then re-extracts edges from the near faces. */
void EdgeGobjUpdateAfterDisplay(uint8_t *gobj)
{
#define EDGE_RELEASE(base, off) \
    { \
        int32_t id = *(int32_t *)((base) + (off)); \
        if (id != -1) { \
            uint8_t *owner = *(uint8_t **)(gobj + 0xC); \
            *(int32_t *)(owner + 0x154) = *(int32_t *)(owner + 0x154) & ~(1 << id); \
        } \
    }
    uint8_t *work = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0x108);
    int32_t first = *(int32_t *)(work + 0x30F4);
    uint8_t *edges = work + 0x30F4;

    *(int8_t *)(work + 0x37E4) = 0;
    *(int32_t *)(work + 0x45E4) = 0;
    if (first != -1) {
        uint8_t *owner = *(uint8_t **)(gobj + 0xC);
        *(int32_t *)(owner + 0x154) = *(int32_t *)(owner + 0x154) & ~(1 << first);
    }
    EDGE_RELEASE(work, 0x30FC)
    EDGE_RELEASE(work, 0x30F8)
    EDGE_RELEASE(work, 0x321C)
    EDGE_RELEASE(work, 0x3224)
    EDGE_RELEASE(work, 0x3220)
    EDGE_RELEASE(work, 0x3344)
    EDGE_RELEASE(work, 0x334C)
    EDGE_RELEASE(work, 0x3348)
    EDGE_RELEASE(work, 0x346C)
    EDGE_RELEASE(edges, 0x380)
    EDGE_RELEASE(edges, 0x37C)
    EDGE_RELEASE(edges, 0x4A0)
    EDGE_RELEASE(edges, 0x4A8)
    EDGE_RELEASE(edges, 0x4A4)
    EDGE_RELEASE(edges, 0x5C8)
    EDGE_RELEASE(edges, 0x5D0)
    EDGE_RELEASE(edges, 0x5CC)
#undef EDGE_RELEASE
    iEdgeGobjExtractEdgesFromNearFaces(gobj, edges);
}
/* EGSDisplayFogSort: SF3 guessed name. Retail-only (no prototype map entry), between
 * iEGSDisplaySortScreenIRLight and FogFlashlightOff. Runs the fog sort pass for both passes
 * and formats a debug string when enabled. Ported from the SF3 decomp; gate PASS. */
void EGSDisplayFogSort(void)
{
    extern uint8_t gCameraArray[];
    extern int32_t gFogDebugEnable;
    extern char gFogDebugText[8];
    extern char gFogDebugFormat[8];
    extern void iEGSDisplayFogSortPass(int pass, uint8_t *camera);
    extern int sprintf(char *, const char *, ...);

    iEGSDisplayFogSortPass(1, gCameraArray);
    if (!(*(uint16_t *)(gCameraArray + 6) & 0x10)) {
        iEGSDisplayFogSortPass(0, gCameraArray);
    }
    if (gFogDebugEnable) {
        sprintf(gFogDebugText, gFogDebugFormat);
    }
}

/* EGSDisplayGMDFindAndApply: SF3 guessed name, between EGSAnimHMDLinkModel and
 * EGSDisplayTMDSetupGTE (no prototype map entry). Looks the entry up and applies it; returns 1
 * when the apply step succeeded. Ported from the SF3 decomp; gate PASS. */
int EGSDisplayGMDFindAndApply(void *a, void *b, uint8_t c)
{
    extern uint8_t iEGSDisplayGMDFind(void *a, void *b, uint8_t c, uint8_t *out);
    extern uint8_t iEGSDisplayGMDApply(void *a, void *b, uint8_t c, uint8_t v);

    uint8_t v;
    int result = 0;

    if (iEGSDisplayGMDFind(a, b, c, &v))
        result = iEGSDisplayGMDApply(a, b, c, v) != 0;
    return result;
}

/* LevelCheckpointMsg: SF3 linker-symbol name, retail-only between LevelObjectivesIncomplete and
 * LevelObjectiveComplete. Centres the checkpoint message. Ported from the SF3 decomp; gate PASS. */
void LevelCheckpointMsg(void)
{
    extern char *gLevelCheckpointText[];
    extern int strlen(const char *);
    extern void LevelMissionCenterMsg(char *text, int width, int flag);

    char **text = gLevelCheckpointText;
    LevelMissionCenterMsg(*text, strlen(*text) * 2 + 24, 1);
}

/* iMovementGobjUpdateVelocity: SYPHON.MAP name (prototype 0x80065A04; anchor delta 0x288C as
 * MovementGobjUpdateVelocity). Integrates nonzero linear/angular velocity into the position,
 * publishes both and clears the velocity. The zero vector is the shared .rodata constant at
 * 0x8010A7BC. Ported from the SF3 decomp; gate PASS. */
void iMovementGobjUpdateVelocity(uint8_t *gobj, uint8_t lin, uint8_t ang)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfUvVec;
    typedef struct { SfUvVec pos; SfUvVec vel; } SfUvState;

    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfUvState s;
    extern const SfUvVec D_8010A7BC;
    SfUvVec zero = D_8010A7BC;

    if (lin) {
        s = *(SfUvState *)(mi + 96);
        if (s.vel.vx != 0 || s.vel.vy != 0 || s.vel.vz != 0) {
            s.pos.vx += s.vel.vx;
            s.pos.vy += s.vel.vy;
            s.pos.vz += s.vel.vz;
            *(SfUvVec *)(mi + 96) = s.pos;
        }
        *(SfUvVec *)(mi + 32) = s.pos;
        *(SfUvVec *)(mi + 48) = s.vel;
        *(SfUvVec *)(mi + 112) = zero;
    }
    if (ang) {
        s = *(SfUvState *)(mi + 224);
        if (s.vel.vx != 0 || s.vel.vy != 0 || s.vel.vz != 0) {
            s.pos.vx += s.vel.vx;
            s.pos.vy += s.vel.vy;
            s.pos.vz += s.vel.vz;
            *(SfUvVec *)(mi + 224) = s.pos;
        }
        *(SfUvVec *)(mi + 160) = s.pos;
        *(SfUvVec *)(mi + 176) = s.vel;
        *(SfUvVec *)(mi + 240) = zero;
    }
}

/* ParticleFireWaveDeath: SYPHON.MAP name (prototype 0x8006E7D4; anchor delta 0x3060 as
 * ParticleHitWall and ParticleFuse). Places three floor fire bursts across the camera view with
 * rising flashes between them, then flashes the display. Ported from the SF3 decomp; gate PASS. */
void ParticleFireWaveDeath(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFwVec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfFwMatrix;

    extern SfFwMatrix **camera;
    extern uint8_t particleFireWaveFlag;
    extern int16_t particleFloorY;
    extern int32_t particleInitFlag;
    extern void ParticleInitEmitterPoint(SfFwVec *point);
    extern void ParticleInitDirection(SfFwVec *dir, int32_t a, int32_t b);
    extern uint8_t *ParticleInitEffectTexture(int32_t type, int32_t color, int32_t flags);
    extern void EGSDisplaySetFlashTime(int32_t time);
    SfFwVec pos;
    SfFwVec dir;
    SfFwVec step;
    SfFwVec tmp;
    int32_t i;
    uint8_t *p;
    SfFwMatrix *m;
    SfFwMatrix *r;

    m = *camera;
    pos.vx = m->t[0];
    pos.vy = m->t[1];
    pos.vz = m->t[2];
    pos.vy = -pos.vy;
    r = *camera;
    particleFireWaveFlag = 1;
    dir.vx = r->m[0][2];
    dir.vy = r->m[1][2];
    dir.vz = r->m[2][2];
    dir.vy = -dir.vy;
    pos.vx += (dir.vx >> 2) - (dir.vx >> 3);
    pos.vy = particleFloorY;
    step.vz = dir.vx >> 4;
    dir.vx = -dir.vx >> 7;
    dir.vy = 0x14000;
    pos.vz += (dir.vz >> 2) - (dir.vz >> 3);
    step.vx = -(dir.vz >> 4);
    pos.vx -= step.vx;
    pos.vz -= step.vz;
    dir.vz = -dir.vz >> 7;
    for (i = 0; i < 3; i++) {
        if (i != 0) {
            tmp.vx = pos.vx - (step.vx >> 1);
            tmp.vz = pos.vz - (step.vz >> 1);
            tmp.vy = pos.vy + 160;
            ParticleInitEmitterPoint(&tmp);
            tmp.vx = 0;
            tmp.vz = 0;
            tmp.vy = 0x14000;
            ParticleInitDirection(&tmp, 0, 0);
            ParticleInitLifeColorNoInfrared(16, 0xFFFFFF);
            particleInitFlag = 0;
            p = ParticleInitEffectTexture(9, 0xFFFF, -1);
            if (p != 0) {
                *(int8_t *)(p + 46) = -30;
                *(int16_t *)(p + 24) = 0;
                *(int16_t *)(p + 26) = 0;
                *(int16_t *)(p + 28) = 0;
                *(uint32_t *)(p + 4) = 0x800000FF;
                *(uint32_t *)(p + 8) |= 0x1000;
            }
        }
        ParticleInitEmitterPoint(&pos);
        ParticleInitDirection(&dir, 0, 0);
        ParticleInitLifeColorNoInfrared(16, 0x808080);
        particleInitFlag = 0;
        p = ParticleInitEffectTexture(8, 0x2000, -1);
        if (p != 0) {
            *(int8_t *)(p + 46) = -127;
            *(uint32_t *)(p + 4) = 0x8000FF00;
            *(int16_t *)(p + 24) = 0;
            *(int16_t *)(p + 26) = 0;
            *(int16_t *)(p + 28) = 0;
            *(uint32_t *)(p + 8) &= ~0x10;
        }
        pos.vx += step.vx;
        pos.vz += step.vz;
    }
    EGSDisplaySetFlashTime(100);
}

/* HotboxInit: SYPHON.MAP name (prototype 0x8009FA6C; anchor delta 0x5114 as
 * FlushStreamRequests). Starts NPC hotbox generators for flagged type-1 boxes and relocates type-2
 * box data offsets. Ported from the SF3 decomp; gate PASS. */
void HotboxInit(int32_t sector)
{
    typedef struct SfHotboxRotBox {
        uint8_t type_00;
        uint8_t pad_01[67];
        int32_t data_44;
    } SfHotboxRotBox;
    extern void EGSDisplayGetSectorRotBoxList(int32_t sector, uint32_t *count, SfHotboxRotBox **list);
    extern void NPCInitHotBoxGenerator(int32_t id);

    uint32_t count;
    SfHotboxRotBox *list;
    uint32_t i;

    EGSDisplayGetSectorRotBoxList(sector, &count, &list);
    for (i = 0; i < count; i++) {
        SfHotboxRotBox *box = &list[i];
        int32_t type = box->type_00;

        if (type == 1 && (box->data_44 & 0x80000000))
            NPCInitHotBoxGenerator(box->data_44 & 0x7FFFFFFF);
        if (type == 2 && !(box->data_44 & 0x80000000))
            box->data_44 = (int32_t)((uint8_t *)box + (box->data_44 + 68));
    }
}

/* LevelTimerEndCallback: SYPHON.MAP name (prototype 0x8002DA24; anchor delta 0x2D0 as its
 * neighbours). When the level timer expires with the player alive, fails the timed objective and
 * applies the level's timer death. Registered by address (lui/addiu at 0x800B29EC). Ported from the
 * SF3 decomp. */
void LevelTimerEndCallback(void)
{
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *gLevData2;
    extern void LevelMissionFailed(int16_t objective, int32_t a, int32_t b);
    extern void DamageGOBJDestroy(uint8_t *target, uint8_t *source, int16_t cause);
    uint8_t *player = gPlayerInfo[0];
    uint8_t *healthState = *(uint8_t **)(player + 24);

    if (*(int16_t *)(healthState + 8) > 0) {
        {
            int16_t objective = gLevData2[45];

            if ((uint8_t)objective != 0xff)
                LevelMissionFailed(objective, -1, 0);
        }
        if (gLevData2[18])
            DamageGOBJDestroy(player, player, gLevData2[18]);
    }
}

/* PlayerResetWeaponMode: SF3 guessed name, retail-only after PlayerGetJoystickFromGameCamera.
 * Outside multiplayer, takes player 0's object out of the paused mode. Referenced by address
 * (lui/addiu at 0x8006A38C). Ported from the SF3 decomp. */
void PlayerResetWeaponMode(void)
{
    typedef struct { SfAddress gobj; } SfPlayerInfoHead;
    extern SfPlayerInfoHead gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;

    if (!gMultiPlayerFlag) {
        sf2_pause_object_mode(gPlayerInfo[0].gobj, 0);
    }
}
