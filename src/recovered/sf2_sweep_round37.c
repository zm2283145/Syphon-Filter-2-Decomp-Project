#include "sf/recovered.h"

/* Bulk sweep round 37: nineteen MAIN routines with SYPHON.MAP names: fourteen ports of matched SF3
 * (Syphon Filter 3) source re-targeted to SF2 (structure offsets, globals and callee names checked
 * against SF2 retail), plus five routines written fresh from the SF2 disassembly: NPCPointIQ,
 * CAMERAObjDispatch, GTELOSLoop (using the matched SF1 routine as a skeleton), ParticleStart and
 * NPCPutFireOnNPCMove.
 * Each is compiled with gcc-2.7.2-psx and checked against its SF2 retail
 * address and SHA-256; the manifest records any assembler flags. File-scope types, macros and
 * asm-label aliases carry per-routine prefixes so the bodies share one translation unit; each
 * routine's macros are #undef'd after its body. */

/* ===== iGameCameraCut (SF2 0x800344AC) ===== */
/* SF3 MAIN 0x80034FCC (1324 bytes). iGameCameraCut: SF2 prototype SYPHON.MAP name (SF2 0x800340B8).
 * Snaps every camera move channel to its target and rebuilds the target offsets, base position and look-at
 * point. Fresh C from the SF3 disassembly; callees bound by address. Ported to SF2; rebuilds byte-exact against SF2 retail. */
extern void iGameCameraUpdateTargetOffsetAngle(uint8_t *cam); extern void iGameCameraUpdateTargetCircleAngle(uint8_t *cam); extern void iGameCameraUpdateTargetOffset(uint8_t *cam); extern void iGameCameraCalculateWorldRelativeOffset(uint8_t *cam); extern void iGameCameraUpdateTargetBasePosition(uint8_t *cam); extern void iGameCameraUpdateTargetLookAtPoint(uint8_t *cam); void iGameCameraCut(uint8_t *cam)
{
    typedef struct {
        SfCameraMoveChannel channel[9];
    } Info;
    SfOffset4 worldOffset, circle, offset, offsetAngle, lookAt;
    SfOffset4 mask;
    int32_t angle, distance;
    /* authored helper name: the channel target is copied through an inline getter that
     * always copies four words for vector channels, even into scalar destinations. */
    inline void iGetTarget(SfCameraMoveChannel *t, SfOffset4 *p)
    {
        if (t->word_04 == 0) {
            p->word[0] = ((SfOffset4 *)t->unknown_3c)->word[0];
        } else {
            *p = *(SfOffset4 *)t->unknown_3c;
        }
    }
    inline void iReset(uint8_t *c, int k)
    {
        SfCameraMoveChannel *t = &(*(Info **)(c + 0xA4))->channel[k];
        CameraSetMoveValue(&t->value_0c, 0, t->word_04, (SfCameraMoveScratch *)(c + 0xA8));
        t->state_1c.word[0] = 0;
        t->state_1c.word[1] = 0;
        t->state_1c.word[2] = 0;
        t->state_2c.word[0] = 0;
        t->state_2c.word[1] = 0;
        t->state_2c.word[2] = 0;
    }

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[6], (SfOffset4 *)&angle);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08.word[0] = angle;
    iReset(cam, 6);
    iGameCameraUpdateTargetOffsetAngle(cam);

    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[8], &offsetAngle);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = offsetAngle;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 8);
    iGameCameraUpdateTargetCircleAngle(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[7], &offset);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = offset;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 7);
    iGameCameraUpdateTargetOffset(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[2], &circle);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = circle;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 2);
    iGameCameraCalculateWorldRelativeOffset(cam);
    iGameCameraUpdateTargetBasePosition(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[1], &worldOffset);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = worldOffset;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 1);
    iGameCameraUpdateTargetLookAtPoint(cam);

    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[3], &lookAt);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = lookAt;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 3);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[0], (SfOffset4 *)&distance);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08.word[0] = distance;
    iReset(cam, 0);
}

/* ===== PhysicsCalculateInitialVelocityForTrajectory (SF2 0x80040098) ===== */
/* SF3 MAIN 0x80041190 (1152 bytes). PhysicsCalculateInitialVelocityForTrajectory: SF2 prototype SYPHON.MAP name
 * (SF2 0x8003F00C, same 0x480 size, just before WeaponDetermineGrenadeInitialVelocity, its caller here too).
 * Solves the launch velocity that carries a projectile from `from` to `to` under gravity 10518 (1/4096 units):
 * straight up when there is no horizontal distance, flat when the clamped elevation is zero, otherwise from the
 * tangent of the elevation angle. Fresh C from the disassembly; no SF1/SF2 source exists. Keys: MAX/MIN are the
 * GNU statement-expression forms (typeof temporaries), which give retail's compare direction and single MIN
 * evaluation; POS_PART is the branch-free v & -(v > 0) of collision_set_up_box.c; ang[2] is one memory-resident
 * pair (its address goes to the XZ-plane angle helper), so every ang[1] step stores; the FIXMul/sqrt chain is written
 * in both arms and gcc cross-jumps it, which leaves the stores in call delay slots and the r.y reload after the join.
 * The speed temporary t carries one documented register-variable hint ($3 / v1, emits no instructions): without it
 * global allocation inherits the speed parameter's a2 preference (7-instruction register-only diff); every other
 * spelling tried (in-place speed, ternary, reused negated angle) either keeps a2 or swaps s0/s1. Assembled with
 * maspsx --expand-div (retail divide trap checks), an existing authenticated setting. Field names are guesses.
 * Whole function rebuilds byte-exact. */
typedef struct { int32_t x, y, z, pad; } SfTrjVec; void PhysicsCalculateInitialVelocityForTrajectory(SfTrjVec *from, SfTrjVec *to, int32_t speed, int32_t maxAngle,
                                                   SfTrjVec *out)
{
#define MAX(a, b) ({ typeof(a) _a = (a); typeof(b) _b = (b); _a > _b ? _a : _b; })
#define POS_PART(v) ({ int32_t m_ = -((v) > 0); (v) & m_; })
#define MIN(a, b) ({ typeof(a) _a = (a); typeof(b) _b = (b); _a < _b ? _a : _b; })
    extern void EGSMath_VectorModulus(SfTrjVec *v, int32_t *len);
    extern void EGSGeometryINT_VectorGetAngleFromXZPlane(SfTrjVec *v, int32_t *angle);
    extern int32_t SquareRoot12(int32_t v);
    extern int32_t rsin(int32_t a);
    extern int32_t rcos(int32_t a);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    SfTrjVec d;
    SfTrjVec p;
    SfTrjVec r;
    SfTrjVec n;
    SfTrjVec h;
    int32_t ang[2];
    int32_t tan;
    int32_t den;
    register int32_t t __asm__("$3");

    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    h = d;
    h.y = 0;
    EGSMath_VectorModulus(&h, &p.x);
    p.z = 0;
    p.y = d.y;
    if (p.x == 0) {
        r.x = 0;
        if (p.y > 0)
            r.y = SquareRoot12(p.y * 21036);
        else
            r.y = 0;
    } else {
        EGSGeometryINT_VectorGetAngleFromXZPlane(&d, &ang[0]);
        ang[0] = -ang[0];
        if (ang[0] > 0)
            t = speed * (0x400 - ang[0]) / 4096;
        else
            t = speed / 4;
        speed = POS_PART(t);
        ang[0] += POS_PART(speed);
        ang[0] = MAX(maxAngle, ang[0]);
        ang[0] = MAX(-0x3FF, MIN(0x3FF, ang[0]));
        if (ang[0] == 0) {
            r.y = 0;
            if (p.x * p.x <= 0x31D8C)
                r.x = SquareRoot12(p.x * -(p.x * 10518) / (p.y * 2));
            else
                r.x = SquareRoot12(-(p.x * 10518) / (p.y * 2) * p.x);
        } else {
            tan = EGSMathFIXDiv(rsin(ang[0]), rcos(ang[0]));
            den = ((p.y << 12) - p.x * tan) * 2;
            if (den >= 0)
                den = -1;
            if (p.x * p.x <= 0x31D8C) {
                ang[1] = p.x * -(p.x * 10518);
                ang[1] = EGSMathFIXDiv(ang[1], den);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                r.y = SquareRoot12(ang[1]);
            } else {
                ang[1] = -(p.x * 10518);
                ang[1] = EGSMathFIXDiv(ang[1], den);
                ang[1] = ang[1] * p.x;
                ang[1] = EGSMathFIXMul(ang[1], tan);
                ang[1] = EGSMathFIXMul(ang[1], tan);
                r.y = SquareRoot12(ang[1]);
            }
            if (tan < 0)
                r.y = -r.y;
            r.x = EGSMathFIXDiv(r.y, tan);
        }
    }
    n = d;
    n.y = 0;
    GTEMath_VectorNormal((uint32_t *)&n, (uint32_t *)&n);
    out->x = EGSMathFIXMul(n.x, r.x);
    out->y = EGSMathFIXMul(n.y, r.x);
    out->z = EGSMathFIXMul(n.z, r.x);
    out->y = r.y;
}
#undef MAX
#undef POS_PART
#undef MIN

/* ===== ParticleFireShow (SF2 0x80070A1C) ===== */
/* ParticleFireShow: SYPHON.MAP name. Emits a fire particle at a position for an object: random grey
 * life color, blue tint and half size for objects linked to a type 0x43 object, the level-0 scale 8/7
 * recolor, size scaled by the object's +0x4A scale, direction along the object's path segment for
 * kind 16/5 objects (otherwise a random upward drift, downward for type 12), and the level-19/16
 * effect overrides. Port of the matched SF3 routine (SF3 src/recovered/particle_fire_show.c). */
typedef struct SfPfsVec { int32_t x, y, z, w; } SfPfsVec; typedef struct SfPfsPath { uint8_t pad_0[4]; int16_t *points; } SfPfsPath; typedef struct SfPfsGobj { uint8_t pad_0[2]; int16_t id; uint8_t pad_4[34]; uint8_t kind; } SfPfsGobj; typedef struct SfPfsInfo { uint8_t pad_0[42]; uint8_t type; uint8_t pad_2b[5]; int32_t link; uint8_t pad_34[22]; int16_t scale; } SfPfsInfo; extern SfPfsInfo *sfPfsInfo[] __asm__("gameObjectsInfo"); extern SfPfsGobj **sfPfsGobjs[] __asm__("gGobjArray"); extern int32_t sfPfsCount[] __asm__("gLevelGameObjCount"); extern int16_t sfPfsTaser[] __asm__("gTaserGobjID"); extern int16_t sfPfsLevel[] __asm__("gSysInfo"); extern int16_t sfPfsGate[] __asm__("D_8011F6B0"); extern int32_t particleInitFlag; extern SfPfsVec sf_particle_fire_direction_8010a820; extern void sfPfsEmitterPoint(int32_t *position) __asm__("ParticleInitEmitterPoint"); extern int32_t sfPfsGetPath(int16_t id, int32_t *length, SfPfsPath **path) __asm__("LevelGetPathInfo"); extern int32_t sfPfsMakeMask(int32_t size) __asm__("particleMakeMask"); extern void sfPfsInitDirection(SfPfsVec *dir, int32_t a, int32_t b) __asm__("ParticleInitDirection"); extern void sfPfsEffectTexture(int32_t type, int32_t size, int32_t life) __asm__("ParticleInitEffectTexture"); void ParticleFireShow(int16_t id, int32_t *position, int32_t size, int32_t type)
{
    SfPfsVec dir;
    SfPfsVec a;
    SfPfsVec b;
    int32_t length;
    SfPfsPath *path = 0;
    int32_t flags = 0;
    int32_t c;
    int32_t m;
    int32_t scale;
    SfPfsGobj *gobj;
    SfPfsGobj *link;

    dir = sf_particle_fire_direction_8010a820;
    c = (rand() & 0x7F) + 0x40;
    ParticleInitLifeColorNoInfrared(16, ((c << 16) + (c << 8)) | c);
    sfPfsEmitterPoint(position);
    if (id > 0) {
        if (id < sfPfsCount[0]) {
            gobj = sfPfsGobjs[0][id];
            scale = sfPfsInfo[0][id].scale;
            if (sfPfsInfo[0][gobj->id].link >= 0) {
                link = sfPfsGobjs[0][sfPfsInfo[0][gobj->id].link];
                if (link != 0 && sfPfsInfo[0][link->id].type == 0x43) {
                    ParticleInitLifeColorNoInfrared(16, 0x404080);
                    type = 10;
                    size >>= 1;
                }
            } else if (sfPfsLevel[0] == 0) {
                if (scale == 8) {
                    ParticleInitLifeColorNoInfrared(16, 0x827350);
                    type = 12;
                    size >>= 1;
                    scale = 0;
                } else if (scale == 7) {
                    ParticleInitLifeColorNoInfrared(16, 0x827350);
                    scale = 0;
                }
            }
            if (type != 2 && scale != 0)
                size = (scale * size) >> 3;
            if ((gobj->kind == 16 || gobj->kind == 5) && sfPfsInfo[0][gobj->id].type != 0xD) {
                sfPfsGetPath(id, &length, &path);
                if (path != 0) {
                    if (length == 0)
                        length = size >> 5;
                    a.x = path->points[0];
                    a.y = path->points[1];
                    a.z = path->points[2];
                    b.x = path->points[4];
                    b.y = path->points[5];
                    b.z = path->points[6];
                    dir.x = b.x - a.x;
                    dir.y = b.y - a.y;
                    dir.z = b.z - a.z;
                    GTEMath_VectorNormal((const uint32_t *)&dir, (uint32_t *)&dir);
                    dir.x = (length * dir.x) >> 12;
                    dir.y = (length * dir.y) >> 12;
                    dir.z = (length * dir.z) >> 12;
                }
            }
            if (sfPfsLevel[0] == 0x13 && type != 2 && sfPfsGate[0] >= 0)
                type = 11;
        } else if ((id & 0x7FF) == sfPfsTaser[0]) {
            flags = 0x200000;
        }
        flags |= 0x2000000;
    }
    if (path == 0) {
        m = (size + (sfPfsMakeMask(size) & rand())) >> 7;
        dir.y = m;
        if (type == 12)
            dir.y = -m * 4;
    }
    if (sfPfsLevel[0] == 0x13 && type == 11) {
        if (path == 0) {
            ParticleInitLifeColorNoInfrared(16, 0x283C37);
            dir.y >>= (rand() & 3) + 1;
        } else {
            type = 15;
            size = 0;
        }
    }
    if (sfPfsLevel[0] == 16)
        type = 15;
    sfPfsInitDirection(&dir, 0, 0);
    particleInitFlag = flags;
    sfPfsEffectTexture(type, size, id);
}

/* ===== ParticleGlassPaneWall (SF2 0x80073430) ===== */
/* ParticleGlassPaneWall: SYPHON.MAP name. Port of the matched SF3 routine (SF3
   src/recovered/particle_glass_pane_wall.c) without SF3's level-specific shatter and floor cases. */
void *ParticleGlassPaneWall(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir)
{
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPgVec;
    typedef struct { int32_t x; int32_t y; int32_t z; } SfPgVec3;
    typedef struct { int16_t x; int16_t y; int16_t w; int16_t h; int16_t clut_x; int16_t clut_y; int16_t pad[2]; } SfPgTexture;
    typedef struct SfPgParticle {
        uint8_t pad00[0xC];
        struct SfPgParticle *next;
        uint8_t pad10[4];
        int32_t fall;
        uint8_t pad18[0x10];
        int8_t shade;
    } SfPgParticle;
    typedef struct {
        SfPgParticle *first;
        uint8_t pad04[0x20];
        int16_t angle;
        int16_t floor;
        uint8_t pad28[5];
        uint8_t mode;
        uint8_t flag;
    } SfPgGroup;
    typedef struct { uint8_t pad[4]; struct { uint8_t pad[10]; int16_t y; } *point; } SfPgPath;

    extern SfPgVec sf_splash_direction_8010a810;
    extern uint8_t **sfPgGobjs __asm__("gGobjArray");
    extern int16_t *gPlayerInfo;
    extern int16_t *gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t particleFloorY;
    extern int32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern int16_t numActiveParticles;
    extern int16_t D_8011F7B2;
    extern int16_t D_8011F7B4;
    extern int16_t D_8011F7B6;
    extern int16_t D_8011F7B8;
    extern int abs(int);
    extern int32_t EGSDisplayGetGMDTextureInfo(int32_t texture, SfPgTexture *out);
    extern void particleGlassVRamSetup(int32_t x, int32_t y, int32_t w, int32_t h, int32_t clut_x, int32_t clut_y, int32_t mode);
    extern void LevelGetPathInfo(int32_t id, int32_t *type, SfPgPath **path);
    extern int32_t ParticleFindFloor(int32_t y);
    extern int32_t particleMakeMask(int32_t extent);
    extern void ParticleInitEmitterMask(SfPgVec *origin, SfPgVec *mask);
    extern void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, SfPgVec *size);
    extern void ParticleInitDirection(SfPgVec *dir, int32_t a, int32_t b);
    extern SfPgGroup *sfPg_ParticleStart(int32_t count, int32_t type, int32_t mode) __asm__("ParticleStart");
    extern void ParticleBuildGlass(SfPgParticle *p, SfPgVec *pos, SfPgVec *edge, SfPgVec *center, int32_t plane, int32_t textured);
    SfPgVec center;
    SfPgVec size;
    SfPgVec push = sf_splash_direction_8010a810;
    SfPgVec delta;
    SfPgTexture tex;
    int32_t type;
    SfPgPath *path;
    int32_t id;
    /* Register-variable hint carried over from the matched SF3 routine (emits no instructions):
       retail keeps g in $s3, sharing it with the pane height; without it gcc 2.7.2 swaps $s3/$s4. */
    register SfPgGroup *g __asm__("$19");
    SfPgGroup *p;
    SfPgParticle *s;
    uint8_t *model;
    int32_t flag;
    int32_t plane;
    int32_t rows;
    int32_t cols;
    int32_t textured;
    int32_t floor;
    int32_t dx, dy, dz;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t r;
    int32_t i;

    flag = 0;
    textured = 0;
    if (obj != 0 && (*(uint32_t *)((model = *(uint8_t **)(*(uint8_t **)(obj + 8) + 0x10)) + 0x28) & 0x4000000)
        && EGSDisplayGetGMDTextureInfo(*(int32_t *)(model + 0x20), &tex) == 0) {
        textured = 0x10000;
        particleGlassVRamSetup(tex.x, tex.y, tex.w, tex.h, tex.clut_x, tex.clut_y, 1);
    }
    id = *(int16_t *)(obj + 2);
    dx = abs(max[0] - min[0]);
    path = 0;
    dy = max[1] - min[1];
    LevelGetPathInfo(id, &type, &path);
    if (path != 0) {
        floor = path->point->y + 0x20;
    } else {
        floor = dy > 0 ? min[1] : max[1];
        if ((shooter == gPlayerInfo[1] || (gMultiPlayerFlag != 0 && shooter == gPlayer2Info[1]))
            && particleFloorY < floor - 0x20)
            flag = 16;
        floor = ParticleFindFloor(floor);
    }
    dz = abs(max[2] - min[2]);
    size.x = particleMakeMask(dx);
    size.y = particleMakeMask(dy);
    size.z = particleMakeMask(dz);
    center.x = (min[0] + max[0]) >> 1;
    center.y = (min[1] + max[1]) >> 1;
    center.z = (min[2] + max[2]) >> 1;
    particleInitRadius = size.y >> 2;
    if (shooter >= 0) {
        SfPgVec3 spos;
        int32_t *at = (int32_t *)*(uint8_t **)(*(uint8_t **)(sfPgGobjs[shooter] + 8) + 0xC);
        spos.x = at[5];
        spos.y = at[6];
        spos.z = at[7];
        spos.y = -spos.y;
        delta.x = spos.x - center.x;
        delta.y = spos.y - center.y;
        delta.z = spos.z - center.z;
    } else {
        delta = *(SfPgVec *)dir;
    }
    if (dz < dx) {
        plane = 3;
        if (textured) {
            D_8011F7B2 = min[0];
            D_8011F7B4 = min[1];
            D_8011F7B6 = dx;
            D_8011F7B8 = dy;
        }
    } else {
        plane = 6;
        if (textured) {
            D_8011F7B2 = min[2];
            D_8011F7B4 = min[1];
            D_8011F7B6 = dz;
            D_8011F7B8 = dy;
        }
    }
    rows = (rand() & 1) + 2;
    cols = rows - (rand() & 1);
    if (cols < 2)
        cols = 1;
    ParticleInitEmitterXZPlane(min, max, &size);
    ParticleInitAngle(0x555, 0, 0);
    if (textured == 0)
        ParticleInitLifeColor(1, 0xBF9F9F);
    else
        ParticleInitLifeColor(1, 0x3F3F3F);
    particleInitFlag = textured | 0x581;
    ParticleInitDirection(&push, 0x1FF, 0);
    g = sfPg_ParticleStart((rows + cols) * 2, 7, 3);
    if (g != 0) {
        g->flag = flag;
        g->floor = floor;
    }
    if (numActiveParticles + 12 < 0x5A) {
        ParticleInitEmitterMask(&center, &size);
        ParticleInitAngle(0x200, 3, 0x1F);
        particleInitFlag = 0x501;
        ParticleInitDirection(&push, 0, 0);
        particleInitRadius = size.y >> 3;
        p = sfPg_ParticleStart(6, 7, 2);
        if (p != 0) {
            p->flag = flag;
            p->angle = -0x2996;
            p->floor = floor;
        }
        p = sfPg_ParticleStart(6, 7, 2);
        if (p != 0) {
            p->flag = flag;
            p->angle = -0x2816;
            p->floor = floor;
        }
    }
    if (g != 0 && (s = g->first) != 0) {
        SfPgVec pos;
        SfPgVec edge;

        g->mode = plane;
        rand();
        stepY = (max[1] - min[1]) / rows;
        edge.x = 0;
        edge.z = 0;
        pos.y = min[1];
        for (i = 0; i < rows; i++) {
            r = (rand() & 7) + 7;
            edge.y = (r * stepY) >> 4;
            pos.x = min[0];
            pos.z = min[2];
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = -(rand() & 0x1F);
            s = s->next;
            if (s == 0)
                return g;
            pos.x = max[0];
            pos.z = max[2];
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            pos.y += stepY;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = rand() & 0x1F;
            s = s->next;
            if (s == 0)
                return g;
        }
        stepX = (max[0] - min[0]) / cols;
        stepZ = (max[2] - min[2]) / cols;
        edge.y = 0;
        pos.x = min[0];
        pos.z = min[2];
        for (i = 0; i < cols; i++) {
            pos.y = min[1];
            r = (rand() & 7) + 7;
            edge.x = (r * stepX) >> 4;
            edge.z = (r * stepZ) >> 4;
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = 0;
            pos.y = max[1];
            s = s->next;
            if (s == 0)
                return g;
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            pos.x += stepX;
            pos.z += stepZ;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = 0;
            s = s->next;
            if (s == 0)
                return g;
        }
    }
    return g;
}

/* ===== ParticleUpdate (SF2 0x80076CFC) ===== */
/* ParticleUpdate: per-frame particle system update. Caches the player (and, in two-player games, player 2)
 * camera frames, posts the player-hit reaction message unless the player is in a hit/stun state, updates
 * damage packets and the fire light, then while particle groups are active: runs ParticleWind, retires
 * finished mode-6 groups (light off, explosion or gas-cloud damage, plus the level-20 overlay hook),
 * updates grenade-launcher groups, places the taser/weapon tip light (D_8012FC2C) or fades the point light,
 * caches the floor height, sets up the world-to-screen transform, runs ssUpdateAndDisplay on the
 * scratchpad stack, plays queued glass/hit songs (rate-limited by sfPuExeTick) and processes camera 2.
 * Port of the matched SF3 reconstruction (SF3 src/recovered/particle_update.c) with SF2 offsets and
 * names. SYPHON.MAP name. */
void ParticleUpdate(void)
{
    typedef struct { int32_t x, y, z; } SfPuVec;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int32_t sfPuExeTick __asm__("gExeTick");
    extern uint8_t player2UpdateFlag;
    extern uint8_t **camera;
    extern uint8_t *camera2;
    extern int32_t D_8011F768;
    extern int32_t glassBreakSoundPos;
    extern int16_t sfPuHitMsg __asm__("D_8011F83C");
    extern uint8_t *sfPuHitTarget __asm__("D_8011F804");
    extern int16_t numActiveGroups;
    extern uint8_t sfPuWindOff __asm__("D_8011F7E8");
    extern uint8_t *groupUpdateList;
    extern uint8_t *particleGroupPool;
    extern int16_t particleTaserState;
    extern int16_t particleFloorY;
    extern uint8_t sfPuSongCount __asm__("D_8011F7E0");
    extern uint8_t sfPuShatterSize __asm__("sf_particle_shatter_size_8011f838");
    extern int32_t sfPuSongTick __asm__("D_8011F7D4");
    extern int16_t sfPuLevel __asm__("gSysInfo");
    extern SfPuVec D_8012FC2C;
    extern uint32_t D_8012FC3C[];
    extern struct { int32_t on; uint32_t snd[9]; } mPointSrcLights;
    extern int32_t D_80133374;
    extern SfFrame *D_8013337C;
    extern void DamagePacketUpdate(void);
    extern void ParticleUpdateFireLight(void);
    extern void ParticleWind(void);
    extern void ParticleFree(uint8_t *p, int32_t a, int32_t b);
    extern void DamageExplosion(int32_t id, SfPuVec *pos, int32_t mode);
    extern void func_8014C64C(SfPuVec *pos);
    extern void ParticleFireHide(int32_t id);
    extern void ParticleGroupFree(uint8_t *p);
    extern void DamageGasCloud(int32_t id, SfPuVec *pos, int32_t a, int32_t b);
    extern void ParticleUpdateGrenadeLauncher(uint8_t *p);
    extern void WeaponGetTip(uint8_t *obj, SfPuVec *pos);
    extern void EGSDisplaySetupTransformWorldToScreen(uint8_t **cam);
    extern void ssUpdateAndDisplay(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void particleProcessCamera2(void);
    auto inline uint8_t isHit(int32_t e);
    auto inline void getPos(uint8_t *o, SfPuVec *v);
    uint8_t *player = gPlayerInfo;
    uint8_t *p;
    int32_t i;
    int32_t e;
    int32_t h;
    int32_t id;
    int32_t kind;
    int32_t vol;
    SfPuVec pos;
    SfPuVec a;
    SfPuVec b;
    auto inline void getPos(uint8_t *o, SfPuVec *v)
    {
        v->x = *(int32_t *)(o + 0x14);
        v->y = *(int32_t *)(o + 0x18);
        v->z = *(int32_t *)(o + 0x1C);
        v->y = -v->y;
    }
    auto inline uint8_t isHit(int32_t e)
    {
        int32_t r = 0;
        if (e == 15 || e == 16 || e == 13 || e == 14 || e == 32)
            r = 1;
        return r;
    }

    camera = **(uint8_t ****)(*(uint8_t **)(player + 0x20) + 0xE0);
    player2UpdateFlag = 0;
    if (gMultiPlayerFlag)
        camera2 = **(uint8_t ***)(*(uint8_t **)(gPlayer2Info + 0x20) + 0xE0);
    D_8011F768 = 0;
    glassBreakSoundPos = 0;
    if (sfPuHitMsg && sfPuHitTarget && *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) > 0) {
        if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x204)) {
            if (isHit(*(int32_t *)(*(uint8_t **)(player + 0x20) + 0xCC)))
                goto skip;
        }
        SysPostMessage(0x18, 4, *(int16_t *)(player + 2), *(int16_t *)(sfPuHitTarget + 0x28), 0, 0, 0, 0);
    }
skip:
    DamagePacketUpdate();
    ParticleUpdateFireLight();
    if (numActiveGroups > 0) {
        if (!sfPuWindOff)
            ParticleWind();
        for (i = 0; groupUpdateList[i] != 0xFF; i++) {
            p = particleGroupPool + groupUpdateList[i] * 0x3C;
            if (*(int32_t *)p != 0) {
                if (p[0x2F] == 0) {
                    if (*(int16_t *)(p + 0x20) != 0) {
                        if (*(int32_t *)(p + 0x34) == 6) {
                            id = *(int16_t *)(p + 0x22);
                            kind = *(int16_t *)(p + 0x28);
                            pos.x = *(int16_t *)(p + 0xC);
                            pos.y = *(int16_t *)(p + 0xE);
                            pos.z = *(int16_t *)(p + 0x10);
                            ParticleFree(p, *(int32_t *)p, 0);
                            i--;
                            if (mPointSrcLights.snd[0]) {
                                EGSDisplayPointSourceOff(mPointSrcLights.snd);
                            }
                            if (kind) {
                                e = 1;
                                if (gMultiPlayerFlag)
                                    e = 3;
                                DamageExplosion(id, &pos, e);
                                if (sfPuLevel == 20)
                                    func_8014C64C(&pos);
                            } else {
                                ParticleFireHide(*(int16_t *)(p + 0x1E));
                                ParticleGroupFree(p);
                                DamageGasCloud(id, &pos, 0, 0x1C);
                            }
                        }
                        *(int16_t *)(p + 0x20) = 0;
                    }
                } else if (*(int32_t *)(p + 0x34) == 6) {
                    ParticleUpdateGrenadeLauncher(p);
                }
            }
        }
        if (particleTaserState) {
            if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x204) == 0) {
                WeaponGetTip(player, &D_8012FC2C);
            } else {
                getPos(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x2C), &D_8012FC2C);
                getPos(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x14), &a);
                D_8012FC2C.x += D_8012FC2C.x - a.x;
                D_8012FC2C.y -= 64;
                D_8012FC2C.z += D_8012FC2C.z - a.z;
                getPos(*camera, &b);
                getPos(**(uint8_t ***)(*(uint8_t **)(player + 8) + 0x18), &a);
                D_8012FC2C.x += b.x - a.x;
                D_8012FC2C.z += b.z - a.z;
            }
            EGSFrameSetPosition(D_8013337C, 0, D_8012FC3C);
        } else if (mPointSrcLights.on && mPointSrcLights.snd[0]) {
            vol = D_80133374 - (D_80133374 >> 3);
            EGSDisplayPointSourceParams((uint8_t *)mPointSrcLights.snd, 300, (vol << 16) + ((vol >> 1) << 8) + (vol >> 1));
            D_80133374 = vol;
            if (vol < 16)
                EGSDisplayPointSourceOff(mPointSrcLights.snd);
        }
        h = *(int16_t *)(*(uint8_t **)(player + 0xC) + 0x10A);
        if (h >= -31999)
            particleFloorY = h;
        EGSDisplaySetupTransformWorldToScreen(camera);
        SF_SCRATCHPAD_CALL(ssUpdateAndDisplay());
        if (D_8011F768)
            SysPlaySong(2, 0x17, 0, D_8011F768);
        if (glassBreakSoundPos && !(sfPuExeTick & 1) && sfPuSongCount < 2) {
            if (sfPuShatterSize >= 9)
                SysPlaySong(0, 0x13, 0, glassBreakSoundPos);
            else
                SysPlaySong(0, 0x12, 0, glassBreakSoundPos);
            sfPuSongCount++;
            sfPuSongTick = sfPuExeTick;
        }
        if (sfPuSongCount && (uint32_t)(sfPuExeTick - sfPuSongTick) > 20)
            sfPuSongCount = 0;
        if (gMultiPlayerFlag)
            particleProcessCamera2();
    }
    SysPostMessage(0xE, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

/* ===== NPCPickNPCTarget (SF2 0x80077FF4) ===== */
/* NPCPickNPCTarget: chooses the target gobj id for NPC `id`. Keeps a forced target (ai+0x10) while it is alive;
 * a friendly-escort NPC (ai+4 bit 8) targets the last enemy aimed at a player; otherwise it keeps or replaces
 * its current target from the enemy list by fuzzy distance (switching to the player when the player is
 * targeting it and wins on health), falling back to the nearest living enemy. Name from the SF2 prototype
 * SYPHON.MAP by position (after NPCChangingTarget's neighbours npcReturnFirstEnemyNPCID/NPCChangingTarget). */
extern uint8_t **sfPtGobjs __asm__("gGobjArray"); extern uint8_t gMultiPlayerFlag; extern uint8_t *gPlayerInfo; extern uint8_t *gPlayer2Info; extern void sfPtFuzzyDist(int32_t a, int32_t b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point"); extern int32_t npcGetActive(int32_t first, int32_t kind); extern int32_t sfNextEnemy(uint8_t *gobj) __asm__("npcReturnNextEnemyNPCID"); extern int32_t sfFirstEnemy(uint8_t *gobj) __asm__("npcReturnFirstEnemyNPCID"); int32_t NPCPickNPCTarget(int32_t id)
{
#define SfPtHP(g) (*(int16_t *)(*(uint8_t **)((g) + 0x18) + 8))
#define SfPtID(g) (*(int16_t *)((g) + 2))
    uint8_t *gobj = sfPtGobjs[id];
    uint8_t *ai = *(uint8_t **)(gobj + 0x1C);
    int32_t target = **(int16_t **)(gobj + 0x14);
    uint8_t *tgobj = 0;
    int32_t enemy;
    int32_t best;
    int32_t bestDist;
    int32_t prev;
    int32_t dist;
    int32_t d2;
    uint8_t *g;

    if (*(int32_t *)ai & 0x100000)
        return -1;
    if (SfPtHP(gPlayerInfo) <= 0)
        return target;

    if (target >= 0) {
        tgobj = sfPtGobjs[target];
        if (SfPtHP(tgobj) == -1 || SfPtHP(tgobj) == -2 || (*(int32_t **)(tgobj + 0x1C) && !(**(int32_t **)(tgobj + 0x1C) & 0x80))) {
            target = -1;
            *(int32_t *)ai &= ~0x40000;
        }
    }

    if (*(int16_t *)(ai + 0x10) >= 0) {
        int32_t forced = *(int16_t *)(ai + 0x10);
        tgobj = sfPtGobjs[forced];
        if (SfPtHP(tgobj) == -1 || SfPtHP(tgobj) == -2) {
            *(int16_t *)(ai + 0x10) = -1;
        } else if (tgobj[0x26] != 2 || (*(int32_t *)ai & 0x80)) {
            return forced;
        }
    }

    if (*(int32_t *)(ai + 4) & 8) {
        for (enemy = npcGetActive(0, 5); enemy >= 0; enemy = npcGetActive(-1, 5)) {
            g = sfPtGobjs[enemy];
            if (SfPtHP(g) != -1 && (*(int16_t *)(*(uint8_t **)(*(uint8_t **)(g + 0x1C) + 8) + 0x26) & 0x1F) > 0) {
                int32_t pid = **(int16_t **)(g + 0x14);
                if (pid == SfPtID(gPlayerInfo) || (gMultiPlayerFlag && pid == SfPtID(gPlayer2Info))) {
                    target = enemy;
                    *(int32_t *)(ai + 4) |= 0x10;
                }
            }
        }
    } else {
        enemy = sfFirstEnemy(gobj);
        if (target >= 0) {
            uint8_t *state = *(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8);
            prev = *(uint16_t *)(state + 0x2C);
            sfPtFuzzyDist(*(int32_t *)(gobj + 0xC), *(int32_t *)(tgobj + 0xC), &dist);
            if (*(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x3E) <= 0) {
                if (*(int32_t *)ai & 0x40000) {
                    target = -1;
                    *(int32_t *)ai &= ~0x40000;
                }
                if ((int16_t)prev != -1 && ((int16_t)prev & 0x8000))
                    target = prev & 0x7FFF;
            }
            if (target >= 0) {
                if (!(*(int32_t *)ai & 0x40000)) {
                    if ((enemy == SfPtID(gPlayerInfo) || (gMultiPlayerFlag && enemy == SfPtID(gPlayer2Info)))
                        && target != SfPtID(gPlayerInfo)
                        && (!gMultiPlayerFlag || target != SfPtID(gPlayer2Info))
                        && (*(int32_t *)(ai + 4) & 0x1000)
                        && **(int16_t **)(tgobj + 0x14) != id
                        && **(int16_t **)(gPlayerInfo + 0x14) == id
                        && *(int16_t *)(*(uint8_t **)(gobj + 0x14) + 0x3E) / 2 < *(int16_t *)(*(uint8_t **)(gPlayerInfo + 0x14) + 0x3E)) {
                        if ((uint8_t)(sfPtGobjs[target][0x26] - 1) < 2)
                            *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = target;
                        target = SfPtID(gPlayerInfo);
                    } else {
                        bestDist = 0x7FFFFFFF;
                        best = -1;
                        if (enemy >= 0) do {
                            g = sfPtGobjs[enemy];
                            if (SfPtHP(g) > 0 && enemy != target) {
                                sfPtFuzzyDist(*(int32_t *)(gobj + 0xC), *(int32_t *)(g + 0xC), &d2);
                                if (d2 < bestDist) {
                                    bestDist = d2;
                                    best = enemy;
                                }
                            }
                            enemy = sfNextEnemy(gobj);
                        } while (enemy >= 0);
                        if (best >= 0) {
                            if ((int16_t)prev == (int16_t)(best | 0x8000)) {
                                sfPtFuzzyDist(*(int32_t *)(gobj + 0xC), *(int32_t *)(tgobj + 0xC), &d2);
                                if (bestDist < dist - (dist >> 3))
                                    target = best;
                            } else if ((uint8_t)(sfPtGobjs[best][0x26] - 1) < 2) {
                                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = best;
                            }
                        } else {
                            *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x2C) = -1;
                        }
                    }
                }
                if (target >= 0)
                    return target;
            }
        }

        if (!(*(int32_t *)ai & 0x40000)) {
            bestDist = 0x7FFFFFFF;
            best = -1;
            if (enemy >= 0) do {
                g = sfPtGobjs[enemy];
                if (SfPtHP(g) > 0) {
                    sfPtFuzzyDist(*(int32_t *)(gobj + 0xC), *(int32_t *)(g + 0xC), &d2);
                    if (d2 < bestDist) {
                        bestDist = d2;
                        best = enemy;
                    }
                }
                enemy = sfNextEnemy(gobj);
            } while (enemy >= 0);
            if (best >= 0) {
                target = best;
                *(int32_t *)(ai + 4) &= ~0x20;
            }
        }
    }
    return target;
}
#undef SfPtHP
#undef SfPtID

/* ===== NPCPointIQ (SF2 0x8007A240) ===== */
/* NPCPointIQ: SYPHON.MAP name. Picks the NPC's next path point by ranking each linked point, and its
 * own links, against the goal range. */
int32_t NPCPointIQ(uint8_t *obj, uint8_t *path)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfNpqVec;
    typedef struct { int16_t x, y, z; uint16_t flags; int8_t links[3]; uint8_t pad; } SfNpqPoint;
    typedef struct {
        uint32_t flags;
        uint8_t pad4[4];
        uint8_t *ai;
        uint8_t pad0c[2];
        int16_t dist;
        uint8_t pad10[2];
        uint8_t cur;
        uint8_t name;
        uint8_t pad14;
        uint8_t follow;
    } SfNpqNpc;
    extern SfNpqVec sfNpqPc __asm__("pcPos");
    extern SfNpqVec sfNpqNpc __asm__("npcPos");
    extern uint8_t *gPlayerInfo;
    extern uint8_t npcGrenadeLandedCheck;
    extern uint8_t *D_8012A58C;
    extern uint8_t *gNPCGrenadeGobj;
    extern int32_t sfNpqDist(SfNpqVec *a, SfNpqVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sfNpqNormal(SfNpqVec *in, SfNpqVec *out) __asm__("GTEMath_VectorNormal");
    extern int32_t sfNpqInDir(SfNpqVec *pos, SfNpqVec *dir, SfNpqVec *target) __asm__("npcIsPosInThisDirection");
    extern int32_t NPCPickRandomPoint(uint8_t *points, int32_t current, int32_t previous);
#define SF_NPQ_PATH ((SfNpqPoint *)path)
    SfNpqVec pt;
    SfNpqVec mid;
    int32_t da;
    int32_t db;
    int32_t dist;
    int32_t best;
    int32_t d2;
    SfNpqNpc *npc = *(SfNpqNpc **)(obj + 28);
    uint8_t *ai = npc->ai;
    SfNpqVec *goal = (SfNpqVec *)ai;
    int32_t range = 0;
    int32_t skip = -1;
    int32_t next;
    int32_t cur;
    uint32_t kind;
    int32_t i;
    int32_t j;
    int32_t link;
    int32_t link2;
    uint8_t name;
    uint8_t ck;

    if (npc->flags & 0x20000000) {
        if (npc->follow != 0xFF) {
            mid.vx = SF_NPQ_PATH[npc->follow].x;
            mid.vy = SF_NPQ_PATH[npc->follow].y;
            mid.vz = SF_NPQ_PATH[npc->follow].z;
            sfNpqDist(&mid, &sfNpqPc, &da);
            sfNpqDist(&mid, &sfNpqNpc, &db);
            if (npc->dist > 0xA00) {
                goal = &sfNpqPc;
            } else if (da < db || npc->dist < 0x280) {
                goal = &mid;
            } else {
                goal = &sfNpqNpc;
            }
        } else {
            uint8_t *p = *(uint8_t **)(gPlayerInfo + 12);

            mid.vx = sfNpqPc.vx + *(int32_t *)(p + 0x10);
            mid.vy = sfNpqPc.vy;
            mid.vz = sfNpqPc.vz + *(int32_t *)(p + 0x18);
            goal = &mid;
        }
        range = 0xA0;
    } else if (npc->flags & 0x10000000) {
        mid.vx = SF_NPQ_PATH[npc->follow].x;
        mid.vy = SF_NPQ_PATH[npc->follow].y;
        mid.vz = SF_NPQ_PATH[npc->follow].z;
        goal = &mid;
        range = 1;
    } else {
        ck = npcGrenadeLandedCheck;
        if (ck) {
            if (ck & 1) {
                sfNpqDist(*(SfNpqVec **)(D_8012A58C + 12), &sfNpqNpc, &dist);
                if (dist < 0xA00) {
                    goal = *(SfNpqVec **)(D_8012A58C + 12);
                    range = 0x780;
                }
            } else if (ck & 2) {
                sfNpqDist(*(SfNpqVec **)(gNPCGrenadeGobj + 12), &sfNpqNpc, &dist);
                if (dist < 0x500) {
                    goal = *(SfNpqVec **)(gNPCGrenadeGobj + 12);
                    range = 0x3C0;
                }
            }
        }
        mid.vx = (goal->vx + sfNpqPc.vx) >> 1;
        mid.vy = goal->vy;
        mid.vz = (goal->vz + sfNpqPc.vz) >> 1;
        goal = &mid;
    }
    if (range == 0) {
        name = npc->name;
        range = 32000;
        if (name >= 10) {
            range = (100 - name) << 5;
        }
    }
    next = npc->cur;
    pt.vx = SF_NPQ_PATH[next].x;
    pt.vy = SF_NPQ_PATH[next].y;
    pt.vz = SF_NPQ_PATH[next].z;
    sfNpqDist(&pt, goal, &best);
    best = abs(best - range);
    cur = next;
    if (((SF_NPQ_PATH[next].flags & 0xF00) >> 8) == 7 && !(npc->flags & 1)) {
        skip = 7;
    }
    for (i = 0; i < 3; i++) {
        link = *(SF_NPQ_PATH[cur].links + i);
        kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
        if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
            pt.vx = SF_NPQ_PATH[link].x;
            pt.vy = SF_NPQ_PATH[link].y;
            pt.vz = SF_NPQ_PATH[link].z;
            sfNpqDist(&pt, goal, &dist);
            dist = abs(dist - range);
            for (j = 0; j < 3; j++) {
                link2 = *(SF_NPQ_PATH[link].links + j);
                if (link2 >= 0 && link2 != cur && link2 != link && link2 != 1 && link2 != skip) {
                    pt.vx = SF_NPQ_PATH[link2].x;
                    pt.vy = SF_NPQ_PATH[link2].y;
                    pt.vz = SF_NPQ_PATH[link2].z;
                    sfNpqDist(&pt, goal, &d2);
                    d2 = abs(d2 - range);
                    if (d2 < dist) {
                        dist = d2;
                    }
                }
            }
            if (dist < best) {
                next = link;
                best = dist;
                npc->flags &= ~0x1000;
            }
        }
    }
    if (npc->flags & 0x20000000) {
        if (next != cur) {
            pt.vx = SF_NPQ_PATH[next].x - sfNpqNpc.vx;
            pt.vy = SF_NPQ_PATH[next].y - sfNpqNpc.vy;
            pt.vz = SF_NPQ_PATH[next].z - sfNpqNpc.vz;
            sfNpqNormal(&pt, &pt);
            if (sfNpqInDir(&sfNpqNpc, &pt, &sfNpqPc) >= 0) {
                next = cur;
            }
        }
    } else if (next == cur || next == ai[0x3C]) {
        if ((*(uint32_t *)&npc->pad0c & 0x30) == 0x10 || (npc->flags & 1)
            || ((*(int16_t **)(obj + 20))[0] >= 0 && !(**(uint32_t **)(obj + 20) & 0x20000) && ai[0x3B] >= 41)) {
            next = NPCPickRandomPoint(path, cur, -1);
            if (next != cur) {
                npc->flags |= 0x1000;
            }
        } else if ((*(uint32_t *)&npc->pad0c & 0x30) == 0x20 && range <= 0x3C0
                   && !(**(uint32_t **)(obj + 20) & 0x20000)) {
            SfNpqVec away;
            SfNpqVec to;

            away.vx = goal->vx - sfNpqNpc.vx;
            away.vy = goal->vy - sfNpqNpc.vy;
            away.vz = goal->vz - sfNpqNpc.vz;
            for (i = 0; i < 3; i++) {
                link = *(SF_NPQ_PATH[cur].links + i);
                kind = (SF_NPQ_PATH[link].flags & 0xF00) >> 8;
                if (link >= 0 && link != cur && kind != 1 && kind != (uint32_t)skip) {
                    pt.vx = SF_NPQ_PATH[link].x;
                    pt.vy = SF_NPQ_PATH[link].y;
                    pt.vz = SF_NPQ_PATH[link].z;
                    to.vx = goal->vx - pt.vx;
                    to.vy = goal->vy - pt.vy;
                    to.vz = goal->vz - pt.vz;
                    if (to.vx * away.vx + to.vz * away.vz < 0) {
                        next = link;
                        npc->flags |= 0x1000;
                        break;
                    }
                }
            }
        }
    }
    return next;
#undef SF_NPQ_PATH
}
#undef SF_NPQ_PATH

/* ===== NPCGenerate (SF2 0x8008073C) ===== */
/* NPCGenerate: spawns an NPC from generator `id` when the active count is below the level and generator limits.
 * Picks a free gobj slot and a path point (forced when the generator flag 0x4000 is set, the tick is under 100,
 * or the single-point path is near the player); rejects on-screen spawn points close to the player; on
 * NPCCreateGenerator success records generatedID/generatedIDTick and the genData slot. Name from the SF2
 * prototype SYPHON.MAP (0x8007CAAC). */
typedef struct { int32_t vx, vy, vz; } SfNgVec3; typedef struct { int16_t x, y, z; } SfNgSVec3; typedef struct { uint32_t flags; uint8_t b4, b5, b6, b7; SfNgSVec3 **points; int32_t pad; } SfNgSpawnZone; typedef struct { uint8_t zone, point, variant, pad; } SfNgSpawnSlot; typedef struct { uint8_t pad[0xE]; int16_t dist; } SfNgAI; typedef struct { uint8_t pad[0x1C]; SfNgAI *ai; } SfNgGobj; extern SfNgGobj **sfNgGobjs __asm__("gGobjArray"); extern SfNgSpawnZone *generatorInfo; extern uint32_t gExeTick; extern uint8_t *gLevData; extern uint32_t generatedIDTick; extern int16_t generatedID; extern int16_t generatorSlotID; extern uint8_t NPCNumActive; extern uint8_t *gPlayerInfo; extern SfNgVec3 D_801333D4; extern SfNgVec3 D_801333E4; typedef struct { SfNgVec3 v; int32_t pad; } SfNgPcPos; extern SfNgPcPos pcPos; extern SfNgSpawnSlot genData[]; extern void EGSDisplayTransformWorldPointToScreen(SfNgVec3 *pos, int32_t a, SfNgVec3 *out); extern void sfNgFuzzyDist(SfNgVec3 *a, SfNgVec3 *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point"); extern int32_t NPCFindGobjIDForGenerator(int32_t count, uint32_t flags); extern int32_t NPCGetGeneratorSinglePointPath(int32_t zone); extern int32_t NPCFindGeneratorPath(int32_t zone, int32_t near); extern int32_t NPCCreateGenerator(SfNgSpawnZone *zone, int32_t npc, int32_t point, int32_t variant); extern void NPCRemoveDead(int32_t count, uint32_t flags); extern int rand(void); int32_t NPCGenerate(int32_t id)
{
    int32_t result = -1;
    SfNgSpawnZone *zone = &generatorInfo[id];
    int32_t count = NPCNumActive;
    int32_t force = gExeTick < 100;
    uint32_t flags = zone->flags;
    int32_t npc;
    int32_t point;
    int32_t near;
    int32_t variant;
    SfNgSVec3 *p;
    SfNgVec3 pos;
    int32_t dist;
    int32_t slot;

    force |= (flags >> 14) & 1;

    if (count < *(int16_t *)(gLevData + 0x52) && count < (int32_t)((flags >> 11) & 7)) {
        npc = NPCFindGobjIDForGenerator(count, flags);
        if (npc >= 0) {
            near = NPCGetGeneratorSinglePointPath(id);
            if (near >= 0) {
                pos.vx = zone->points[near]->x;
                pos.vy = zone->points[near]->y;
                pos.vz = zone->points[near]->z;
                sfNgFuzzyDist(&pos, &pcPos.v, &dist);
                if (dist < 0x8C0)
                    force = 1;
                if (!force)
                    goto end;
            }
            point = NPCFindGeneratorPath(id, near);
            if (point >= 0) {
                p = zone->points[point];
                D_801333D4.vx = p->x;
                D_801333D4.vy = p->y;
                D_801333D4.vz = p->z;
                sfNgFuzzyDist(&D_801333D4, &pcPos.v, &dist);
                EGSDisplayTransformWorldPointToScreen(&D_801333D4, **(int32_t **)(*(uint8_t **)(gPlayerInfo + 0x20) + 0xE0), &D_801333E4);
                if (force || dist >= 0x641 || near >= 0 || D_801333E4.vz <= 0 || (uint32_t)(D_801333E4.vx + 200) >= 0x311) {
                    variant = rand() % zone->b5;
                    if (NPCCreateGenerator(zone, npc, point, variant)) {
                        slot = npc - generatorSlotID;
                        sfNgGobjs[npc]->ai->dist = dist;
                        generatedID = npc;
                        generatedIDTick = gExeTick;
                        genData[slot].zone = id;
                        genData[slot].point = point;
                        genData[slot].variant = variant;
                        NPCNumActive++;
                        result = npc;
                    }
                }
            }
        }
    } else {
        NPCRemoveDead(count, flags);
    }
end:
    return result;
}

/* ===== iCollisionGobjUpdateRotation (SF2 0x80091610) ===== */
/* SF3 MAIN 0x80093E54 (1308 bytes). iCollisionGobjUpdateRotation: SF2 prototype SYPHON.MAP name
 * (SF2 0x8008CA74). Fresh C from the SF3 disassembly; no SF1/SF2 source exists.
 * Note: the nested auto inline helper iPositive (the SF1 nested-helper technique) is passed isNine as its
 * lower bound. On that path isNine is always 0, so the helper is exactly v > 0 ? v : 0. Retail compares against
 * the register holding isNine rather than $zero, and only this spelling reproduces that, so treat it as a
 * documented register-steering construct. Ported to SF2; rebuilds byte-exact against SF2 retail. */
void iCollisionGobjUpdateRotation(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern const Vec mCollisionDetectorOffset;
    extern void PhysicsGobjTriggerRotation(uint8_t *gobj, int32_t *a, int32_t *b, int32_t scale);
    Vec vec;
    Vec move;
    Vec dir;
    Mat m;
    uint8_t *cw;
    int32_t k;
    int32_t t;
    int32_t scale;
    uint8_t type;
    uint8_t isSeven;
    uint8_t isNine;

    auto inline int32_t iPositive(int32_t v, int32_t lo) { return v > lo ? v : 0; }

    type = gobj[38];
    if (type == 1 || type == 2) {
        vec = *(Vec *)(*(uint8_t **)(gobj + 12) + 0xA0);
        vec.x = 0;
        vec.z = 0;
        vec.y = -vec.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF0) += vec.x;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4) += vec.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8) += vec.z;
        return;
    }
    cw = *(uint8_t **)(gobj + 12);
    if (!(*(int32_t *)(cw + 0x154) & 2))
        return;
    isSeven = type == 7;
    isNine = type == 9;
    if (!isSeven) {
        if (!isNine) {
            vec.x = *(int32_t *)(cw + 0xE0) + *(int32_t *)(cw + 0xF0);
            vec.y = *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xE4) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4);
            vec.z = *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xE8) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8);
            move = vec;
            k = *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x11E);
            if (k != 0x1000) {
                if (k != 0) {
                    move.x = EGSMathFIXMul(move.x, k);
                    move.y = EGSMathFIXMul(move.y, k);
                    move.z = EGSMathFIXMul(move.z, k);
                } else {
                    move.x = 0;
                    move.y = 0;
                    move.z = 0;
                }
            }
            k = *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x11C);
            if (k != 0) {
                if (k != 0x1000) {
                    k += 0x1000;
                    move.x = EGSMathFIXMul(move.x, k);
                    move.y = EGSMathFIXMul(move.y, k);
                    move.z = EGSMathFIXMul(move.z, k);
                } else {
                    move.x *= 2;
                    move.y *= 2;
                    move.z *= 2;
                }
            }
            move.x = -move.x;
            move.y = -move.y;
            move.z = -move.z;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF0) += move.x;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4) += move.y;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8) += move.z;
        }
    } else if (!isNine) {
        int16_t *src = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
        dir = mCollisionDetectorOffset;
        m.m[0][0] = src[0];
        m.m[0][1] = -src[1];
        m.m[0][2] = src[2];
        m.m[1][0] = -src[3];
        m.m[1][1] = src[4];
        m.m[1][2] = -src[5];
        m.m[2][0] = src[6];
        m.m[2][1] = -src[7];
        m.m[2][2] = src[8];
        vec.x = m.m[0][0];
        vec.y = m.m[1][0];
        vec.z = m.m[2][0];
        dir = vec;
        dir.y = 0;
        GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        scale = 0x23D;
        if (vec.y >= 0xFA) {
            t = iPositive(0x1000 - vec.y, isNine);
            scale = EGSMathFIXMul(0x23D, EGSMathFIXMul(t, t));
        }
        PhysicsGobjTriggerRotation(gobj, &vec.x, &dir.x, scale);
        m.m[0][0] = src[0];
        m.m[0][1] = -src[1];
        m.m[0][2] = src[2];
        m.m[1][0] = -src[3];
        m.m[1][1] = src[4];
        m.m[1][2] = -src[5];
        m.m[2][0] = src[6];
        m.m[2][1] = -src[7];
        m.m[2][2] = src[8];
        vec.x = m.m[0][2];
        vec.y = m.m[1][2];
        vec.z = m.m[2][2];
        dir = vec;
        dir.y = 0;
        GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        scale = 0x28F;
        if (vec.y >= 0xB3) {
            t = iPositive(0x1000 - vec.y, isNine);
            scale = EGSMathFIXMul(0x28F, EGSMathFIXMul(t, t));
        }
        PhysicsGobjTriggerRotation(gobj, &vec.x, &dir.x, scale);
        PhysicsGobjDampenRotation(gobj, 0x399);
    }
}

/* ===== iCollisionGobjBasicUpdate_PathLegUpdate (SF2 0x80091E2C) ===== */
/* iCollisionGobjBasicUpdate_PathLegUpdate: SYPHON.MAP name. Rebuilds a path leg's surface plane from its two
 * end points (vertical legs get an up normal at the lower end, others the normal of the leg and its
 * horizontal perpendicular, anchored at the end nearer the reference point), stores the normalised XZ
 * direction and length, and optionally re-tests the leg's box against the plane.
 * Port of the matched SF3 routine (SF3 src/recovered/sf3_segment_plane_update.c) re-targeted to SF2. */
typedef struct { int32_t vx, vy, vz, pad; } SfPlV; typedef struct { SfPlV pt; SfPlV n; } SfPlPlane; typedef struct { uint8_t pad[0x78]; SfPlPlane pl; } SfPlSurf; typedef struct { uint8_t pad[0x158]; SfPlSurf *surf; } SfPlOwner; typedef struct { uint8_t pad[0x40]; uint32_t f0 : 1; uint32_t hit : 1; uint32_t f2 : 4; uint32_t moving : 1; uint32_t f7 : 25; SfPlV a; SfPlV b; int32_t len; SfPlV dir; uint8_t pad78[0x174 - 0x78]; uint8_t box[4]; } SfPlSeg; extern SfPlV sfPlUp __asm__("D_8010AA70"); void sfPlOuter(SfPlV *a, SfPlV *b, SfPlV *out) __asm__("OuterProduct0"); void sfPlNormal(SfPlV *in, SfPlV *out) __asm__("GTEMath_VectorNormal"); void sfPlDist(SfPlV *a, SfPlV *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point"); void sfPlModulus(SfPlV *v, int32_t *out) __asm__("EGSMath_VectorModulus"); int32_t sfPlDiv(int32_t a, int32_t b) __asm__("EGSMathFIXDiv"); int32_t sfPlBoxTest(SfPlV *n, void *box) __asm__("ShadowCalculateProjectionMatrix"); void iCollisionGobjBasicUpdate_PathLegUpdate(void *unused, SfPlOwner *owner, SfPlSeg *seg, uint8_t test, SfPlV *ref)
{
#define setVector(v, _x, _y, _z) (v)->vx = _x, (v)->vy = _y, (v)->vz = _z
    SfPlV a;
    SfPlV b;
    SfPlPlane pl;
    SfPlV dir;
    SfPlV d;
    SfPlV t;
    int32_t da;
    int32_t db;
    int32_t y;
    int32_t len;
    SfPlSurf *s;

    a = seg->a;
    b = seg->b;
    d.vx = b.vx - a.vx;
    d.vy = b.vy - a.vy;
    d.vz = b.vz - a.vz;
    if (d.vx == 0 && d.vz == 0) {
        pl.n.vy = 0x1000;
        pl.n.vx = 0;
        pl.n.vz = 0;
        pl.pt.vx = a.vx;
        y = a.vy;
        if (b.vy < y)
            y = b.vy;
        pl.pt.vy = y;
        pl.pt.vz = a.vz;
    } else {
        t.vx = d.vz;
        t.vy = 0;
        t.vz = -d.vx;
        sfPlOuter(&d, &t, &pl.n);
        sfPlNormal(&pl.n, &pl.n);
        sfPlDist(&a, ref, &da);
        sfPlDist(&b, ref, &db);
        if (da <= db)
            pl.pt = a;
        else
            pl.pt = b;
    }
    dir.vx = d.vx;
    dir.vy = 0;
    dir.vz = d.vz;
    sfPlModulus(&dir, &len);
    if (len != 0) {
        setVector(&dir, sfPlDiv(dir.vx, len), dir.vy, sfPlDiv(dir.vz, len));
    } else {
        dir.vx = 0;
        dir.vy = 0;
        dir.vz = 0;
    }
    s = owner->surf;
    len <<= 12;
    s->pl = pl;
    seg->len = len;
    seg->dir = dir;
    seg->moving = 0;
    if (test) {
        SfPlV up;

        up = sfPlUp;
        seg->hit = sfPlBoxTest(pl.n.vy >= 0xB50 ? &pl.n : &up, seg->box);
    }
}
#undef setVector

/* ===== iCollisionGobjBasicUpdate_Floor (SF2 0x80093530) ===== */
/* iCollisionGobjBasicUpdate_Floor: SF2 prototype SYPHON.MAP name (SF2 0x8008E978, same 0x5B0-byte size,
 * immediately before CollisionGobjBasicUpdate_Floor, which calls it). Fresh C (no SF1/SF2 source).
 * Clears the floor-contact flags, measures the penetration of the collision point below the floor
 * height at +0x106 (with overflow guards), pushes the object up, sets the contact flags, registers a
 * landing shake and applies floor bounce/friction (the water case, kind 7, uses the 2/3 rebound),
 * then runs the position/velocity/rotation updates. Field names are guesses. */
typedef struct { int32_t vx, vy, vz, pad; } SfFlVec; extern SfFlVec mCollisionDetectorOffset; extern void *memset(void *p, int32_t c, uint32_t n); extern int32_t EGSMathFIXMul(int32_t a, int32_t b); extern void CollisionGobjRegisterShake(uint8_t *gobj, int32_t *force, int32_t threshold); extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b); extern void MovementGobjUpdateVelocity(uint8_t *gobj, int32_t a, int32_t b); extern void iCollisionGobjUpdateRotation(uint8_t *gobj); void iCollisionGobjBasicUpdate_Floor(uint8_t *gobj)
{
#define SfFlCOL(g) (*(uint8_t **)((g) + 0xC))
#define SfFlW(p, o) (*(int32_t *)((p) + (o)))
#define SfFlH(p, o) (*(int16_t *)((p) + (o)))
    uint8_t *c = SfFlCOL(gobj);
    SfFlVec push;
    SfFlVec pos;
    SfFlVec vel;
    SfFlVec acc;
    SfFlVec fric;
    SfFlVec force;
    SfFlVec tmp;
    int32_t k[3];
    int32_t damp;
    uint8_t water;

    push = mCollisionDetectorOffset;
    water = *(uint8_t *)(gobj + 0x26) == 7;
    SfFlW(SfFlCOL(gobj), 0x154) &= ~0x100000;
    SfFlW(SfFlCOL(gobj), 0x154) &= ~2;
    SfFlW(SfFlCOL(gobj), 0x154) &= ~0x40000;
    if (*(uint8_t *)(c + 0x102) == 6) {
        pos.vx = SfFlH(c, 0x108);
        pos.vy = SfFlH(c, 0x10A);
        pos.vz = SfFlH(c, 0x10C);
    } else
        pos = *(SfFlVec *)c;
    {
        int32_t t = SfFlH(c, 0x106) / 2 - pos.vy / 2 - SfFlW(c, 0x54) / 8192;
        if ((t < 0 ? -t : t) > 0x3FFFFFFE)
            goto end;
    }
    push.vy = (SfFlH(c, 0x106) - pos.vy) - SfFlW(c, 0x54) / 4096;
    if ((push.vy < 0 ? -push.vy : push.vy) > 0x7FFFE)
        goto end;
    push.vy <<= 12;
    if (push.vy < -0x4CC0)
        goto end;
    if (SfFlW(c, 0x54) >= 0 && !water)
        goto end;
    vel.vx = SfFlW(SfFlCOL(gobj), 0x60) + SfFlW(SfFlCOL(gobj), 0x70);
    vel.vy = SfFlW(SfFlCOL(gobj), 0x64) + SfFlW(SfFlCOL(gobj), 0x74);
    vel.vz = SfFlW(SfFlCOL(gobj), 0x68) + SfFlW(SfFlCOL(gobj), 0x78);
    if (vel.vy < 0 || water) {
        SfFlW(SfFlCOL(gobj), 0x154) |= 0x100000;
        SfFlW(SfFlCOL(gobj), 0x154) |= 2;
        SfFlW(SfFlCOL(gobj), 0x154) |= 0x40000;
    }
    if (!water) {
        SfFlW(c, 0x50) += push.vx;
        SfFlW(c, 0x54) += push.vy;
        SfFlW(c, 0x58) += push.vz;
    }
    if (water && push.vy <= 0x4CC0)
        goto end;
    if (!(SfFlW(SfFlCOL(gobj), 0x154) & 2))
        goto end;
    vel = mCollisionDetectorOffset;
    acc = *(SfFlVec *)(c + 0x60);
    fric = *(SfFlVec *)(c + 0x70);
    acc.vx += fric.vx;
    acc.vy += fric.vy;
    acc.vz += fric.vz;
    k[0] = SfFlH(c, 0x118);
    damp = SfFlH(c, 0x11A);
    memset(&tmp, 0, 16);
    tmp.vx = 0;
    tmp.vy = acc.vy;
    tmp.vz = 0;
    force = tmp;
    CollisionGobjRegisterShake(gobj, &force.vx, 0xCCC0);
    vel.vy = 0;
    if (!water) {
        if (acc.vy < 0)
            vel.vy = -acc.vy;
        if (k[0] != 0 && acc.vy < 0) {
            k[0] = EGSMathFIXMul(acc.vy, -k[0]);
            vel.vy += k[0];
        }
    } else if (k[0] != 0) {
        k[1] = EGSMathFIXMul(push.vy, k[0]);
        vel.vy += k[1];
        k[2] = EGSMathFIXMul(acc.vy + vel.vy, -k[0] * 2 / 3);
        vel.vy += k[2];
    } else if (acc.vy < 0)
        vel.vy = -acc.vy;
    if (damp != 0 && acc.vy < 0) {
        acc.vy = 0;
        fric.vx = EGSMathFIXMul(acc.vx, -damp);
        fric.vy = EGSMathFIXMul(acc.vy, -damp);
        fric.vz = EGSMathFIXMul(acc.vz, -damp);
        vel.vx += fric.vx;
        vel.vy += fric.vy;
        vel.vz += fric.vz;
    }
    SfFlW(c, 0x70) += vel.vx;
    SfFlW(c, 0x74) += vel.vy;
    SfFlW(c, 0x78) += vel.vz;
end:
    MovementGobjUpdatePosition(gobj, 1, 0);
    MovementGobjUpdateVelocity(gobj, 1, 0);
    iCollisionGobjUpdateRotation(gobj);
}
#undef SfFlCOL
#undef SfFlW
#undef SfFlH

/* ===== iFaceCollisionFirstPass_Camera (SF2 0x800B46BC) ===== */
/* SF3 MAIN 0x800B78EC (1320 bytes). iFaceCollisionFirstPass_Camera: SF2 prototype SYPHON.MAP name
 * (SF2 0x800AF2C0, same 0x528 size, just before GameCameraCollide as in the SF3 layout). Walks the face list,
 * flagging tris and quads whose vertices touch the camera box. The two in-box tests are nested auto inline
 * helpers (SF1 technique), which reproduce retail's inlining. Fresh C from the SF3 disassembly; Ported to SF2; rebuilds byte-exact against SF2 retail. */
typedef struct { int32_t x, y, z, pad; } SfCmBoxVec; typedef struct { SfCmBoxVec min, max; } SfCmBox; typedef struct { int16_t vx, vy, vz, pad; } SfCmFaceVert; typedef struct SfCmFace { uint8_t pad0[4]; struct SfCmFace *next; uint8_t pad8[0x12]; uint16_t flags; int32_t type; SfCmFaceVert *v[4]; } SfCmFace; void iFaceCollisionFirstPass_Camera(SfCmBox *src, SfCmFace *list)
{
    SfCmFace *face;
    SfCmBox box;
    SfCmFaceVert *v[4];
    SfCmBox *b;

    auto inline int16_t iTriInBox(SfCmBox *b, SfCmFaceVert **p)
    {
        if (p[0]->vy < b->min.y && p[1]->vy < b->min.y && p[2]->vy < b->min.y)
            return 0;
        if (b->max.y < p[0]->vy && b->max.y < p[1]->vy && b->max.y < p[2]->vy)
            return 0;
        if (p[0]->vx < b->min.x && p[1]->vx < b->min.x && p[2]->vx < b->min.x)
            return 0;
        if (b->max.x < p[0]->vx && b->max.x < p[1]->vx && b->max.x < p[2]->vx)
            return 0;
        if (p[0]->vz < b->min.z && p[1]->vz < b->min.z && p[2]->vz < b->min.z)
            return 0;
        if (b->max.z < p[0]->vz && b->max.z < p[1]->vz && b->max.z < p[2]->vz)
            return 0;
        return 1;
    }
    auto inline int16_t iQuadInBox(SfCmBox *b, SfCmFaceVert **p)
    {
        if (p[0]->vy < b->min.y && p[1]->vy < b->min.y && p[2]->vy < b->min.y && p[3]->vy < b->min.y)
            return 0;
        if (b->max.y < p[0]->vy && b->max.y < p[1]->vy && b->max.y < p[2]->vy && b->max.y < p[3]->vy)
            return 0;
        if (p[0]->vx < b->min.x && p[1]->vx < b->min.x && p[2]->vx < b->min.x && p[3]->vx < b->min.x)
            return 0;
        if (b->max.x < p[0]->vx && b->max.x < p[1]->vx && b->max.x < p[2]->vx && b->max.x < p[3]->vx)
            return 0;
        if (p[0]->vz < b->min.z && p[1]->vz < b->min.z && p[2]->vz < b->min.z && p[3]->vz < b->min.z)
            return 0;
        if (b->max.z < p[0]->vz && b->max.z < p[1]->vz && b->max.z < p[2]->vz && b->max.z < p[3]->vz)
            return 0;
        return 1;
    }

    box = *src;
    for (face = list; face != ((void *)0); face = face->next) {
        uint16_t *flags;
        uint8_t hit;

        b = &box;
        v[0] = face->v[0];
        v[1] = face->v[1];
        v[2] = face->v[2];
        flags = &face->flags;
        if (face->type == 3) {
            hit = iTriInBox(b, v);
        } else if (face->type == 4) {
            v[3] = face->v[3];
            hit = iQuadInBox(b, v);
        } else {
            hit = 0;
        }
        if (hit)
            *flags |= 2;
    }
}

/* ===== iCollisionGetIntersectSphere2FacePlane (SF2 0x800B5728) ===== */
/* iCollisionGetIntersectSphere2FacePlane: SYPHON.MAP name. Intersects a moving sphere with a collision
 * face's plane, flips the facing when the sphere is behind a two-sided face, and records the contact point.
 * Port of the matched SF3 routine (SF3 src/recovered/i_collision_get_intersect_sphere2_face_plane.c)
 * re-targeted to SF2. */
void iCollisionGetIntersectSphere2FacePlane(uint8_t *data)
{
#define TOGGLE4(f) ((f) = ((f) & ~0x10) | ((((f) >> 4) & 1) ^ 1) << 4)
    typedef struct { int32_t vx, vy, vz, pad; } V;
    typedef struct {
        int32_t point[3];
        uint8_t pad_0c[4];
        int32_t radius_10;
        int32_t position[3];
        uint8_t pad_20[4];
        uint8_t *face_24;
        int32_t above_28;
        int32_t below_2c;
        uint8_t pad_30[8];
        uint32_t flags_38;
        int32_t dist_3c;
        int32_t center_40;
        int32_t out_44[3];
    } Info;
    Info *info = (Info *)data;
    V n, c, rel, tmp, sum;
    int32_t d0, d1;
    int32_t *pd0 = &d0, *pd1 = &d1;
    int32_t r, i, t;
    uint32_t flags;

    info->flags_38 &= ~8;
    info->flags_38 &= ~0x10;
    n.vx = (*(int16_t **)(info->face_24 + 8))[0];
    n.vy = (*(int16_t **)(info->face_24 + 8))[1];
    n.vz = (*(int16_t **)(info->face_24 + 8))[2];
    c.vx = info->position[0] / 4096;
    c.vy = info->position[1] / 4096;
    c.vz = info->position[2] / 4096;
    rel.vx = info->point[0] - (*(int16_t **)(info->face_24 + 0x18))[0];
    rel.vy = info->point[1] - (*(int16_t **)(info->face_24 + 0x18))[1];
    rel.vz = info->point[2] - (*(int16_t **)(info->face_24 + 0x18))[2];
    d0 = -(c.vx * n.vx + c.vy * n.vy + c.vz * n.vz);
    d1 = rel.vx * n.vx + rel.vy * n.vy + rel.vz * n.vz;
    rel.vx <<= 12;
    rel.vy <<= 12;
    rel.vz <<= 12;
    r = *(int32_t *)(data + 0x10) << 12;
    flags = info->flags_38;
    if (!(flags & 1)) {
        if ((flags & 2) || d0 >= 0) {
            if (d1 - d0 - r <= info->above_28 && d1 >= -info->below_2c)
                info->flags_38 = flags | 8;
        }
    } else {
        if (d1 < 0) {
            d0 = -d0;
            d1 = -d1;
            ((struct { uint32_t lo : 4; uint32_t b4 : 1; uint32_t hi : 27; } *)&info->flags_38)->b4 ^= 1;
        }
        for (i = 0; i < 2; i++) {
            flags = info->flags_38;
            if ((flags & 2) || d0 >= 0) {
                if (d1 - d0 - r <= info->above_28 && d1 >= -info->below_2c) {
                    info->flags_38 = flags | 8;
                    break;
                }
            }
            d0 = -d0;
            d1 = -d1;
            ((struct { uint32_t lo : 4; uint32_t b4 : 1; uint32_t hi : 27; } *)&info->flags_38)->b4 ^= 1;
        }
    }
    if (info->flags_38 & 8) {
        info->dist_3c = d1;
        info->center_40 = d0;
        if (d0 == 0 || (info->flags_38 & 4)) {
            tmp.vx = EGSMathFIXMul(n.vx, d0 - d1);
            tmp.vy = EGSMathFIXMul(n.vy, d0 - d1);
            tmp.vz = EGSMathFIXMul(n.vz, d0 - d1);
            sum.vx = info->position[0] + tmp.vx;
            sum.vy = info->position[1] + tmp.vy;
            sum.vz = info->position[2] + tmp.vz;
        } else {
            V a, b;

            a.vx = EGSMathFIXMul(n.vx, -r);
            a.vy = EGSMathFIXMul(n.vy, -r);
            a.vz = EGSMathFIXMul(n.vz, -r);
            {
                int32_t *scale_p = &t;
                *scale_p = EGSMathFIXDiv(d1 - r, d0);
            }
            {
                int32_t *out = &b.vx;
                out[0] = EGSMathFIXMul(info->position[0], t);
                out[1] = EGSMathFIXMul(info->position[1], t);
                out[2] = EGSMathFIXMul(info->position[2], t);
            }
            sum.vx = a.vx + b.vx;
            sum.vy = a.vy + b.vy;
            sum.vz = a.vz + b.vz;
        }
        info->out_44[0] = rel.vx + sum.vx;
        info->out_44[1] = rel.vy + sum.vy;
        info->out_44[2] = rel.vz + sum.vz;
    }
}
#undef TOGGLE4

/* ===== iFaceCollisionFirstPass_Human (SF2 0x800B6F08) ===== */
/* SF3 MAIN 0x800BA114, 1984 bytes (0x7C0): iFaceCollisionFirstPass_Human.
 * Name and size align with SF2 SYPHON.MAP 0x800B1890 iFaceCollisionFirstPass_Human; fresh C.
 * Sibling of iFaceCollisionFirstPass_Camera (0x800B78EC): marks faces whose bounds
 * overlap the box (bit 2), plus bit 8 when any vertex is at/below `top` and bit 4
 * when any vertex is at/above `bottom`. Faces owned by a moving gobj (index field)
 * are tested against the box shifted by -(gobj->c->pos / 4096).
 * Frame layout: retail shares sp+0x50 between the shift vector and the vertex
 * array, so both are sibling-block locals; the tri/quad tests are the same GNU
 * nested `auto inline` helpers as the Camera sibling. The face index uses the
 * repo's (uint32_t)(x << 18) >> 22 idiom for the 10-bit field.
 */
typedef struct { int32_t x, y, z, pad; } SfHmBoxVec; typedef struct { SfHmBoxVec min, max; } SfHmBox; typedef struct { int16_t vx, vy, vz, pad; } SfHmFaceVert; typedef struct { uint8_t pad0[0x12]; uint16_t flags; /* bits 4..13: 1-based gobj index (0 = static) */ int32_t type; SfHmFaceVert *v[4]; } SfHmPoly; typedef struct SfHmFace { uint8_t pad0[4]; struct SfHmFace *next; SfHmPoly poly; } SfHmFace; void iFaceCollisionFirstPass_Human(SfHmBox *src, SfHmFace *list, int32_t top, int32_t bottom)
{
    SfHmFace *face;
    SfHmBox box;
    SfHmBox moved;
    SfHmBox *b;
    int32_t prev;
    int32_t idx;

    auto inline int16_t iTriInBox(SfHmBox *b, SfHmFaceVert **p)
    {
        if (p[0]->vy < b->min.y && p[1]->vy < b->min.y && p[2]->vy < b->min.y)
            return 0;
        if (b->max.y < p[0]->vy && b->max.y < p[1]->vy && b->max.y < p[2]->vy)
            return 0;
        if (p[0]->vx < b->min.x && p[1]->vx < b->min.x && p[2]->vx < b->min.x)
            return 0;
        if (b->max.x < p[0]->vx && b->max.x < p[1]->vx && b->max.x < p[2]->vx)
            return 0;
        if (p[0]->vz < b->min.z && p[1]->vz < b->min.z && p[2]->vz < b->min.z)
            return 0;
        if (b->max.z < p[0]->vz && b->max.z < p[1]->vz && b->max.z < p[2]->vz)
            return 0;
        return 1;
    }
    auto inline int16_t iQuadInBox(SfHmBox *b, SfHmFaceVert **p)
    {
        if (p[0]->vy < b->min.y && p[1]->vy < b->min.y && p[2]->vy < b->min.y && p[3]->vy < b->min.y)
            return 0;
        if (b->max.y < p[0]->vy && b->max.y < p[1]->vy && b->max.y < p[2]->vy && b->max.y < p[3]->vy)
            return 0;
        if (p[0]->vx < b->min.x && p[1]->vx < b->min.x && p[2]->vx < b->min.x && p[3]->vx < b->min.x)
            return 0;
        if (b->max.x < p[0]->vx && b->max.x < p[1]->vx && b->max.x < p[2]->vx && b->max.x < p[3]->vx)
            return 0;
        if (p[0]->vz < b->min.z && p[1]->vz < b->min.z && p[2]->vz < b->min.z && p[3]->vz < b->min.z)
            return 0;
        if (b->max.z < p[0]->vz && b->max.z < p[1]->vz && b->max.z < p[2]->vz && b->max.z < p[3]->vz)
            return 0;
        return 1;
    }
    prev = -1;
    box = *src;
    b = &box;
    for (face = list; face != ((void *)0); face = face->next) {
        SfHmPoly *poly;
        uint16_t *flags;

        poly = &face->poly;
        flags = &poly->flags;
        idx = ((uint32_t)(*flags << 18) >> 22) - 1;
        if (idx != prev) {
            b = &box;
            if (idx >= 0) {
                uint8_t *g = (uint8_t *)gGobjArray[idx];
                if (*(uint8_t **)(g + 0xC) != ((void *)0)) {
                    SfHmBoxVec off;

                    moved = box;
                    off = *(SfHmBoxVec *)(*(uint8_t **)(g + 0xC) + 0x10);
                    off.x /= 4096;
                    off.y /= 4096;
                    off.z /= 4096;
                    off.x = -off.x;
                    off.y = -off.y;
                    off.z = -off.z;
                    iCollisionAugmentBox(&off.x, (uint32_t *)&moved);
                    b = &moved;
                }
            }
        }
        prev = idx;
        {
            SfHmFaceVert *v[4];
            uint8_t hit;

            v[0] = poly->v[0];
            v[1] = poly->v[1];
            v[2] = poly->v[2];
            if (poly->type == 3)
                hit = iTriInBox(b, v);
            else if (poly->type == 4) {
                v[3] = poly->v[3];
                hit = iQuadInBox(b, v);
            } else
                hit = 0;
            if (hit) {
                SfHmFaceVert **p;
                int32_t type;

                type = poly->type;
                *flags |= 2;
                p = poly->v;
                if (!(top < poly->v[0]->vy && top < poly->v[1]->vy && top < poly->v[2]->vy
                      && (type != 4 || top < poly->v[3]->vy)))
                    *flags |= 8;
                if (!(p[0]->vy < bottom && p[1]->vy < bottom && p[2]->vy < bottom
                      && (type != 4 || p[3]->vy < bottom)))
                    *flags |= 4;
            }
        }
    }
}

/* ===== UpdateScenery (SF2 0x800C2EBC) ===== */
/* UpdateScenery: SYPHON.MAP name. Per-frame train-level scenery update: queues new scenery models for
 * the slots entering range (tunnel kinds override the random master anim), places each visible slot's
 * anim along the track, posts the tunnel warning messages, removes anims that left range, advances the
 * track offset, then picks the collide XZ setting and clamps the player's frame position.
 * Port of the matched SF3 routine (SF3 src/recovered/update_scenery.c) re-targeted to SF2. */
void UpdateScenery(void)
{
    typedef struct { int32_t x, y, z, w; } SfUsV4;
    extern uint8_t *gPlayerInfo;
    extern uint8_t **sfUsGobjs __asm__("gGobjArray");
    extern int32_t gTrackOffset;
    extern int32_t gTrackBase;
    extern int32_t sfUsRange __asm__("D_8011F384");
    extern uint16_t gSceneryCount;
    extern uint16_t gSceneryMasterAnimCount;
    extern uint16_t gTunnelMode;
    extern uint16_t gTunnelCount;
    extern uint8_t mSceneryResetByte;
    extern int32_t sfUsLastActive __asm__("D_8011F38C");
    extern uint8_t sfUsNeedsInit __asm__("D_8011F390");
    extern int32_t gTrainSpeed;
    extern uint8_t *mSceneryKindModels[];
    extern uint8_t *gSceneryMasterAnims[];
    extern uint8_t *sfUsSlotModels[] __asm__("D_8013CBD0");
    extern uint8_t *gSceneryAnims[];
    extern uint8_t *gLevData;
    extern void InitScenery(void);
    extern void EGSDisplayAddAnim(void *cam, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(void *cam, uint8_t *anim);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *gobj, int a, int b, int c);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    uint8_t *player = gPlayerInfo;
    uint8_t warnB = 0;
    uint8_t warnA = 0;
    SfUsV4 cpos;
    SfUsV4 pos;
    uint8_t *cam;
    uint8_t *anim;
    uint8_t *model;
    uint8_t *gobj;
    int32_t dist;
    int32_t first, last, i, n, z, px;
    int32_t offset, base;
    uint16_t mode;

    if (player == 0)
        return;
    pos = **(SfUsV4 **)(player + 0xC);
    px = pos.x;
    if (sfUsNeedsInit) {
        sfUsNeedsInit = 0;
        InitScenery();
    }
    cam = *(uint8_t **)gCameraArray;
    offset = gTrackOffset;
    base = gTrackBase;
    dist = base - (*(int32_t *)(cam + 0x14) - offset);
    first = (dist - sfUsRange + 5500) / 11364;
    last = (dist + sfUsRange + 5500) / 11364;
    cpos.x = *(int32_t *)(cam + 0x14);
    cpos.y = *(int32_t *)(cam + 0x18);
    cpos.z = *(int32_t *)(cam + 0x1C);
    cpos.y = -cpos.y;
    if (gSceneryCount <= last) for (i = gSceneryCount; i <= last; i++) {
        model = gSceneryMasterAnims[rand() % gSceneryMasterAnimCount];
        mode = gTunnelMode;
        if (mode != 0) {
            model = mSceneryKindModels[mode];
            if (mode == 2) {
                if (gTunnelCount-- == 0)
                    gTunnelMode++;
            } else {
                gTunnelMode = (mode + 1) % 4;
            }
        }
        sfUsSlotModels[gSceneryCount++ & 7] = model;
    }
    i = first;
    z = base + offset - i * 11364;
    for (n = 0; i <= last; i++, n++, z -= 11236) {
        anim = gSceneryAnims[n];
        *(uint8_t **)(anim + 0x10) = sfUsSlotModels[i & 7];
        *(int32_t *)(*(uint8_t **)(anim + 0xC) + 0x14) = z;
        if ((*(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) & 0x80000) && z >= px && z - 11364 <= px) {
            if (*(uint8_t **)(anim + 0x10) == mSceneryKindModels[3])
                warnA = 1;
            else
                warnB = 1;
        }
        if (*(int32_t *)anim == 0) {
            gobj = sfUsGobjs[*(uint16_t *)(anim + 0x14) & 0x3FF];
            EGSDisplayAddAnim(gCameraArray, anim);
            CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
        }
    }
    if (warnA) {
        if (mSceneryResetByte) {
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x270000, 0, 0, 0);
            mSceneryResetByte = 0;
        }
    } else if (warnB) {
        if (!mSceneryResetByte) {
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x230000, 0, 0, 0);
            mSceneryResetByte = 1;
        }
    }
    if (n < sfUsLastActive) for (i = n; i < sfUsLastActive; i++) {
        EGSDisplayDeleteAnim(gCameraArray, gSceneryAnims[i]);
        CobjRemoveBulletCollisionBoxGobj(sfUsGobjs[*(uint16_t *)(gSceneryAnims[i] + 0x14) & 0x3FF]);
    }
    sfUsLastActive = n;
    gTrackOffset += gTrainSpeed;
    if (pos.y < -147 || (pos.z < 0 ? -pos.z : pos.z) >= 0x120)
        EGSDisplaySetCollideXZ(0x320, 0x1C0);
    else
        EGSDisplaySetCollideXZ(*(int16_t *)(gLevData + 0x4E), *(int16_t *)(gLevData + 0x50));
    {
        int32_t x = pos.x;
        if ((x < 0 ? -x : x) >= 0x7C00) {
            if (x > 0)
                x = 1;
            else
                x = x >> 31;
            pos.x = x * 0x7BFF;
            *(SfUsV4 *)(*(uint8_t **)(player + 0xC) + 0x40) = pos;
        }
    }
}

/* 0x80038DD0: CAMERAObjDispatch (SF2 SYPHON.MAP order iGameCamFadeEndCB, iEndScriptedCam, CAMERAObjDispatch).
   Scripted-camera object messages: 16 starts the cut (or a fade first when the object asks for one), 9 runs the
   path until the camera settles and any quip ends, 17/43 end it, 2 sets the object up. */
void CAMERAObjDispatch(uint8_t *message)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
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
        (bits_[word_] & mask_) != 0; \
    })
#define NEAR(a, b) ((a) - (b) >= -1 && (a) - (b) <= 1)
    typedef struct SfCoVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfCoVec;
    typedef struct SfCoParam { int32_t mode; int32_t pad04; SfCoVec value; uint8_t pad18[32]; SfCoVec target; } SfCoParam;
    typedef struct SfCoCtl { uint8_t pad[0x3D0]; SfCoParam eye; } SfCoCtl;
    typedef struct SfCoHealth { uint8_t pad[8]; int16_t hp; } SfCoHealth;
    typedef struct SfCoAnim { uint8_t pad[12]; uint8_t *frame; int32_t unk10; } SfCoAnim;
    typedef struct SfCoObj {
        uint8_t scripted; uint8_t pad01; int16_t id; int32_t partner; SfCoAnim *anim; uint8_t pad0c[12];
        SfCoHealth *health; uint8_t pad1c[10]; uint8_t unk26; uint8_t flags27;
    } SfCoObj;
    typedef struct SfCoInfo {
        int32_t pad00; uint8_t matrix[32]; int32_t unk24; uint8_t pad28[2]; uint8_t type; uint8_t pad2b[5];
        int32_t ref; uint8_t pad34[20]; int16_t other; int16_t fade;
    } SfCoInfo;
    typedef struct SfCoIface { uint8_t pad[20]; uint8_t busy; } SfCoIface;
    typedef struct SfCoState { uint8_t pad[0xDC]; SfCoIface *iface; uint8_t pad2[0x204 - 0xE0]; int32_t sniper; } SfCoState;
    typedef struct SfCoPlayer {
        uint8_t pad00[2]; int16_t id; uint8_t pad04[12]; void *flags; uint8_t pad14[4]; SfCoHealth *health;
        uint8_t pad1c[4]; SfCoState *state;
    } SfCoPlayer;
    typedef struct SfCoCam {
        uint8_t pad[0xA4]; SfCoCtl *ctl; uint8_t pad2[0x1534 - 0xA8]; SfCoObj *obj; SfCoObj *target;
        uint8_t pad3[0x1CF2 - 0x153C]; int16_t point;
    } SfCoCam;
    typedef struct SfCoMsg { uint16_t id; uint16_t priority; int32_t from; int32_t to; } SfCoMsg;
    extern SfCoObj **sfCo_gGobjArray __asm__("gGobjArray");
    extern SfCoInfo *sfCo_gameObjectsInfo __asm__("gameObjectsInfo");
    extern SfCoPlayer *sfCo_gPlayerInfo __asm__("gPlayerInfo");
    extern SfCoPlayer *sfCo_sf_gPlayer2Info __asm__("sf_gPlayer2Info");
    extern SfCoCam *sfCo_gPlayerCameraF8 __asm__("gPlayerCameraF8");
    extern uint8_t sfCo_gMissionFailed __asm__("gMissionFailed");
    extern uint8_t sfCo_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern uint8_t sfCo_sf_sys_demo_flag_8011F684 __asm__("sf_sys_demo_flag_8011F684");
    extern uint8_t sfCo_sf_camera_fade_flag_8011f650 __asm__("sf_camera_fade_flag_8011f650");
    extern int32_t sfCo_mScriptedCamInUse __asm__("mScriptedCamInUse");
    extern int32_t sfCo_mFadeGobjID __asm__("mFadeGobjID");
    extern uint8_t sfCo_mFadeCameraFlag __asm__("mFadeCameraFlag");
    extern int32_t sfCo_mStartCamID __asm__("mStartCamID");
    extern void sfCo_iGameCamFadeStartCB(void) __asm__("iGameCamFadeStartCB");
    extern void sfCo_iEndScriptedCam(SfCoObj *gobj, uint8_t flag) __asm__("iEndScriptedCam");
    extern void sfCo_PlayerCleanupBeforeNastiness(SfCoPlayer *player) __asm__("PlayerCleanupBeforeNastiness");
    extern void sfCo_CASRequestAction(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfCo_InterfaceSetMode(int32_t a, int32_t mode) __asm__("InterfaceSetMode");
    extern void sfCo_InterfaceSetDoneCallback(int32_t a, void (*cb)(void)) __asm__("InterfaceSetDoneCallback");
    extern void sfCo_InterfaceForceOff(int32_t a, int32_t b) __asm__("InterfaceForceOff");
    extern void sfCo_UseRemoveUseStringsForScriptCamBegin(int32_t id) __asm__("UseRemoveUseStringsForScriptCamBegin");
    extern void sfCo_JoystickSetCamtrollerModeScripted(SfCoPlayer *player, int32_t on, SfCoObj *obj, SfCoObj *target, int32_t mode) __asm__("JoystickSetCamtrollerModeScripted");
    extern void sfCo_iGameCameraScriptedCamSetupPath(SfCoCam *cam, int32_t a, int32_t reset, int32_t point) __asm__("iGameCameraScriptedCamSetupPath");
    extern uint8_t sfCo_sf_func_800386EC(SfCoCam *cam) __asm__("sf_func_800386EC");
    extern void sfCo_GameCameraGetCurrentPosition(SfCoCam *cam, SfCoVec *out) __asm__("GameCameraGetCurrentPosition");
    extern void sfCo_GameCameraGetTargetPosition(SfCoCam *cam, SfCoVec *out) __asm__("GameCameraGetTargetPosition");
    extern uint8_t sfCo_SysSoundIsXAPlaying(void) __asm__("SysSoundIsXAPlaying");
    extern void sfCo_SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern SfCoAnim *sfCo_EGSMemMalloc(int32_t size) __asm__("EGSMemMalloc");
    extern void sfCo_EGSFrameCreate(uint8_t **frame) __asm__("EGSFrameCreate");
    extern void sfCo_EGSFrameSetMatrix(uint8_t *frame, int32_t ref, uint8_t *matrix) __asm__("EGSFrameSetMatrix");
    extern void sfCo_PathSetupEX_NoMoveInfo(SfCoObj *gobj, int32_t move) __asm__("PathSetupEX_NoMoveInfo");
    SfCoPlayer *player = sfCo_gPlayerInfo;
    SfCoCam *cam = sfCo_gPlayerCameraF8;
    SfCoObj *gobj = sfCo_gGobjArray[((SfCoMsg *)message)->to];
    SfCoObj *target;
    SfCoInfo *info;
    SfCoInfo *infos;
    int32_t ref;
    int32_t ref2;
    int32_t other;
    int32_t other2;
    uint8_t ok;
    uint8_t dead;
    /* Retail keeps this never-set flag in s4 and tests it once in case 2. The register hint plus the empty
       asm use below keep it a live s4 value rather than a folded constant; neither emits an instruction. */
    register uint8_t noMove __asm__("$20") = 0;
    SfCoVec pos;
    SfCoVec tgt;
    SfCoVec eye;
    SfCoVec eyeTarget;

    switch (((SfCoMsg *)message)->id) {
    case 16:
        if (player->health->hp == -1 || sfCo_gMissionFailed != 0) {
            break;
        }
        if (sfCo_gameObjectsInfo[gobj->id].type != 0x4C || gobj->health->hp <= 0 || sfCo_sf_sys_demo_flag_8011F684 != 0) {
            if (gobj->health->hp == -1) {
                sfCo_iEndScriptedCam(gobj, 1);
            }
            break;
        }
        sfCo_PlayerCleanupBeforeNastiness(sfCo_gPlayerInfo);
        if (sfCo_gMultiPlayerFlag != 0) {
            sfCo_PlayerCleanupBeforeNastiness(sfCo_sf_gPlayer2Info);
        }
        if (player->state->sniper != 0) {
            sfCo_CASRequestAction(sfCo_gPlayerInfo->id, 14);
            if (sfCo_gMultiPlayerFlag != 0) {
                sfCo_CASRequestAction(sfCo_sf_gPlayer2Info->id, 14);
            }
        }
        sfCo_CASRequestAction(player->id, 44);
        if (BIT_ARRAY_TEST(player->flags, 20)) {
            sfCo_CASRequestAction(player->id, 12);
        }
        if (sfCo_gameObjectsInfo[gobj->id].fade == 10 && sfCo_mFadeGobjID == -1) {
            player->state->iface->busy = 1;
            sfCo_InterfaceSetMode(0, 11);
            sfCo_InterfaceSetDoneCallback(0, sfCo_iGameCamFadeStartCB);
            sfCo_mFadeCameraFlag = 1;
            sfCo_mFadeGobjID = gobj->id;
            break;
        }
        sfCo_mScriptedCamInUse = 1;
        sfCo_UseRemoveUseStringsForScriptCamBegin(player->id);
        gobj->partner = 0;
        if (sfCo_mStartCamID == -1) {
            sfCo_mStartCamID = gobj->id;
        }
        infos = sfCo_gameObjectsInfo;
        ref = infos[gobj->id].ref;
        if (ref == -1 || infos[ref].type == 0x4C) {
            other = infos[gobj->id].other;
            if (infos[ref].type == 0x4C) {
                gobj->partner = ref;
            }
            if (other != -1) {
                target = sfCo_gGobjArray[other];
            } else {
                target = gobj;
            }
        } else {
            target = sfCo_gGobjArray[ref];
            if (infos[ref].type == 0x4D) {
                ref2 = infos[ref].ref;
                other2 = infos[ref].other;
                if (ref2 != -1) {
                    if (infos[ref2].type == 0x4C) {
                        gobj->partner = ref2;
                    }
                    if (sfCo_gameObjectsInfo[ref2].type != 0x4C) {
                        target = sfCo_gGobjArray[ref2];
                        goto setmode;
                    }
                }
                if (other2 != -1) {
                    target = sfCo_gGobjArray[other2];
                }
            }
        }
    setmode:
        sfCo_JoystickSetCamtrollerModeScripted(player, 1, gobj, target, 1);
        cam->obj = gobj;
        cam->target = target;
        sfCo_iGameCameraScriptedCamSetupPath(cam, 0, gobj->scripted == 0, 0);
        if (gobj->scripted == 0) {
            sfCo_InterfaceForceOff(0, 0);
            sfCo_InterfaceSetMode(0, 10);
        }
        /* fall through */
    case 9:
        ok = 1;
        if (gobj->health->hp > 0) {
            if (gobj->scripted == 0) {
                sfCo_iGameCameraScriptedCamSetupPath(cam, 0, 1, cam->point);
            }
            ok = sfCo_sf_func_800386EC(cam);
            dead = 0;
        } else {
            dead = 1;
        }
        sfCo_GameCameraGetCurrentPosition(cam, &pos);
        sfCo_GameCameraGetTargetPosition(cam, &tgt);
        if (cam->ctl->eye.mode == 0) {
            eye.x = cam->ctl->eye.value.x;
        } else {
            eye = cam->ctl->eye.value;
        }
        if (cam->ctl->eye.mode == 0) {
            eyeTarget.x = cam->ctl->eye.target.x;
        } else {
            eyeTarget = cam->ctl->eye.target;
        }
        if (ok && gobj->health->hp > 0
            && (gobj->scripted != 0
                || (NEAR(pos.x, tgt.x) && NEAR(pos.y, tgt.y) && NEAR(pos.z, tgt.z)
                    && NEAR(eye.x, eyeTarget.x) && NEAR(eye.y, eyeTarget.y) && NEAR(eye.z, eyeTarget.z)))
            && (gobj->partner != 0 || !sfCo_SysSoundIsXAPlaying())) {
            gobj->health->hp = 0;
        }
        if (sfCo_gPlayerInfo->health->hp > 0) {
            if (gobj->health->hp > 0) {
                sfCo_sf_camera_fade_flag_8011f650 = 1;
                sfCo_SysPostMessage(9, 4, gobj->id, gobj->id, 0, 0, 0, 0);
            } else {
                sfCo_sf_camera_fade_flag_8011f650 = 0;
                if (gobj->partner != 0 && gobj->health->hp == 0) {
                    if (gobj->scripted != 0) {
                        uint8_t *partner = (uint8_t *)sfCo_gGobjArray[gobj->partner];

                        if (*partner == 0) {
                            *partner = 1;
                        }
                    }
                    sfCo_SysPostMessage(16, 4, gobj->partner, gobj->partner, 0, 0, 0, 0);
                } else {
                    sfCo_iEndScriptedCam(gobj, dead);
                }
            }
        }
        break;
    case 17:
        sfCo_mStartCamID = -1;
        sfCo_sf_camera_fade_flag_8011f650 = 0;
        gobj->health->hp = -1;
        break;
    case 43:
        sfCo_sf_camera_fade_flag_8011f650 = 0;
        gobj->health->hp = -1;
        sfCo_SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)sfCo_mStartCamID | 0x120000, 0, 0, 0);
        sfCo_mStartCamID = -1;
        break;
    case 2:
        if (sfCo_gameObjectsInfo[gobj->id].type == 0x4C || sfCo_gameObjectsInfo[gobj->id].type == 0x4D) {
            sfCo_mFadeGobjID = -1;
            sfCo_mStartCamID = -1;
            sfCo_mFadeCameraFlag = 0;
            gobj->unk26 = 0;
            gobj->health->hp = 10;
            gobj->partner = 0;
            if (sfCo_gameObjectsInfo[gobj->id].fade != 0) {
                gobj->scripted = 1;
            } else {
                gobj->scripted = 0;
            }
            gobj->flags27 |= 2;
            gobj->anim = sfCo_EGSMemMalloc(28);
            gobj->anim->unk10 = 0;
            sfCo_EGSFrameCreate(&gobj->anim->frame);
            sfCo_gameObjectsInfo[gobj->id].unk24 = 0;
            sfCo_EGSFrameSetMatrix(gobj->anim->frame, 0, sfCo_gameObjectsInfo[gobj->id].matrix);
            sfCo_mScriptedCamInUse = 0;
            if (noMove == 0) {
                sfCo_PathSetupEX_NoMoveInfo(gobj, 1);
            } else {
                sfCo_PathSetupEX_NoMoveInfo(gobj, 0);
            }
            __asm__ __volatile__("" : : "r"(noMove));
        }
        break;
    }
#undef BIT_ARRAY_TEST
#undef NEAR
}

/* 0x80099018: GTELOSLoop (SYPHON.MAP name). Sector line-of-sight walk: clears the per-sector hit slots, normalises the ray,
   nudges the origin back along it (projection 500 when an ignore object other than the 666 sentinel is set and windows are
   off; projection 100 with a smaller nudge for an ignore object with flag -1), points the LOS frame along the ray, records
   the end point, takes the query's precomputed view-space Z and the far clip, then visits the query sector and each linked
   sector, testing each active terrain model's bounds against both ray ends or its rotated box and drawing the hit sector's
   LOS polygons (skipping far sectors on level 5 when D_8011F1C8 is set), before the object LOS passes and GTELOSFinish on
   the scratchpad stack. The finish call is one inline-asm block (stack switch, arguments, jal, restore) as in the SF1
   source; SF_LOAD_DELAY is the load-delay nop after the SP reload. */
void GTELOSLoop(void *query, uint8_t windows, uint8_t arg2)
{
    typedef struct SfGlVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfGlVec;
    typedef struct SfGlQuery {
        int16_t sector; uint8_t pad002[158]; void *ignore; int32_t flag; uint8_t pad0a8[4];
        SfGlVec origin; SfGlVec dir; uint8_t pad0cc[20]; int32_t endZ;
    } SfGlQuery;
    typedef struct SfGlRay { int32_t w[8]; } SfGlRay;
    typedef struct SfGlBounds {
        int32_t min_x; int32_t pad04; int32_t min_z; int32_t pad0c; int32_t max_x; int32_t pad14; int32_t max_z;
        int32_t pad1c; int32_t sector; uint8_t pad24[12]; uint8_t box[1];
    } SfGlBounds;
    typedef struct SfGlModel { int32_t active; uint8_t pad04[12]; SfGlBounds *bounds; } SfGlModel;
    typedef struct SfGlTerrSector { SfGlModel *model; uint8_t pad04[60]; } SfGlTerrSector;
    typedef struct SfGlHit { uint8_t pad00[72]; SfGlModel *owner; uint8_t pad4c[4]; } SfGlHit;
    typedef struct SfGlSectorHit { int32_t a; int32_t b; int32_t pad[2]; } SfGlSectorHit;
    typedef struct SfGlLevData { uint8_t pad00[144]; uint8_t links[1][16]; } SfGlLevData;
    typedef struct SfGlSectorInfo {
        int32_t info; uint8_t b4; uint8_t b5; uint8_t b6; uint8_t b7; uint8_t b8; uint8_t pad9[3]; int32_t wc; int32_t w10;
    } SfGlSectorInfo;
#ifdef SF_PS1_MATCHING
#define SF_GL_FINISH(q, w, f) __asm__ volatile(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\tmove $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\tjal GTELOSFinish\n\tlui $29, 0x1f80\n\tlw $29, 1020($29)" : : "r"(q), "r"(w), "r"(f) : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory")
#else
#define SF_GL_FINISH(q, w, f) sfGl_GTELOSFinish((q), (w), (f))
#endif
    extern uint32_t sfGl_losSectorHitCount __asm__("losSectorHitCount");
    extern int32_t sfGl_D_8011F1C4 __asm__("D_8011F1C4");
    extern uint8_t sfGl_D_8011F1C8 __asm__("D_8011F1C8");
    extern SfGlSectorHit sfGl_D_80135E94[] __asm__("D_80135E94");
    extern uint8_t sfGl_D_8013603C[] __asm__("D_8013603C");
    extern int16_t sfGl_losEndPointZ __asm__("losEndPointZ");
    extern int32_t sfGl_D_801360DC[3] __asm__("D_801360DC");
    extern void *sfGl_D_8011F948 __asm__("D_8011F948");
    extern uint8_t sfGl_D_801208A0[] __asm__("D_801208A0");
    extern int32_t sfGl_D_8011F634 __asm__("D_8011F634");
    extern int16_t sfGl_D_8011F95C __asm__("D_8011F95C");
    extern uint32_t sfGl_losHitCount __asm__("losHitCount");
    extern int16_t sfGl_D_8011F94C __asm__("D_8011F94C");
    extern int32_t sfGl_losRay[] __asm__("losRay");
    extern void *sfGl_losBlocker __asm__("losBlocker");
    extern uint8_t *sfGl_gLevData __asm__("gLevData");
    extern int32_t sfGl_gTerrSectorCount __asm__("gTerrSectorCount");
    extern uint8_t *sfGl_gTerrSector __asm__("gTerrSector");
    extern SfGlSectorInfo sfGl_D_80136028 __asm__("D_80136028");
    extern int32_t sfGl_D_80136100 __asm__("D_80136100");
    extern int16_t sfGl_D_8012B02C __asm__("D_8012B02C");
    extern SfGlHit sfGl_losHitArray[] __asm__("losHitArray");
    extern int32_t sfGl_LOSVectorNormal(void *v, void *out) __asm__("LOSVectorNormal");
    extern void sfGl_GsSetProjection(int32_t h) __asm__("GsSetProjection");
    extern void sfGl_EGSFrameSetPosition(void *frame, void *rel, void *pos) __asm__("EGSFrameSetPosition");
    extern void sfGl_EGSFrameSetOrientation(void *frame, void *rel, void *dir, int32_t roll) __asm__("EGSFrameSetOrientation");
    extern void sfGl_EGSDisplaySetAlternateViewpoint(void *frame) __asm__("EGSDisplaySetAlternateViewpoint");
    extern int32_t sfGl_LOSRotBoxV(void *box, int32_t dist, void *out, void *ray) __asm__("LOSRotBoxV");
    extern int32_t sfGl_EGSDisplaySectorNearestZ(SfGlBounds *bounds) __asm__("EGSDisplaySectorNearestZ");
    extern void sfGl_EGSDisplayLOSSectorPolys(int32_t sector, uint8_t steep, uint8_t arg2, int16_t dist) __asm__("EGSDisplayLOSSectorPolys");
    extern void sfGl_GTELOSFinish(void *query, uint8_t windows, uint8_t flags) __asm__("GTELOSFinish");
    extern void sfGl_GobjLOSLoop(void *query, int32_t kind, int32_t flag) __asm__("GobjLOSLoop");
#define Q ((SfGlQuery *)query)
    SfGlVec normal;
    void *ignore;
    int32_t flag;
    int32_t endZ;
    int32_t far;
    SfGlVec *origin;
    uint8_t *link;
    int32_t i;
    int32_t sector;
    int32_t skip;
    SfGlModel *model;
    SfGlBounds *b;
    SfGlHit *hit;
    int32_t ox;
    int32_t oz;
    int32_t ex;
    int32_t ez;
    uint8_t steep = 0;

    origin = &Q->origin;
    ignore = Q->ignore;
    flag = Q->flag;
    endZ = Q->endZ;
    sfGl_losSectorHitCount = 0;
    sfGl_D_8011F1C4 = 0;
    for (i = 0; i < 20; i++) {
        sfGl_D_80135E94[i].a = 0;
        sfGl_D_80135E94[i].b = 0;
    }
    sfGl_LOSVectorNormal(&origin[1], &normal);
    if (ignore != 0 && ignore != (void *)666 && windows == 0) {
        origin->x -= (normal.x >> 6) + (normal.x >> 8);
        origin->y -= (normal.y >> 6) + (normal.y >> 8);
        sfGl_D_8011F1C4 = 0x50;
        origin->z -= (normal.z >> 6) + (normal.z >> 8);
        sfGl_GsSetProjection(500);
    }
    if (ignore != 0 && flag == -1) {
        origin->x -= (normal.x >> 6) + (normal.x >> 7);
        origin->y -= (normal.y >> 6) + (normal.y >> 7);
        sfGl_D_8011F1C4 = 0x60;
        origin->z -= (normal.z >> 6) + (normal.z >> 7);
        sfGl_GsSetProjection(100);
    } else {
        sfGl_GsSetProjection(100);
    }
    sfGl_EGSFrameSetPosition(sfGl_D_8013603C, 0, origin);
    sfGl_EGSFrameSetOrientation(sfGl_D_8013603C, 0, &origin[1], 0);
    sfGl_EGSDisplaySetAlternateViewpoint(sfGl_D_8013603C);
    sfGl_losEndPointZ = endZ;
    sfGl_D_801360DC[0] = origin->x + origin[1].x;
    sfGl_D_8011F948 = sfGl_D_801208A0;
    sfGl_D_801360DC[1] = origin->y + origin[1].y;
    sfGl_D_801360DC[2] = origin->z + origin[1].z;
    far = endZ;
    if (sfGl_D_8011F634 < far) {
        far = sfGl_D_8011F634;
    }
    if ((normal.y >= 0 ? normal.y : -normal.y) < 1001) {
        sfGl_D_8011F95C = far + 0x140;
    } else {
        sfGl_D_8011F95C = far + 0x7D0;
    }
    sfGl_losHitCount = 0;
    sfGl_D_8011F94C = 0;
    *(SfGlRay *)sfGl_losRay = *(SfGlRay *)origin;
    sfGl_losBlocker = 0;
    if ((normal.y >= 0 ? normal.y : -normal.y) >= 2601 || (flag == 0 && sfGl_losEndPointZ < 192)) {
        steep = 1;
    }
    ex = sfGl_D_801360DC[0];
    ez = sfGl_D_801360DC[2];
    ox = origin->x;
    oz = origin->z;
    if (sfGl_losEndPointZ != 0) {
        if (Q->sector >= 0) {
            link = ((SfGlLevData *)sfGl_gLevData)->links[Q->sector] - 1;
            sfGl_D_80136028.b4 = 1;
            sfGl_D_80136028.b5 = 1;
            sfGl_D_80136100 = 3;
            sfGl_D_80136028.info = 0;
            sfGl_D_80136028.b6 = 0;
            sfGl_D_80136028.b7 = 0;
            sfGl_D_80136028.wc = 0;
            sfGl_D_80136028.b8 = 0;
            sfGl_D_80136028.w10 = 0;
            for (i = -1;; link++, i++) {
                skip = 0;
                if (i < 0) {
                    sector = Q->sector;
                } else {
                    sector = *link;
                }
                if (sector > sfGl_gTerrSectorCount) {
                    break;
                }
                model = ((SfGlTerrSector *)sfGl_gTerrSector)[sector].model;
                if (model->active != 0) {
                    b = model->bounds;
                    if ((b->min_x < ox && ox < b->max_x && b->min_z < oz && oz < b->max_z)
                        || (b->min_x < ex && ex < b->max_x && b->min_z < ez && ez < b->max_z)
                        || (hit = &sfGl_losHitArray[sfGl_losHitCount], hit->owner = model,
                            sfGl_LOSRotBoxV(model->bounds->box, sfGl_losEndPointZ, hit, origin))) {
                        if (i != -1 && sfGl_D_8011F1C8 != 0 && sfGl_D_8012B02C == 5) {
                            if (sfGl_EGSDisplaySectorNearestZ(model->bounds) >= 2501) {
                                skip = 1;
                            }
                        }
                        if (!skip) {
                            sfGl_D_80135E94[sfGl_losSectorHitCount].a = 0;
                            sfGl_EGSDisplayLOSSectorPolys(model->bounds->sector, steep, arg2, sfGl_D_8011F95C);
                        }
                    }
                }
            }
        }
        sfGl_GobjLOSLoop(query, 1, 0);
        if (windows) {
            sfGl_GobjLOSLoop(query, 2, 0);
        }
        SF_GL_FINISH(query, windows, 0);
    }
    SF_LOAD_DELAY();
#undef Q
#undef SF_GL_FINISH
}

/* 0x8006D758: ParticleStart (SYPHON.MAP name). Allocates a particle group
   (freeing up to four idle groups and retrying on failure), seeds each
   particle from the emitter globals and builds its draw primitive. The
   particle colour is a 24-bit bitfield, which reproduces retail's
   read-mask-or store. */
void *ParticleStart(int32_t count, int32_t arg1, int32_t kind)
{
    typedef struct SfPsVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPsVec;
    typedef struct SfPsParticle {
        int32_t x; int32_t y; int32_t z; struct SfPsParticle *next; int32_t vx; int32_t vy; int32_t vz;
        uint8_t pad1c[4]; uint32_t rgb : 24; uint32_t code : 8; int16_t angle; int16_t life; int8_t spinDelta; uint8_t pad29;
        int16_t spin; int16_t half; uint8_t pad2e[2]; uint32_t prim[1];
    } SfPsParticle;
    typedef struct SfPsGroup {
        SfPsParticle *head; int32_t delta; uint32_t flags; uint8_t pad0c[24]; int16_t fade; uint16_t floorY;
        uint8_t pad28[2]; uint8_t lifeHalf; uint8_t radius; uint8_t pad2c[8]; int32_t arg1; int32_t kind;
        uint8_t pad3c[0];
    } SfPsGroup;
    typedef struct SfPsPoolEntry { SfPsParticle *head; uint8_t pad04[4]; uint32_t flags; uint8_t pad0c[48]; } SfPsPoolEntry;
    extern int rand(void);
    extern uint8_t sfPs_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern int32_t sfPs_particleInitLife __asm__("particleInitLife");
    extern uint32_t sfPs_particleInitColor __asm__("particleInitColor");
    extern uint32_t sfPs_particleInitColorMask __asm__("particleInitColorMask");
    extern int32_t sfPs_particleInitColorDelta __asm__("particleInitColorDelta");
    extern int32_t sfPs_emitterLineSlope __asm__("emitterLineSlope");
    extern int32_t sfPs_emitterType __asm__("emitterType");
    extern int16_t sfPs_D_8011F784 __asm__("D_8011F784");
    extern int16_t sfPs_D_8011F786 __asm__("D_8011F786");
    extern int32_t sfPs_D_8011F788 __asm__("D_8011F788");
    extern int32_t sfPs_particleInitVelMask __asm__("particleInitVelMask");
    extern int32_t sfPs_particleInitVelShift __asm__("particleInitVelShift");
    extern uint16_t sfPs_particleInitRadius __asm__("particleInitRadius");
    extern uint16_t sfPs_particleFloorY __asm__("particleFloorY");
    extern uint32_t sfPs_particleInitFlag __asm__("particleInitFlag");
    extern uint8_t sfPs_D_8011F7FC __asm__("D_8011F7FC");
    extern SfPsPoolEntry *sfPs_particleGroupPool __asm__("particleGroupPool");
    extern int16_t sfPs_numGroups __asm__("numGroups");
    extern SfPsVec sfPs_emitterMask __asm__("emitterMask");
    extern SfPsVec sfPs_particleInitVel __asm__("particleInitVel");
    extern SfPsVec sfPs_emitterPos1 __asm__("emitterPos1");
    extern SfPsVec sfPs_emitterPos2 __asm__("emitterPos2");
    extern void *sfPs_gHwayTexture __asm__("gHwayTexture_8011468C");
    extern SfPsGroup *sfPs_ParticlePoolAllocate(int32_t count, int32_t a, int32_t flags) __asm__("ParticlePoolAllocate");
    extern void sfPs_ParticleGroupFree(SfPsPoolEntry *group) __asm__("ParticleGroupFree");
    extern void sfPs_EGSDisplayBuildPoly3FT(uint32_t *prim, uint32_t color, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f) __asm__("EGSDisplayBuildPoly3FT");
    extern void sfPs_EGSDisplayBuildPoly3F(uint32_t *prim, uint32_t color, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayBuildPoly3F");
    extern void sfPs_EGSTextureCreateSprite(void *texture, uint32_t *prim, int32_t w, int32_t h, int32_t u, int32_t v) __asm__("EGSTextureCreateSprite");
    extern void sfPs_EGSDisplayBuildLineF(uint32_t *prim, uint32_t color, int32_t a, int32_t b) __asm__("EGSDisplayBuildLineF");
    extern void sfPs_EGSDisplayBuildLineG(uint32_t *prim, uint32_t color, int32_t a, int32_t b, uint32_t c) __asm__("EGSDisplayBuildLineG");
    extern void sfPs_particleAddPoly(SfPsParticle *p, int32_t sprite) __asm__("particleAddPoly");
    SfPsGroup *group;
    SfPsParticle *p;
    SfPsParticle *q;
    SfPsPoolEntry *entry;
    uint32_t *prim;
    int32_t n = count;
    int32_t shift;
    int32_t flags;
    int32_t tries;
    int32_t i;
    int32_t type;
    int32_t r0;
    int32_t r1;
    uint32_t rgb;
    int16_t spin;

    shift = (rand() & 1) + 2 + (n >> 5);
    flags = 0;
    if (kind < 3) {
        flags = -(sfPs_gMultiPlayerFlag == 0) & 0x4C;
    }
    group = sfPs_ParticlePoolAllocate(n, 0, flags);
    if (group == 0) {
        tries = 4;
        for (i = 0; i < sfPs_numGroups; i++) {
            entry = (SfPsPoolEntry *)(i * 60 + (int32_t)sfPs_particleGroupPool);
            if (!(entry->flags & 0x2000000) && entry->head != 0 && entry->head->life != -0x8000) {
                sfPs_ParticleGroupFree(entry);
                if (--tries <= 0) {
                    break;
                }
            }
        }
        if (tries != 4) {
            group = sfPs_ParticlePoolAllocate(count, 0, flags);
        }
    }
    if (group != 0) {
    if (sfPs_D_8011F7FC != 0) {
        n = 0;
    }
    p = group->head;
    group->radius = sfPs_particleInitRadius;
    group->arg1 = arg1;
    group->kind = kind;
    if (sfPs_gMultiPlayerFlag != 0) {
        sfPs_particleInitFlag |= 0x1000000;
    }
    group->flags = sfPs_particleInitFlag;
    group->lifeHalf = sfPs_particleInitLife >> 1;
    group->delta = sfPs_particleInitColorDelta;
    group->fade = -0x2916;
    group->floorY = sfPs_particleFloorY;
    while (p != 0) {
        q = p;
        if (sfPs_emitterType == 1) {
            p->x = sfPs_emitterPos1.x + (sfPs_emitterMask.x & rand());
            p->y = sfPs_emitterPos1.y + (sfPs_emitterMask.y & rand());
            p->z = sfPs_emitterPos1.z + (sfPs_emitterMask.z & rand());
        } else if (sfPs_emitterType == 0) {
            p->x = sfPs_emitterPos1.x;
            p->y = sfPs_emitterPos1.y;
            p->z = sfPs_emitterPos1.z;
        } else {
            p->x = sfPs_emitterPos1.x + (rand() & sfPs_emitterMask.x) * (sfPs_emitterPos2.x - sfPs_emitterPos1.x) / sfPs_emitterMask.x;
            p->y = sfPs_emitterPos1.y - (sfPs_emitterMask.y & rand());
            p->z = sfPs_emitterPos1.z + (((p->x - sfPs_emitterPos1.x) * sfPs_emitterLineSlope) >> 8);
        }
        if (sfPs_particleInitVelMask != 0) {
            q->vy = (sfPs_particleInitVel.y + ((sfPs_particleInitVelMask & rand()) << 8)) << sfPs_particleInitVelShift;
            q->vx = (sfPs_particleInitVel.x + ((sfPs_particleInitVelMask & rand()) << 8)) / (1 << (12 - sfPs_particleInitVelShift));
            q->vz = (sfPs_particleInitVel.z + ((sfPs_particleInitVelMask & rand()) << 8)) / (1 << (12 - sfPs_particleInitVelShift));
        } else {
            q->vx = sfPs_particleInitVel.x >> (12 - sfPs_particleInitVelShift);
            q->vy = sfPs_particleInitVel.y << sfPs_particleInitVelShift;
            q->vz = sfPs_particleInitVel.z >> (12 - sfPs_particleInitVelShift);
        }
        q->x += q->vx;
        q->y += q->vy >> 12;
        q->z += q->vz;
        if (sfPs_D_8011F7FC == 0) {
            q->life = sfPs_particleInitLife + (n-- >> shift);
        } else {
            n += sfPs_D_8011F7FC;
            q->life = n;
        }
        type = group->kind;
        if ((uint32_t)(type - 2) < 2) {
            prim = q->prim;
            if (sfPs_particleInitColorMask == 0) {
                q->rgb = sfPs_particleInitColor;
            } else {
                r0 = rand();
                r1 = rand();
                rgb = ((r0 & 0xFF) << 16) + ((r1 & 0xFF) << 8) + (rand() & 0xFF);
                q->rgb = sfPs_particleInitColor + (rgb & sfPs_particleInitColorMask);
            }
            q->angle = rand();
            spin = sfPs_D_8011F784 + ((sfPs_D_8011F786 & rand()) - (sfPs_D_8011F786 >> 1));
            q->spin = spin;
            q->half = (spin >> 1) + 0x800;
            q->spinDelta = (sfPs_D_8011F788 & rand()) - (sfPs_D_8011F788 >> 1);
            if (group->flags & 0x10000) {
                sfPs_EGSDisplayBuildPoly3FT(prim, sfPs_particleInitColor, 400, 0, 400, 0, 400, 0);
            } else {
                sfPs_EGSDisplayBuildPoly3F(prim, sfPs_particleInitColor, 400, 400, 400);
            }
            sfPs_particleAddPoly(q, 0);
        } else if (type == 4) {
            sfPs_EGSTextureCreateSprite(sfPs_gHwayTexture, q->prim, 0x80, 0x80, 0, 0);
            q->rgb = sfPs_particleInitColor;
            if (sfPs_gMultiPlayerFlag != 0) {
                sfPs_particleAddPoly(q, 1);
            }
        } else if (type == 0) {
            sfPs_EGSDisplayBuildLineF(q->prim, sfPs_particleInitColor, 400, 400);
            sfPs_particleAddPoly(q, 0);
        } else if (type == 1) {
            q->rgb = sfPs_particleInitColor;
            sfPs_EGSDisplayBuildLineG(q->prim, 0, 400, 400, sfPs_particleInitColor);
            sfPs_particleAddPoly(q, 0);
        }
        p = q->next;
    }
    }
    return group;
}

/* NPCPutFireOnNPCMove: fresh C from the SF2 disassembly (SF1 NPCPutFireOnNPCMove used only as a
 * reference). The no-NPC loop's bone frame is held in its own block-scoped pointer, which gives
 * retail's register choice; no inline asm or register hints. */
void NPCPutFireOnNPCMove(int32_t id)
{
    typedef struct SfPfFrame { uint8_t pad00[20]; int32_t x; int32_t y; int32_t z; } SfPfFrame;
    typedef struct SfPfAnim { uint8_t pad00[24]; SfPfFrame **frames; } SfPfAnim;
    typedef struct SfPfHealth { uint8_t pad00[8]; int16_t health; int16_t shooter; } SfPfHealth;
    typedef struct SfPfTimer { uint8_t pad00[42]; int16_t timer; } SfPfTimer;
    typedef struct SfPfNpc { uint32_t flags; uint8_t pad04[4]; SfPfTimer *timer; uint8_t pad0c[2]; int16_t heat; } SfPfNpc;
    typedef struct SfPfWeapon { uint8_t pad00[204]; int32_t kind; } SfPfWeapon;
    typedef struct SfPfGobj {
        uint8_t pad00[2]; int16_t id; int32_t burn; SfPfAnim *anim; uint8_t pad0c[12];
        SfPfHealth *health; SfPfNpc *npc; SfPfWeapon *weapon;
    } SfPfGobj;
    typedef struct SfPfPos { int32_t x; int32_t y; int32_t z; } SfPfPos;
    extern SfPfGobj **sfPf_gGobjArray __asm__("gGobjArray");
    extern uint8_t sfPf_bone[] __asm__("bone");
    extern uint8_t sfPf_gPlayerOnFireFlag __asm__("D_8011F68C");
    extern uint8_t sfPf_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern int16_t sfPf_gTaserGobjID __asm__("gTaserGobjID");
    extern SfPfGobj *sfPf_gPlayer __asm__("gPlayerInfo");
    extern SfPfGobj *sfPf_gPlayer2 __asm__("sf_gPlayer2Info");
    extern void sfPf_NPCPutFireOnNPCShow(int32_t id) __asm__("NPCPutFireOnNPCShow");
    extern int32_t sfPf_ParticleIsNPCOnFire(int16_t id) __asm__("ParticleIsNPCOnFire");
    extern void sfPf_SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern int32_t sfPf_ParticleNPCFireMove(int16_t id, SfPfPos *pos, int32_t size) __asm__("ParticleNPCFireMove");
    extern void sfPf_ParticleNPCFireFade(int16_t id) __asm__("ParticleNPCFireFade");
    extern void sfPf_ParticleFireSetTime(int16_t id, int32_t a, int32_t b, int32_t c) __asm__("ParticleFireSetTime");
    extern void sfPf_DamageGOBJ(int32_t a, int32_t b, int16_t id, int32_t amount, int32_t type) __asm__("DamageGOBJ");
    SfPfGobj *gobj = sfPf_gGobjArray[id];
    SfPfFrame *frame;
    SfPfPos pos;
    int32_t done;
    int32_t i;
    int32_t shooter;
    int16_t pid;

    if (gobj->npc != 0) {
        if (!(gobj->npc->flags & 0x80)) {
            return;
        }
        if (!(gobj->npc->flags & 2)) {
            sfPf_NPCPutFireOnNPCShow(id);
        }
        if (!sfPf_gPlayerOnFireFlag && sfPf_ParticleIsNPCOnFire(id) && gobj->npc->heat < 128) {
            sfPf_SysPostMessage(12, 4, 666, sfPf_gPlayer->id, 0, 0, 0, 0);
        }
        if (gobj->health->health != -1 && (gobj->npc->flags & 0x80)) {
            gobj->npc->timer->timer = 100;
        }
        for (i = 0; i < 2; i++) {
            frame = gobj->anim->frames[sfPf_bone[i << (id & 1)]];
            pos.x = frame->x;
            pos.y = frame->y;
            pos.z = frame->z;
            pos.y = -pos.y;
            done = sfPf_ParticleNPCFireMove(id | (i << 12), &pos, 0);
            if (gobj->health->health == -1 ||
                ((id == sfPf_gPlayer->id || (sfPf_gMultiPlayerFlag && id == sfPf_gPlayer2->id)) && sfPf_gPlayerOnFireFlag == 2)) {
                sfPf_ParticleNPCFireFade(id | (i << 12));
            }
        }
        if (done) {
            gobj->npc->flags &= ~1;
        }
        if (gobj->burn != 0 && --gobj->burn == 0) {
            if (id == sfPf_gTaserGobjID) {
                sfPf_ParticleFireSetTime(id | 0x4000, 0, 0xFF, 0);
                sfPf_ParticleFireSetTime(id | 0x5000, 0, 0xFF, 0);
            } else {
                shooter = gobj->health->shooter;
                if (!((shooter == sfPf_gPlayer->id || (sfPf_gMultiPlayerFlag && shooter == sfPf_gPlayer2->id)) &&
                      sfPf_gGobjArray[shooter]->weapon->kind == 0x12)) {
                    shooter = -1;
                }
                sfPf_DamageGOBJ(shooter, shooter, id, 0x7FFF, 0x4D);
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            SfPfFrame *f2 = gobj->anim->frames[sfPf_bone[i << (id & 1)]];
            pos.x = f2->x;
            pos.y = f2->y;
            pos.z = f2->z;
            pos.y = -pos.y;
            pid = id | (i << 12);
            sfPf_ParticleNPCFireMove(pid, &pos, 0);
            if (sfPf_gPlayerOnFireFlag == 2) {
                sfPf_ParticleNPCFireFade(pid);
            }
        }
    }
}
