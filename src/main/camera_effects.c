#include "sf/recovered.h"

void iScrimRemoveVRAMScroll(SfAddress *camera)
{
    extern uint8_t mPMI[];
    int i;
    SfAddress display = camera[0];
    for (i = 0; i < 13; i++)
        EGSDisplayDeletePoly(display, mPMI + i * 32);
}

void GameCameraSetScrimOnFlag(uint8_t *camera, unsigned char on)
{
    extern uint8_t *gLevData;
    extern void EGSDisplayAddAnim(uint8_t *, uint8_t *);
    extern void EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
    extern void iScrimRemoveVRAMScroll(uint8_t *);
    extern void iGameCameraScrimUpdate(uint8_t *);
    int i;
    if (*(signed char *)(camera + 4908) == -1)
        return;
    camera[4908] = on;
    if (on) {
        for (i = 0; i < 2; i++) {
            if (((uint8_t **)(camera + 4896))[i])
                EGSDisplayAddAnim(gCameraArray, ((uint8_t **)(camera + 4896))[i]);
        }
        if (*(short *)(gLevData + 84))
            *(int *)(camera + 4904) = -1;
    } else {
        for (i = 0; i < 2; i++) {
            if (((uint8_t **)(camera + 4896))[i])
                EGSDisplayDeleteAnim(gCameraArray, ((uint8_t **)(camera + 4896))[i]);
        }
        if (*(int *)(camera + 4904) > 0)
            iScrimRemoveVRAMScroll(camera);
        *(int *)(camera + 4904) = 0;
    }
    iGameCameraScrimUpdate(camera);
}

void GameCameraSetScrimScrollRate(char *camera, int rate)
{
    extern void iScrimRemoveVRAMScroll(char *);
    if (*(int *)(camera + 0x1328) > 0 || rate == 0)
        iScrimRemoveVRAMScroll(camera);
    *(int *)(camera + 0x1328) = -rate;
}

/* Adapted under MIT from Syphon-Filter-3-Decomp-Project,
 * src/recovered/i_game_camera_scrim_update.c at 5690e1f8ddc44c552a22ffc64eec4aa8fd03a74d. */
void iGameCameraScrimUpdate(uint8_t *cam)
{
    typedef struct SfGsVec { int32_t vx, vy, vz, pad; } SfGsVec;
    typedef struct SfGsMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGsMatrix;
    typedef struct { int16_t x, y, z, pad; } ScrimAngles;
    typedef struct { ScrimAngles input, staging; } ScrimRotation;
    extern int32_t scrimClock[];
    extern uint16_t scrimMode[];
    extern uint8_t scrimPackets[][32];
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void EGSFrameSetRotationMatrix(uint8_t *frame, uint8_t *parent, SfGsMatrix *m);
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *poly);
    extern SfGsMatrix *MulMatrix0(SfGsMatrix *a, SfGsMatrix *b, SfGsMatrix *out);
    extern void RotMatrixYXZ();
    SfGsVec base;
    SfGsVec out;
    SfGsMatrix *mat;
    uint8_t *disp;
    uint8_t *cursor;
    int32_t i;
    int32_t k;
    int32_t fade;
    register int32_t t __asm__("$16");

#define SF_GS_POS(v) ({ int32_t m_ = -((v) > 0); (v) & m_; })
    auto inline void sfRot(int32_t *rr, SfGsMatrix *mm, ScrimRotation *rotation)
    {
        memset(&rotation->staging, 0, sizeof(rotation->staging));
        rotation->staging.x = rr[0];
        rotation->staging.y = rr[1];
        rotation->staging.z = rr[2];
        rotation->input = rotation->staging;
        RotMatrixYXZ(&rotation->input, mm);
    }

    auto inline int32_t SfGsWave(int32_t period, int32_t amp, int32_t phase)
    {
        return rsin((scrimClock[0] % period) * 4096 / period + phase) * amp / 4096;
    }

    if ((uint8_t)(cam[0x132C] + 1) >= 2) {
        mat = **(SfGsMatrix ***)cam;
        base.vx = mat->t[0];
        base.vy = mat->t[1];
        base.vz = mat->t[2];
        base.vy = -base.vy;
        for (i = 0, cursor = cam, fade = 0; i < 2; cursor += 4, i++, fade += 0x333) {
            /* Keep the retail cursor base and loop index live independently. */
            __asm__ ("" : "=r"(cursor) : "0"(cursor), "r"(i));
            if (*(uint8_t **)(cursor + 4896) != 0) {
                if (i) {
                    int32_t x, mask;
                    t = 0x1000;
                    __asm__ ("" : "=r"(t) : "0"(t));
                    t -= fade;
                    mask = -(t > 0);
                    x = base.vx;
                    __asm__ ("" : "=r"(x) : "0"(x), "r"(mask));
                    out.vx = EGSMathFIXMul(x, t & mask);
                    out.vy = base.vy;
                    __asm__ ("" : "=r"(t) : "0"(t));
                    out.vz = EGSMathFIXMul(base.vz, SF_GS_POS(t));
                    out.vy = base.vy;
                } else {
                    SfGsVec d;
                    SfGsVec s;

                    mat = **(SfGsMatrix ***)cam;
                    d.vx = mat->m[0][2];
                    d.vy = mat->m[1][2];
                    d.vz = mat->m[2][2];
                    d.vy = -d.vy;
                    s.vx = EGSMathFIXMul(d.vx, 0x20);
                    s.vy = EGSMathFIXMul(d.vy, 0x20);
                    s.vz = EGSMathFIXMul(d.vz, 0x20);
                    out.vx = base.vx + s.vx;
                    out.vy = base.vy + s.vy;
                    out.vz = base.vz + s.vz;
                }
                EGSFrameSetPosition(*(SfFrame **)(*(uint8_t **)(cursor + 4896) + 0xC), 0, (uint32_t *)&out);
            }
            __asm__ ("" : : "r"(i));
        }
        if ((uint32_t)(scrimMode[0] - 5) < 2) {
            SfGsVec save;
            SfGsVec ang;
            SfGsMatrix mz;
            SfGsMatrix my;
            SfGsMatrix mx;
            struct { SfGsMatrix m; ScrimRotation angles; } work;

            memset(&ang, 0, sizeof(ang));
            ang.vx = SfGsWave(2580, 26, 0x400) + SfGsWave(320, 20, 0x400);
            ang.vy = SfGsWave(2580, 227, 0) + SfGsWave(320, 22, 0);
            ang.vz = SfGsWave(1460, 22, -0x800) + SfGsWave(300, 11, 0);
            save = ang;
            ang.vx = save.vx;
            ang.vy = 0;
            ang.vz = 0;
            sfRot(&ang.vx, &mx, &work.angles);
            ang.vx = 0;
            ang.vy = save.vy;
            ang.vz = 0;
            sfRot(&ang.vx, &my, &work.angles);
            ang.vx = 0;
            ang.vy = 0;
            ang.vz = save.vz;
            sfRot(&ang.vx, &mz, &work.angles);
            MulMatrix0(&mz, &my, &work.m);
            MulMatrix0(&mx, &work.m, &work.m);
            for (i = 0; i < 2; i++) {
                if (((uint8_t **)(cam + 4896))[i] != 0)
                    EGSFrameSetRotationMatrix(*(uint8_t **)(((uint8_t **)(cam + 4896))[i] + 0xC), 0, &work.m);
            }
        }
    }
    if (*(int32_t *)(cam + 0x1328) != 0) {
        disp = *(uint8_t **)cam;
        if (*(int32_t *)(cam + 0x1328) < 0) {
            for (k = 0; k < 13; k++)
                EGSDisplayAddPoly(disp, scrimPackets[k]);
            {
                register int32_t enabled __asm__("$2") = *(int32_t *)(cam + 0x1328);
                __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tnop\n\t"
                                  "subu %0,$0,%0\n1:\n\t.set\treorder"
                                  : "=r"(enabled) : "0"(enabled));
                *(int32_t *)(cam + 0x1328) = enabled;
            }
        } else if (*(int32_t *)(cam + 0x1328) > 0) {
            for (k = 0; k < 13; k++)
                EGSDisplayDeletePoly((SfAddress)disp, scrimPackets[k]);
            *(int32_t *)(cam + 0x1328) = -*(int32_t *)(cam + 0x1328);
        }
    }
#undef SF_GS_POS
}

int GameCameraCreateScrimAnim(int *camera, short *object)
{
    extern void EGSFrameCreate(int *, short *);
    extern void EGSAnimSimpleCreate(short *, int, int, int *);
    extern void FixupEMDGameObject(short *, int);
    extern void EGSDisplayAddAnim(uint8_t *, int);
    int frame;
    int anim;
    EGSFrameCreate(&frame, object);
    EGSAnimSimpleCreate(object, frame, 0x1300000, &anim);
    FixupEMDGameObject(object, anim);
    object[1] = 240;
    *(int *)(anim + 0x18) = camera[0];
    EGSDisplayAddAnim(gCameraArray, anim);
    return anim;
}

void GameCameraSetScrimFlag(void *camera, uint8_t flag)
{
    ((uint8_t *)camera)[0x132C] = flag;
}

void GameCameraSetScrimFR(void *camera, uint32_t fr)
{
    *(uint32_t *)((uint8_t *)camera + 0x1328) = fr & 0xff;
}

/* Claude MAIN matcher round 16: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iGameCameraFixUpLastPathPointOfScriptedCamera: for a scripted camera on obj: frame position (y negated), default frame offset and the lead offset (+0x144) transformed by the gobj frame, rotation from the camera angles (+0x154 plus the gobj yaw) applied to (0,0,-distance), collision of the resulting eye/target segment (GameCameraCollide), then the hit point is written into the last point of the start path (type 0x4C) and the target point into the last point of the end path (type 0x4D). The SVECTOR/RotMatrixYXZ step is a file-scope static inline helper written on the function's header line (keeps retail's frame); the path info pointer is copied to a local before the stores. Fresh C */
static inline void sfRot(int32_t *rr, int16_t *mm) { struct { int16_t x, y, z, pad; } sv, t; extern void RotMatrixYXZ(); memset(&t, 0, 8); t.x = rr[0]; t.y = rr[1]; t.z = rr[2]; sv = t; RotMatrixYXZ(&sv, mm); } void iGameCameraFixUpLastPathPointOfScriptedCamera(uint8_t *obj, int16_t *start, int16_t *end)
{
    typedef struct SfCamVec { int32_t x, y, z, pad; } SfCamVec;
    typedef struct SfCamSVec { int16_t x, y, z, pad; } SfCamSVec;
    typedef struct SfCamMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfCamMatrix;
    typedef struct SfCamPathInfo { int32_t count; int16_t (*points)[4]; } SfCamPathInfo;
    extern SfCamVec D_801094A0;
    extern void GameCameraGobjGetDefaultFrameOffset(uint8_t *cam, uint8_t *obj, SfCamVec *out);
    extern void sfTransform(SfCamVec *in, uint8_t *frame, int32_t flag, SfCamVec *out) __asm__("EGSFrameTransformVector");
    extern void RotMatrixYXZ(SfCamSVec *r, SfCamMatrix *m);
    extern void sfApply(SfCamMatrix *m, SfCamVec *in, SfCamVec *out) __asm__("ApplyMatrixLV");
    extern void sfNormal(SfCamVec *in, SfCamVec *out) __asm__("GTEMath_VectorNormal");
    extern void GameCameraCollide(uint8_t *cam, SfCamVec *a, SfCamVec *b, SfCamVec *dir, SfCamVec *hit, int32_t *out) __asm__("func_800B4BE4");
    extern void LevelGetPathInfo(int16_t id, int32_t *which, SfCamPathInfo **out);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(obj + 0x20) + 0xe0);
    SfCamVec hit;
    SfCamVec tgt;
    SfCamVec pos;
    SfCamVec off;
    SfCamVec q;
    SfCamVec r;
    SfCamVec unused[2];
    SfCamVec a;
    SfCamMatrix m;
    SfCamVec off2;
    SfCamVec b;
    uint8_t *frame;


    if (obj != 0) {
        frame = *(uint8_t **)(*(uint8_t **)(obj + 8) + 0xc);
        pos.x = *(int32_t *)(frame + 0x14);
        pos.y = *(int32_t *)(frame + 0x18);
        pos.z = *(int32_t *)(frame + 0x1c);
        pos.y = -pos.y;
        GameCameraGobjGetDefaultFrameOffset(cam, obj, &off);
        off2.x = off.x + *(int32_t *)(cam + 0x144);
        off2.y = off.y + *(int32_t *)(cam + 0x148);
        off2.z = off.z + *(int32_t *)(cam + 0x14c);
        sfTransform(&off, frame, 0, &off);
        sfTransform(&off2, frame, 0, &off2);
        q = *(SfCamVec *)(*(uint8_t **)(obj + 0xc) + 0x80);
        r = *(SfCamVec *)(cam + 0x154);
        r.y += q.y;
        sfRot(&r.x, &m.m[0][0]);
        {
        SfCamVec v;
        SfCamVec dir;
        int32_t out;
        int32_t which;
        SfCamPathInfo *info;
        SfCamPathInfo *pi;
        int32_t n;
        v = D_801094A0;
        v.z = -*(int32_t *)(cam + 0x164);
        sfApply(&m, &v, &v);
        a.x = pos.x + off.x;
        a.y = pos.y + off.y;
        a.z = pos.z + off.z;
        b.x = pos.x + off2.x;
        b.y = pos.y + off2.y;
        b.z = pos.z + off2.z;
        hit.x = b.x + v.x;
        hit.y = b.y + v.y;
        hit.z = b.z + v.z;
        tgt = b;
        b.x = hit.x - a.x;
        b.y = hit.y - a.y;
        b.z = hit.z - a.z;
        dir.x = tgt.x - hit.x;
        dir.y = tgt.y - hit.y;
        dir.z = tgt.z - hit.z;
        sfNormal(&dir, &dir);
        GameCameraCollide(cam, &a, &b, &dir, &hit, &out);
        info = 0;
        if (start != 0) {
            if (gameObjectsInfo[start[1] * 76 + 0x2a] == 0x4c) {
                LevelGetPathInfo(start[1], &which, &info);
                pi = info;
                if (pi != 0) {
                    n = pi->count - 1;
                    if (n >= 0) {
                        pi->points[n][0] = hit.x;
                        pi->points[n][1] = hit.y;
                        pi->points[n][2] = hit.z;
                    }
                }
            }
        }
        if (end != 0) {
            if (gameObjectsInfo[end[1] * 76 + 0x2a] == 0x4d) {
                LevelGetPathInfo(end[1], &which, &info);
                pi = info;
                if (pi != 0) {
                    n = pi->count - 1;
                    if (n >= 0) {
                        pi->points[n][0] = tgt.x;
                        pi->points[n][1] = tgt.y;
                        pi->points[n][2] = tgt.z;
                    }
                }
            }
        }
        }
    }
}

/* iGameCameraScriptedCamGetPathFromGobj: copies the path of script object gobj into out (8-byte points, *count set): a plain path is a count plus a point table (point flag -1); a linked path (linked != 0) is walked as 12-byte nodes (x, y, z, flags & 15, next index at +8, -1 ends). The register-asm hint on next ($3) emits no instruction; it keeps the next node index in v1 as retail does */
void iGameCameraScriptedCamGetPathFromGobj(int16_t *gobj, uint8_t linked, struct { int16_t x, y, z, flags; } *out, int32_t *count, int32_t which)
{
    typedef struct { int16_t x, y, z, flags; } SfPathPoint;
    typedef struct { int16_t x, y, z; uint16_t flags; int8_t next; uint8_t pad[3]; } SfPathNode;
    typedef struct { int32_t count; SfPathPoint *points; } SfPathInfo;
    extern void LevelGetPathInfo(int16_t id, int32_t which, void *out);
    void *path;
    int32_t i;

    LevelGetPathInfo(gobj[1], which, &path);
    if (!linked) {
        *count = ((SfPathInfo *)path)->count;
        for (i = 0; i < *count; i++) {
            out[i].x = ((SfPathInfo *)path)->points[i].x;
            out[i].y = ((SfPathInfo *)path)->points[i].y;
            out[i].z = ((SfPathInfo *)path)->points[i].z;
            out[i].flags = -1;
        }
    } else {
        SfPathNode *node;
        /* Register hint (SF1-derived technique): retail keeps the next node index in v1. */
        register int32_t next __asm__("$3") = 0;
        uint8_t *base = (uint8_t *)path;

        *count = 0;
        do {
            node = (SfPathNode *)(next * 12 + (uintptr_t)base);
            out[*count].x = node->x;
            out[*count].y = node->y;
            out[*count].z = node->z;
            out[*count].flags = node->flags & 0xf;
            (*count)++;
            next = node->next;
        } while (next != -1);
    }
}

/* Operand constraints retain full-width intermediates and retail ordering. */
void iGameCameraScriptedCamGetMidPoint(const int16_t *left,
                                       const int16_t *right, int16_t *output)
{
    int32_t middle[3];
    register int32_t x __asm__("$7") = right[0];
    register int32_t left_x __asm__("$2") = left[0];
    x += left_x;
    __asm__ volatile ("" : "+r" (x) : "r" (left_x));
    middle[0] = x;
    middle[1] = right[1] + left[1];
    middle[2] = right[2] + left[2];
    x /= 2;
    middle[0] = x;
    middle[1] /= 2;
    middle[2] /= 2;
    __asm__ volatile ("" : "+r" (x));
    output[0] = x;
    {
        register int32_t y __asm__("$2") = middle[1];
        __asm__ volatile ("" : "+r" (y));
        output[1] = y;
    }
    {
        register int32_t z __asm__("$2") = middle[2];
        __asm__ volatile ("" : "+r" (z));
        output[2] = z;
    }
}

void iGameCameraScriptedCamSubdividePathCurve(int16_t **ctrl, int16_t *out, int32_t *count, int32_t depth)
{
    typedef struct { int16_t x, y, z, w; } PathPoint;
    extern void GetMid_l(PathPoint *a, PathPoint *b, PathPoint *mid) __asm__("iGameCameraScriptedCamGetMidPoint");
    PathPoint m01;
    PathPoint mid;
    PathPoint m12;
    PathPoint *sub[3];

    if (depth >= 2) {
        ((PathPoint *)out)[(*count)++] = *(PathPoint *)ctrl[1];
    } else {
        GetMid_l((PathPoint *)ctrl[1], (PathPoint *)ctrl[0], &m01);
        m01.w = -1;
        GetMid_l((PathPoint *)ctrl[2], (PathPoint *)ctrl[1], &m12);
        m12.w = -1;
        GetMid_l(&m12, &m01, &mid);
        mid.w = ((PathPoint *)ctrl[1])->w;
        sub[0] = (PathPoint *)ctrl[0];
        sub[1] = &m01;
        sub[2] = &mid;
        iGameCameraScriptedCamSubdividePathCurve((int16_t **)sub, out, count, depth + 1);
        ((PathPoint *)out)[(*count)++] = mid;
        sub[0] = &mid;
        sub[1] = &m12;
        sub[2] = (PathPoint *)ctrl[2];
        iGameCameraScriptedCamSubdividePathCurve((int16_t **)sub, out, count, depth + 1);
    }
}

/* iGameCameraScriptedCamCreateSplineFromPath: Builds a smoothed scripted-camera spline from a path, inserting midpoints and subdividing each corner curve. */
void iGameCameraScriptedCamCreateSplineFromPath(const SfLgSVec *points,
                                               int32_t count,
                                               SfLgSVec *out,
                                               int32_t *out_count)
{
    extern void iGameCameraScriptedCamSubdividePathCurve(int16_t **ctrl, int16_t *out,
                                                     int32_t *count, int32_t depth);

    SfLgSVec left;
    SfLgSVec middle;
    SfLgSVec right;
    int16_t *ctrl[3];
    int32_t i;

    *out_count = 1;
    out[0] = points[0];
    for (i = 1; i < count - 1; i++) {
        iGameCameraScriptedCamGetMidPoint((const int16_t *)&points[i],
                                         (const int16_t *)&points[i - 1], (int16_t *)&left);
        left.pad = -1;
        middle = points[i];
        iGameCameraScriptedCamGetMidPoint((const int16_t *)&points[i + 1],
                                         (const int16_t *)&points[i], (int16_t *)&right);
        right.pad = -1;
        ctrl[0] = (int16_t *)&left;
        ctrl[1] = (int16_t *)&middle;
        ctrl[2] = (int16_t *)&right;
        out[(*out_count)++] = left;
        iGameCameraScriptedCamSubdividePathCurve(ctrl, (int16_t *)out, out_count, 0);
    }
    if (count >= 3)
        out[(*out_count)++] = right;
    out[(*out_count)++] = points[count - 1];
}

int iGameCameraScriptedCamRecordTimeAtSplinePoints(struct SfPathPoint { int16_t x, y, z, w; } *points, struct SfPathPoint *out, int count, int total)
{
    extern void EGSMath_VectorModulus_l(int32_t *v, int32_t *len) __asm__("EGSMath_VectorModulus");
    int32_t d[3];
    int32_t len[1];
    int i;
    int last;

    for (i = 0; i < count; i++) {
        out[i].w = points[i].w;
        if (i > 0) {
            d[0] = points[i].x - points[i - 1].x;
            d[1] = points[i].y - points[i - 1].y;
            d[2] = points[i].z - points[i - 1].z;
            EGSMath_VectorModulus_l(d, len);
            points[i].w = points[i - 1].w + len[0];
        } else {
            points[i].w = 0;
        }
    }
    last = points[count - 1].w;
    for (i = 0; i < count; i++) {
        if (last != 0) {
            points[i].w = total * points[i].w / last;
        } else {
            points[i].w = i * total / (count - 1);
        }
    }
    return last;
}

/* Register bindings retain the observed PS1 instruction order. */
void iGameCameraScriptedCamCollapsePathToSinglePoint(uint8_t *path,
                                                      int32_t count)
{
    int32_t i = 1;
    if (i < count) {
        register uint16_t *entry __asm__("$3") = (uint16_t *)(path + 8);
        do {
            entry[0] = *(const uint16_t *)(path + 0);
            entry[1] = *(const uint16_t *)(path + 2);
            entry[2] = *(const uint16_t *)(path + 4);
            ++i;
            entry += 4;
        } while (i < count);
    }
}

/* iGameCameraScriptedCamSetupPath: SYPHON.MAP name (port of SF3 main-a; SF2 camera offsets are 76 lower). Builds the
 * scripted camera's position spline (cam+5436) from the source gobj's path (cam+5428) and, when the look-at object
 * (cam+5432) is a class 0x4D object, its look-at spline (cam+6420); short paths (< 48 time units) collapse to a single
 * point. */
void iGameCameraScriptedCamSetupPath(uint8_t *cam, uint8_t flags, uint8_t fixup, int32_t mode)
{
    extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(int32_t flag);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    extern void iGameCameraFixUpLastPathPointOfScriptedCamera(uint8_t *player, uint8_t *source, uint8_t *target,
                                                              int32_t flags);
    extern void iGameCameraScriptedCamGetPathFromGobj(uint8_t *gobj, int32_t flags, int32_t *points, int32_t *count,
                                                      int32_t *time);
    extern void iGameCameraScriptedCamCreateSplineFromPath(int32_t *points, int32_t count, uint8_t *spline,
                                                           int32_t *spline_count);
    extern int32_t iGameCameraScriptedCamRecordTimeAtSplinePoints_l(uint8_t *spline, uint8_t *other, int32_t count,
                                                                    int32_t time)
        __asm__("iGameCameraScriptedCamRecordTimeAtSplinePoints");
    uint8_t *rec = cam + 5428;
    uint8_t *pos_spline = cam + 5436;
    uint8_t *target = *(uint8_t **)(cam + 5432);
    uint8_t *look_spline = cam + 6420;
    uint8_t *source = *(uint8_t **)(cam + 5428);
    uint8_t look = gameObjectsInfo[*(int16_t *)(target + 2) * 76 + 42] == 0x4D;
    int32_t points[34];
    int32_t count;
    int32_t time;
    int32_t pos_count;
    int32_t look_time;
    int32_t look_count;

    if (fixup && look) {
        FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
        iGameCameraFixUpLastPathPointOfScriptedCamera(gPlayerInfo_gobj, source, target, flags);
        FriendlyRevertPlayerAndCameraFaceListsAfterUse();
    }
    iGameCameraScriptedCamGetPathFromGobj(source, flags, points, &count, &time);
    iGameCameraScriptedCamCreateSplineFromPath(points, count, pos_spline, &pos_count);
    if (look) {
        iGameCameraScriptedCamGetPathFromGobj(target, flags, points, &count, &look_time);
        iGameCameraScriptedCamCreateSplineFromPath(points, count, look_spline, &look_count);
    }
    if (iGameCameraScriptedCamRecordTimeAtSplinePoints_l(pos_spline, look_spline, pos_count, time) < 48 && look) {
        iGameCameraScriptedCamCollapsePathToSinglePoint(pos_spline, pos_count);
        if (iGameCameraScriptedCamRecordTimeAtSplinePoints_l(look_spline, pos_spline, look_count, time) < 48)
            iGameCameraScriptedCamCollapsePathToSinglePoint(look_spline, look_count);
        rec[1976] = 1;
    } else {
        rec[1976] = 0;
    }
    {
        int32_t t = time;
        int32_t c = pos_count;
        *(int16_t *)(rec + 1982) = mode;
        *(int16_t *)(rec + 1984) = 0;
        *(int16_t *)(rec + 1986) = 0;
        *(int16_t *)(rec + 1978) = t;
        *(int16_t *)(rec + 1980) = c;
    }
}

/* Bulk sweep round 34: MAIN routines authored from the retail control flow. Each is compiled with
 * gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest records any
 * assembler flags. */

/* sf_func_800386EC: Scripted-camera keyframe step. Stops (returns 1) once the step counter passes
 * the path length; otherwise advances the cached previous/next key pair to bracket the counter in
 * the active key track, then for the camera object (and the paired target object when it is a type
 * 0x4D record) interpolates x/y/z between the bracketing keys and sets the frame position, before
 * bumping the counter.
 * Register hint: retail keeps the camera block pointer in $s0; the local register-variable hint
 * (cam -> $16) reproduces that allocation and emits no instructions. */
int32_t sf_func_800386EC(uint8_t *obj)
{
    typedef struct { int16_t x; int16_t y; int16_t z; int16_t t; } SfKfKey;
    typedef struct {
        uint8_t *gobj0;
        uint8_t *gobj1;
        SfKfKey keysA[123];
        SfKfKey keysB[123];
        uint8_t useB;
        int16_t total;
        int16_t count;
        int16_t counter;
        int16_t prev;
        int16_t next;
    } SfKfCam;
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfKfVec;
    typedef struct { uint8_t pad00[0x2A]; uint8_t type; uint8_t pad2b[0x21]; } SfKfRecord;
    extern SfKfRecord *sfKfObjects __asm__("gameObjectsInfo");
    register SfKfCam *cam __asm__("$16");
    int32_t num;
    int32_t den;
    int32_t prev;
    int32_t next;
    SfKfKey *keysA;
    SfKfKey *keysB;
    SfKfKey *keys;
    uint8_t *g0;
    uint8_t *g1;
    uint8_t *gobj;
    uint8_t *frame;
    uint8_t both;
    int32_t i;
    SfKfVec d;
    SfKfVec pos;

    num = 0;
    den = 0;
    prev = 0;
    next = 0;
    cam = (SfKfCam *)(obj + 0x1534);
    keysA = cam->keysA;
    g1 = cam->gobj1;
    keysB = cam->keysB;
    both = sfKfObjects[*(int16_t *)(g1 + 2)].type == 0x4D;
    g0 = cam->gobj0;
    if (cam->total < cam->counter)
        return 1;
    if (cam->counter != 0 && cam->counter != cam->total) {
        keys = cam->useB ? cam->keysB : cam->keysA;
        next = cam->next;
        prev = cam->prev;
        for (; cam->counter > keys[next].t; next++) {
            if (keys[next].t > keys[prev].t)
                prev = next;
        }
        cam->prev = prev;
        cam->next = next;
        num = cam->counter - keys[prev].t;
        den = keys[next].t - keys[prev].t;
    }
    for (i = 0; i < 2; i++) {
        keys = i == 0 ? keysA : keysB;
        gobj = i == 0 ? g0 : g1;
        if (!both && i == 1)
            continue;
        if (cam->counter == 0) {
            pos.x = keys[0].x;
            pos.y = keys[0].y;
            pos.z = keys[0].z;
        } else if (cam->counter == cam->total) {
            pos.x = keys[cam->count - 1].x;
            pos.y = keys[cam->count - 1].y;
            pos.z = keys[cam->count - 1].z;
        } else {
            d.x = keys[next].x - keys[prev].x;
            d.y = keys[next].y - keys[prev].y;
            d.z = keys[next].z - keys[prev].z;
            d.x = d.x * num;
            d.y = d.y * num;
            d.z = d.z * num;
            d.x = d.x / den;
            d.y = d.y / den;
            d.z = d.z / den;
            pos.x = keys[prev].x + d.x;
            pos.y = keys[prev].y + d.y;
            pos.z = keys[prev].z + d.z;
        }
        frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
        if (*(int32_t *)(frame + 0x20) == 0) {
            *(int32_t *)(frame + 0x14) = pos.x;
            *(int32_t *)(frame + 0x18) = -pos.y;
            *(int32_t *)(frame + 0x1C) = pos.z;
        } else {
            EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
        }
    }
    cam->counter++;
    return 0;
}

/* iGameCamFadeStartCB: SYPHON.MAP name (ported from the SF3 main-a match) (iGameCameraScriptedCamUpdatePath, iGameCamFadeStartCB,
 * iGameCamFadeEndCB; SF3 168 bytes = SF2 retail, prototype 140). Fade-start callback of a scripted camera: clears the player's
 * joystick flag (+20), switches the interface to mode 10 and posts message 16/4 for the scripted-camera object and,
 * while the player is alive (SF3 addition), message 1/2 with 0x21 << 16 | object. Globals use the MAP names. */
void iGameCamFadeStartCB(void)
{
    extern uint8_t *gPlayerInfo;
    extern int32_t mFadeGobjID; /* MAP name */
    uint8_t *player = gPlayerInfo;

    (*(uint8_t **)(*(uint8_t **)(player + 32) + 220))[20] = 0;
    InterfaceSetMode(0, 10);
    SysPostMessage(16, 4, mFadeGobjID, mFadeGobjID, 0, 0, 0, 0);
    if (*(int16_t *)(*(uint8_t **)(player + 24) + 8) > 0)
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)mFadeGobjID | 0x210000, 0, 0, 0);
}

/* iGameCamFadeEndCB: SYPHON.MAP name (ported from the SF3 main-a match) (iGameCamFadeStartCB, iGameCamFadeEndCB, iEndScriptedCam; SF2 retail
 * 180 bytes = SF3, prototype 156). Fade-end callback of a scripted camera: clears the player's joystick flag, restores
 * interface mode 1, clears the scripted-camera flag, posts message 1/2 with 0x22 << 16 | object while the player is
 * alive (SF3 addition), ends the scripted camera on the object (iEndScriptedCam),
 * clears a second flag (SF3 addition) and forgets the object. Globals use the MAP names (sf_camera_fade_flag_8011f650 is authored). */
void iGameCamFadeEndCB(void)
{
    extern uint8_t *gPlayerInfo;
    extern int32_t mFadeGobjID;     /* MAP name */
    extern uint8_t mFadeCameraFlag;    /* MAP name */
    extern uint8_t sf_camera_fade_flag_8011f650[]; /* authored name (no MAP counterpart identified) */
    extern void iEndScriptedCam(uint8_t *gobj, int32_t flag);
    uint8_t *player = gPlayerInfo;
    int32_t hp;

    (*(uint8_t **)(*(uint8_t **)(player + 32) + 220))[20] = 0;
    InterfaceSetMode(0, 1);
    hp = *(int16_t *)(*(uint8_t **)(player + 24) + 8);
    mFadeCameraFlag = 0;
    if (hp > 0)
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)mFadeGobjID | 0x220000, 0, 0, 0);
    iEndScriptedCam((uint8_t *)gGobjArray[mFadeGobjID], 1);
    sf_camera_fade_flag_8011f650[0] = 0;
    mFadeGobjID = -1;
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

/* iEndScriptedCam: SYPHON.MAP name (ported from the SF3 main-a match) (iGameCamFadeEndCB, iEndScriptedCam, CAMERAObjDispatch; SF2 retail 308
 * bytes = SF3, prototype 328). Ends a scripted camera: while the fade flag is set it only re-arms itself as the interface done
 * callback (iGameCamFadeEndCB, interface mode 11, remembering the object); otherwise it returns the player's camera to scripted-controller mode,
 * requests a get-behind if the joystick mode was 18, restores the interface mode, clears the scripted-camera state,
 * re-adds the use strings and runs (once) the pending end callback. Globals use the MAP names. */
void iEndScriptedCam(uint8_t *gobj, uint8_t flag)
{
    extern uint8_t *gPlayerInfo;
    extern int32_t mFadeGobjID;    /* MAP name */
    extern uint8_t mFadeCameraFlag;   /* MAP name */
    extern int32_t mScriptedCamInUse;     /* MAP name */
    extern int32_t mStartCamID;    /* MAP name */
    extern void (*gGameCamScriptEndCallback)(void); /* MAP name */
    extern void JoystickSetCamtrollerModeScripted(uint8_t *a, int32_t b, uint8_t *c, uint8_t *d, uint8_t e);
    extern void JoystickCameraRequestGetBehind(uint8_t *gobj);
    extern void UseReAddUseStringsAfterScriptCamEnd(int32_t id);
    extern void iGameCamFadeEndCB(uint8_t *gobj, uint8_t flag);
    uint8_t *player = gPlayerInfo;
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(player + 32) + 220);
    uint8_t getBehind = *(int32_t *)(joy + 472) == 18;
    void (*cb)(void);

    if (mFadeCameraFlag) {
        joy[20] = 1;
        if (mFadeGobjID == -1)
            mFadeGobjID = *(int16_t *)(gobj + 2);
        InterfaceSetMode(0, 11);
        InterfaceSetDoneCallback(0, (SfAddress)iGameCamFadeEndCB);
        return;
    }
    if (gobj[0])
        flag = 1;
    JoystickSetCamtrollerModeScripted(player, 0, player, player, flag);
    if (getBehind)
        JoystickCameraRequestGetBehind(player);
    InterfaceSetMode(*(int32_t *)(*(uint8_t **)(player + 32) + 216), 1);
    mScriptedCamInUse = 0;
    mStartCamID = -1;
    UseReAddUseStringsAfterScriptCamEnd(((struct { int16_t type; int16_t id; } *)player)->id);
    cb = gGameCamScriptEndCallback;
    if (cb != 0) {
        gGameCamScriptEndCallback = 0;
        cb();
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
