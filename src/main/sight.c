#include "sf/recovered.h"

void LOSGetGobjLOSTestPoint(uint8_t *gobj, int *point)
{
    int *frame;
    if ((unsigned char)(gobj[38] - 1) < 2 && (*(int *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 16) + 40) & 0x400000)
        && !((*(uint8_t **)(gobj + 8))[8] & 0x10) && *(int *)(gobj + 12)) {
        frame = **(int ***)(*(uint8_t **)(gobj + 8) + 24);
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1] - 8;
    } else {
        frame = *(int **)(*(uint8_t **)(gobj + 8) + 12);
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1];
    }
}

/* _LOSPoint2Point: line-of-sight request: builds the LOS context (from point, delta, midpoint, half length and radius, sector from the request's to-object or the player camera gobj), seeds the hit record, runs GTELOSLoop and copies out the no-hit flag, hit position/normal/info and the window-hit result (losWindowCount, losWindowArray tagged into the dummy cobj info at 0x8012F06C). Port of the SF3 matcher's reconstruction (claude/sf3-match-main); GTELOSLoop is the SF2 routine at 0x80099018 */
int32_t _LOSPoint2Point(void *request)
{
    typedef struct SfLosVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLosVec;
    typedef struct SfLosHitInfo {
        uint32_t obj;
        uint8_t kind;
        uint8_t b05;
        uint8_t b06;
        uint8_t b07;
        uint8_t b08;
        uint8_t pad09[3];
        uint32_t w0c;
        uint32_t w10;
    } SfLosHitInfo;
    typedef struct SfLosRequest {
        SfLosVec *from;
        SfLosVec *to;
        uint32_t from_obj;
        uint32_t to_obj;
        uint8_t opaque10[12];
        uint8_t *no_hit;
        SfLosVec *hit_pos;
        SfLosVec *hit_normal;
        SfLosHitInfo *hit_info;
        uint8_t *window_hit;
        SfLosHitInfo *window_info;
    } SfLosRequest;
    typedef struct SfLosContext {
        int16_t sector;
        uint8_t pad02[2];
        uint32_t w04;
        uint8_t want_none;
        uint8_t opaque09[151];
        uint32_t ignore;
        uint32_t target;
        uint8_t first;
        uint8_t pad_a9[3];
        SfLosVec from;
        SfLosVec delta;
        SfLosVec mid;
        int32_t radius;
        int32_t length;
        int32_t half_length;
        int32_t nearest;
        uint8_t hit;
        uint8_t pad_ed[3];
        SfLosVec hit_pos;
        SfLosVec hit_normal;
        SfLosHitInfo hit_info;
    } SfLosContext;
    extern int32_t sfLosResultCount[] __asm__("losWindowCount");
    extern int32_t losResultGobjs[] __asm__("losWindowArray");
    extern SfLosHitInfo dummyCobjInfo __asm__("D_8012F06C");
    extern uint8_t **sfLosPlayerCamera[] __asm__("gPlayerCameraF8");
    extern void GTELOSLoop(void *ctx, int32_t a1, int32_t a2) __asm__("func_80099018");
    extern void EGSMath_VectorModulus_l(SfLosVec *v, int32_t *out) __asm__("EGSMath_VectorModulus");
    SfLosRequest *r = (SfLosRequest *)request;
    SfLosVec from;
    SfLosVec delta;
    SfLosVec half;
    SfLosVec mid;
    SfLosContext ctx;
    int32_t length;
    int32_t half_length;

    from = *r->from;
    delta.x = r->to->x - r->from->x;
    delta.y = r->to->y - r->from->y;
    delta.z = r->to->z - r->from->z;
    EGSMath_VectorModulus_l(&delta, &length);
    half.x = delta.x / 2;
    half.y = delta.y / 2;
    half.z = delta.z / 2;
    mid.x = from.x + half.x;
    mid.y = from.y + half.y;
    mid.z = from.z + half.z;
    half_length = length / 2;
    if (r->from_obj == 666 && r->to_obj != -1) {
        ctx.sector = r->to_obj;
    } else {
        ctx.sector = *(int16_t *)(sfLosPlayerCamera[0][0] + 0x1A0);
    }
    ctx.w04 = 0;
    ctx.want_none = r->hit_pos == 0;
    ctx.from = from;
    ctx.delta = delta;
    ctx.mid = mid;
    ctx.ignore = r->from_obj;
    ctx.target = r->to_obj;
    ctx.radius = half_length + 0xF00;
    ctx.length = length;
    ctx.half_length = half_length;
    ctx.first = 1;
    ctx.nearest = 0x7FFFFFFF;
    ctx.hit = 0;
    ctx.hit_pos = *r->to;
    if (r->to_obj != 0) {
        ctx.hit_info.obj = r->to_obj;
        ctx.hit_info.kind = 2;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    } else {
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    }
    GTELOSLoop(&ctx, 1, r->from_obj == 666);
    if (r->no_hit != 0) {
        *r->no_hit = ctx.hit != 1;
    }
    if (r->hit_pos != 0) {
        *r->hit_pos = ctx.hit_pos;
        if (r->hit_normal != 0 && ctx.hit == 1) {
            *r->hit_normal = ctx.hit_normal;
        }
        if (r->hit_info != 0) {
            *r->hit_info = ctx.hit_info;
        }
    }
    if (r->window_hit != 0 && r->window_info != 0) {
        *r->window_hit = sfLosResultCount[0] != 0;
        {
            SfLosHitInfo *dummy = &dummyCobjInfo;
            dummy->kind = 2;
            dummy->obj = (uint32_t)losResultGobjs[0];
            *r->window_info = *dummy;
        }
    }
    return 0;
}

int32_t _LOSPointAlongDirection(void *los_arg)
{
    typedef struct {
        int32_t *from;
        int32_t *to;
        void *source;
        void *target;
        int32_t *direction;
        void *opaque_14;
        int32_t distance;
    } LOSInfo;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t _LOSPoint2Point(LOSInfo *los);
    LOSInfo *los = los_arg;
    int32_t end[3];
    int32_t delta[3];
    int32_t *p = delta;

    p[0] = EGSMathFIXMul(los->direction[0], los->distance);
    p[1] = EGSMathFIXMul(los->direction[1], los->distance);
    p[2] = EGSMathFIXMul(los->direction[2], los->distance);
    end[0] = los->from[0] + delta[0];
    end[1] = los->from[1] + delta[1];
    end[2] = los->from[2] + delta[2];
    los->to = end;
    return (uint8_t)_LOSPoint2Point(los);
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

/* HMDLOSLoop (SYPHON.MAP): tests the LOS ray against every HMD box of a game object
 * (InitBxv2/LOSSetupGTE/LOSRotBoxV); for the top box of a player it uses the weapon hit box
 * from gWeaponInfo. Returns a bit mask of hit boxes and stores the hit point/normal in
 * losBlocker. Ported from SF3 main-b (gcc-2.7.2-psx); SF2 MAP names losEndPointZ / losRay,
 * player weapon at +0xCC, second player record = gPlayerInfo + 0x55C. SfLosBox layout is a guess. */
uint32_t HMDLOSLoop(uint8_t *gobj)
{
    typedef struct SfLosVec4 { int32_t x, y, z, w; } SfLosVec4;
    typedef struct SfLosBox {
        uint8_t pad_00[0x48];
        uint8_t out_48[0x10];
        SfLosVec4 normal_58;
        SfLosVec4 point_68;
        uint8_t pad_78[0x18];
        uint8_t *sub_90;
        uint8_t pad_94[4];
        uint8_t sub_98[0x0C];
        SfAddress frame_a4;
        uint8_t pad_a8[0x10];
    } SfLosBox;
    typedef struct SfLosHitRec {
        uint8_t pad_00[0x10];
        SfLosVec4 normal_10;
        SfLosVec4 point_20;
    } SfLosHitRec;
    typedef struct SfWeaponInfoRec {
        uint8_t *box;
        uint8_t pad_04[0x20];
    } SfWeaponInfoRec;
    extern int16_t losEndPointZ;
    extern SfLosHitRec *losBlocker;
    extern int32_t losAnimFaceMode[] __asm__("losAnimFace+0x14");
    extern uint8_t losRay[];
    extern SfAddress gPlayerInfoGobj[] __asm__("gPlayerInfo");
    extern SfAddress gPlayer2InfoGobj[] __asm__("gPlayerInfo+0x55C");
    extern SfWeaponInfoRec gWeaponInfoBoxes[] __asm__("gWeaponInfo+4");
    extern void InitBxv2(SfLosBox *box, uint8_t *faces, int32_t damage, uint32_t flags);
    extern void LOSSetupGTE(SfAddress frame);
    extern int32_t LOSRotBoxV(SfLosBox *box, int32_t dist, void *out, void *result);
    SfLosBox box;
    int32_t last;
    int32_t i;
    uint32_t mask;

    last = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 32) + 4);
    box.sub_90 = box.sub_98;
    losAnimFaceMode[0] = 3;
    mask = 0;
    for (i = last; i >= 0; i--) {
        SfAddress frame = ((SfAddress *)*(uint8_t **)(gobj + 24))[i];
        uint8_t *hmd = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 32);
        uint8_t *faces = hmd + *(int32_t *)(hmd + 20) + i * 32;
        if (i == last) {
            SfAddress g = gGobjArray[*(uint16_t *)(gobj + 20) & 0x3FF];
            int32_t idx;
            if (g == gPlayerInfoGobj[0] || g == gPlayer2InfoGobj[0]) {
                idx = *(int32_t *)(*(uint8_t **)(g + 32) + 204);
            } else {
                idx = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(g + 2) * 76 + 36) & 0x3F;
            }
            faces = gWeaponInfoBoxes[idx].box;
            if (faces == 0) {
                mask <<= 1;
                continue;
            }
            frame = ((SfAddress *)*(uint8_t **)(gobj + 24))[8];
        }
        box.frame_a4 = frame;
        InitBxv2(&box, faces, 0, 0);
        LOSSetupGTE(frame);
        mask <<= 1;
        if (LOSRotBoxV(&box, losEndPointZ, box.out_48, losRay)) {
            losBlocker->point_20 = box.point_68;
            mask |= 1;
            losBlocker->normal_10 = box.normal_58;
        }
    }
    return mask;
}

/* Bulk sweep round 11: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* LOSGetSortOrder: Finds the nearest line-of-sight hits ahead of and behind the end point and picks the sort order for the gap between them. */
int LOSGetSortOrder(void)
{
    extern int16_t losEndPointZ;
    extern uint32_t losSortedCount;
    extern uint8_t *losHitsSorted[];
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    int32_t behind = -1;
    int32_t ahead = -1;
    int16_t near = 0;
    int16_t far = 0;
    uint32_t i;
    int32_t ref = losEndPointZ - 16;

    for (i = 0; i < losSortedCount; i++) {
        uint8_t *hit = losHitsSorted[i];
        int32_t z = *(int32_t *)(hit + 4);

        if (ref < z) {
            if (*(int32_t *)(hit + 20) < 500) {
                ahead = z;
                break;
            }
        } else if (z < ref) {
            uint8_t ok = 1;

            if (*(int32_t *)(hit + 8) == 1) {
                uint8_t *o = *(uint8_t **)(gGobjArray_l[0][*(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3FF] + 8);
                int32_t r = (o[10] & 0x20) || (*(int32_t *)(*(uint8_t **)(o + 16) + 40) & 0x8000);
                ok = r;
            }
            if (ok)
                behind = *(int32_t *)(hit + 4);
        }
    }
    if (behind >= 0 && ref - behind < 500)
        near = behind;
    if (ahead >= 0 && ahead - ref < 500)
        far = ahead;
    if (far != 0 && near != 0) {
        int32_t gap = far - near;
        int32_t level;
        int32_t d1, d0, step, r;
        uint8_t closer;

        if (gap < 90)
            return 0;
        level = gap < 150 ? 3 : gap < 500 ? 2 : gap < 800;
        d1 = far - ref;
        d0 = ref - near;
        closer = d0 < d1;
        step = 20 >> level;
        if ((d1 - d0 >= 0 ? d1 - d0 : d0 - d1) < 10)
            return 0;
        if (level == 3 && !closer)
            return -3;
        r = step;
        if (!closer)
            r = -r;
        return r;
    }
    if (near != 0 && ref - near < 125)
        return 20;
    return -20;
}

/* InitBxv2: Builds an 8-corner hit box (SVECTOR corners at +4, radius in corner 0's pad) from 32-byte min/max bounds; a damage value other than 0/666 grows the box (positive) or shrinks it along its smallest extent (negative, y+160 when flag is set); otherwise the radius is the largest extent (box off the origin) or twice the largest coordinate. */
void InitBxv2(uint8_t *box, void *bounds, int32_t damage, uint8_t flag)
{
    typedef struct { int32_t x, y, z, pad; } SfBxVec;
    typedef struct { SfBxVec min, max; } SfBxBounds;
    typedef struct { int32_t x, y, z; } SfBxSize;
    typedef struct { int16_t x, y, z, pad; } SfBxSVec;
    SfBxBounds b;
    SfBxSize d;
    SfBxSVec *v = (SfBxSVec *)(box + 4);
    int32_t ext;
    uint8_t grow;
    int32_t r;
    int32_t t;

    b = *(SfBxBounds *)bounds;
    ext = 0;
    if (damage != 0 && damage != 666) {
        grow = damage > 0;
        if (!grow) {
            d.x = b.max.x - b.min.x;
            d.y = b.max.y - b.min.y;
            d.z = b.max.z - b.min.z;
            damage = -damage;
            if (flag)
                b.max.y += 160;
            if (b.max.y == 166) {
                ext = d.y;
            } else {
                int32_t m;
                m = d.y;
                if (d.z < m)
                    m = d.z;
                t = d.x;
                if (m < t)
                    t = m;
                ext = t;
            }
        }
        if (grow || ext == d.x) {
            b.max.x += damage;
            b.min.x -= damage;
        }
        if (grow || ext == d.y) {
            b.max.y += damage;
            b.min.y -= damage;
        }
        if (grow || ext == d.z) {
            b.max.z += damage;
            b.min.z -= damage;
        }
    } else {
        if (b.max.x < 0 || b.max.y < 0 || b.max.z < 0 || b.min.x > 0 || b.min.y > 0 || b.min.z > 0) {
            d.x = b.max.x - b.min.x;
            d.y = b.max.y - b.min.y;
            d.z = b.max.z - b.min.z;
            {
                int32_t m;
                m = d.y;
                if (m < d.z)
                    m = d.z;
                t = d.x;
                if (t < m)
                    t = m;
                r = t;
            }
        } else {
            r = b.max.x;
            t = r; if (t < b.max.y) t = b.max.y; r = t;
            t = r; if (t < b.max.z) t = b.max.z; r = t;
            t = r; if (t < -b.min.x) t = -b.min.x; r = t;
            t = r; if (t < -b.min.y) t = -b.min.y; r = t;
            t = r; if (t < -b.min.z) t = -b.min.z; r = t;
            r *= 2;
        }
        v[0].pad = r;
    }
    *(int32_t *)box = 0;
    *(int32_t *)(box + 68) = 0;
    v[4].x = b.min.x;
    v[4].y = b.min.y;
    v[4].z = b.min.z;
    v[5].x = b.max.x;
    v[5].y = b.min.y;
    v[5].z = b.min.z;
    v[6].x = b.min.x;
    v[6].y = b.min.y;
    v[6].z = b.max.z;
    v[7].x = b.max.x;
    v[7].y = b.min.y;
    v[7].z = b.max.z;
    v[0].x = b.min.x;
    v[0].y = b.max.y;
    v[0].z = b.min.z;
    v[1].x = b.max.x;
    v[1].y = b.max.y;
    v[1].z = b.min.z;
    v[2].x = b.min.x;
    v[2].y = b.max.y;
    v[2].z = b.max.z;
    v[3].x = b.max.x;
    v[3].y = b.max.y;
    v[3].z = b.max.z;
}

void InitBxv(SfAddress gobj)
{
    extern void InitBxv2(SfAddress faces, SfAddress gobj, int32_t damage, uint32_t flags);
    InitBxv2(gobj + 48, gobj, (*(uint32_t *)(uintptr_t)(gobj + 0x28u) & 0x8000) ? 666 : 0, 0);
}

/* TransformGobjFaceToWorld (SYPHON.MAP): transform a game-object face's vertices to world space
 * (ApplyMatrixSV + translation). Ported from SF3 main-b; gcc-2.7.2-psx. */
void TransformGobjFaceToWorld(void *src_, void *matrix_, void *dst_)
{
    typedef struct SfTgMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTgMatrix;
    typedef struct SfTgFace {
        uint8_t pad_00[0x14];
        int32_t count_14;
        int16_t *vertex_18[4];
    } SfTgFace;
    extern int16_t *ApplyMatrixSV(SfTgMatrix *m, int16_t *in, int16_t *out);
#define src ((SfTgFace *)src_)
#define matrix ((SfTgMatrix *)matrix_)
#define dst ((SfTgFace *)dst_)
    int32_t i;

    for (i = 0; i < src->count_14; i++) {
        ApplyMatrixSV(matrix, src->vertex_18[i], dst->vertex_18[i]);
        dst->vertex_18[i][0] += matrix->t[0];
        dst->vertex_18[i][1] += matrix->t[1];
        dst->vertex_18[i][2] += matrix->t[2];
    }
#undef src
#undef matrix
#undef dst
}

/* iLOSSetupAnimFace: name is a GUESS (SF3 routine between TransformGobjFaceToWorld and GTELOSFinish; no SF2 counterpart of this size). Fills a 3- or 4-vertex animated face (count from the sign of the poly header word) with pointers into the vertex array using the poly's vertex indices (SF2: byte offset index * 8 / 3; SF3 indexes 4-byte entries). */
void iLOSSetupAnimFace(void *src_, void *face_)
{
    typedef struct SfLosPolySrc {
        uint8_t *poly_00;
        uint8_t *verts_04;
    } SfLosPolySrc;

    typedef struct SfLosAnimFaceOut {
        uint8_t pad_00[0x14];
        int32_t count_14;
        uint32_t *vertex_18[4];
    } SfLosAnimFaceOut;
    SfLosPolySrc *src = (SfLosPolySrc *)src_;
    SfLosAnimFaceOut *face = (SfLosAnimFaceOut *)face_;
    uint8_t *poly;
    int32_t count = 3;

    poly = src->poly_00;

    if (*(int32_t *)poly < 0)
        count = 4;
    face->count_14 = count;
    if (count == 3) {
        face->vertex_18[0] = (uint32_t *)(src->verts_04 + poly[7] * 8 / 3);
        face->vertex_18[1] = (uint32_t *)(src->verts_04 + poly[10] * 8 / 3);
        face->vertex_18[2] = (uint32_t *)(src->verts_04 + poly[11] * 8 / 3);
    } else if (count == 4) {
        face->vertex_18[0] = (uint32_t *)(src->verts_04 + poly[7] * 8 / 3);
        face->vertex_18[1] = (uint32_t *)(src->verts_04 + poly[10] * 8 / 3);
        face->vertex_18[2] = (uint32_t *)(src->verts_04 + poly[8] * 8 / 3);
        face->vertex_18[3] = (uint32_t *)(src->verts_04 + poly[11] * 8 / 3);
    }
}

/* GTELOSFinish (port of SF3 main-b; the SF2 prototype SYPHON.MAP has one 672-byte GTELOSFinish here that retail splits\n * into the face setup at 0x80098D4C (iLOSSetupAnimFace, SF3 name) and this routine). Intersects the LOS line with every\n * candidate window face, records hits in losHitArray (max 20) and finishes with LOSVerifyHits (SYPHON.MAP; SF3 calls it LOSProcessHits). losSectorHitCount,\n * losSectorHitArray, losHitCount, losHitArray are SF2 MAP names; losAnimFace, losGobjFace, losLine follow SF3. */
void GTELOSFinish(uint8_t *los)
{
    extern uint32_t losSectorHitCount;
    extern uint32_t losHitCount;
    extern SfLosWindow losSectorHitArray[];
    extern SfLosHitRec losHitArray[];
    extern SfLosFaceBuf losAnimFace;
    extern SfLosFaceBuf losGobjFace;
    extern uint8_t losLine[];
    extern void iLOSSetupAnimFace(SfLosWindow *window, SfLosFaceBuf *face);
    extern void TransformGobjFaceToWorld(SfLosFaceBuf *src, void *matrix, SfLosFaceBuf *dst);
    extern int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(uint8_t *line, SfLosFaceBuf *face, int32_t *point, int32_t *normal);
    extern void LOSVerifyHits(uint8_t *los);
    SfLosWindow *window;
    SfLosFaceBuf *face;
    SfLosHitRec *hit;
    uint8_t *poly;
    uint32_t i;
    int32_t count;

    for (i = 0; i < losSectorHitCount; i++) {
        face = &losAnimFace;
        window = &losSectorHitArray[i];
        hit = &losHitArray[losHitCount];
        if (window->gobj_08)
            face = &losGobjFace;
        poly = window->poly_00;
        count = 3;
        if (*(int32_t *)poly < 0)
            count = 4;
        iLOSSetupAnimFace(window, &losAnimFace);
        if (window->gobj_08) {
            face->count_14 = count;
            TransformGobjFaceToWorld(&losAnimFace, *(void **)(window->gobj_08 + 0xC), face);
        }
        if (!LOSGeometry_GetIntersectLine2AnimFacePlane(losLine, face, hit->point_20, hit->normal_10)) {
            hit->gobj_48 = window->gobj_08;
            hit->poly_4c = poly;
            hit->data_08 = window->data_0c;
            hit->type_0c = 0;
            if (losHitCount < 19)
                losHitCount++;
        }
    }
    LOSVerifyHits(los);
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

/* LosTransformFaceToWorld: SYPHON.MAP name (retail 0x8009A11C after LOSSetupGTE, 548 bytes; ported from SF3 main-b). Transforms the three face vertices with ApplyMatrixLV plus the matrix translation, in place. */
void LosTransformFaceToWorld(SfLosAnimFace *face, SfLosMatrix *matrix)
{
    #define LOS_TRANSFORM_VERTEX(k) \
        v.vx = face->vertex_18[k][0]; \
        v.vy = face->vertex_18[k][1]; \
        v.vz = face->vertex_18[k][2]; \
        ApplyMatrixLV((const uint8_t *)matrix, (const uint32_t *)&v, (uint32_t *)&v); \
        v.vx += matrix->t[0]; \
        v.vy += matrix->t[1]; \
        v.vz += matrix->t[2]; \
        face->vertex_18[k][0] = v.vx; \
        face->vertex_18[k][1] = v.vy; \
        face->vertex_18[k][2] = v.vz
    SfLosVector v;

    LOS_TRANSFORM_VERTEX(0);
    LOS_TRANSFORM_VERTEX(1);
    LOS_TRANSFORM_VERTEX(2);
}

/* GobjLOSLoop: Line-of-sight pass over the game objects linked into one sector (list heads at 0x801360A8): refreshes each object's hit box (InitBxv), skips the two excluded objects of the LOS request (+0xA0/+0xA4), and either collects its sector polygons (EGSDisplayLOSSectorPolys, flag 0x1000000) into losSectorHitArray or tests its box (LOSRotBoxV) and appends a hit to losHitArray (max 20). One register hint: the list node is in $18 (s2). */
static inline int32_t sfLosForced(uint8_t *obj, uint8_t *info) { return (obj[10] & 0x20) || (*(int32_t *)(info + 40) & 0x8000); } void GobjLOSLoop(uint8_t *los, int32_t sector)
{
    typedef struct { int32_t v[8]; } SfLosLine;
    typedef struct { int32_t x, y, z, pad; } SfLosVec;
    typedef struct { uint8_t pad_00[8]; void *sub_08; uint8_t sub_0c[8]; int32_t mode_14; } SfLosFace;
    typedef struct { uint8_t pad_00[8]; int32_t sector_08; uint8_t *box_0c; uint8_t pad_10[56]; uint8_t *obj_48; uint8_t *node_4c; } SfLosHit;
    typedef struct { uint8_t pad_00[8]; uint8_t *obj_08; int32_t sector_0c; } SfLosSectorHit;
    extern uint8_t *D_801360A8[];
    extern SfLosLine losLine;
    extern SfLosFace losAnimFace;
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint32_t losSectorHitCount;
    extern SfLosSectorHit losSectorHitArray[];
    extern uint16_t D_8011F94C;
    extern uint8_t D_8011F1C8;
    extern int32_t D_8011F95C;
    extern int16_t losEndPointZ;
    extern void LOSVectorNormal(void *in, void *out);
    extern void InitBxv(uint8_t *box);
    extern void LOSSetupGTE(uint32_t frame);
    extern int32_t LOSOnScreen(int32_t a, int32_t b);
    extern void EGSDisplayLOSSectorPolys(uint8_t *hmd, int32_t a, int32_t b, int32_t c);
    extern int32_t LOSRotBoxV(void *box, int32_t dist, void *out, void *result);
    SfLosLine line;
    SfLosLine dir;
    uint8_t *ex0 = *(uint8_t **)(los + 160);
    uint8_t *ex1 = *(uint8_t **)(los + 164);
    register uint8_t *node asm("$18") = D_801360A8[sector];
    uint8_t *gobj;
    uint8_t *obj;
    uint8_t vis;
    SfLosHit *hit;
    uint8_t *info;
    uint8_t *box;
    int32_t flags;
    int32_t old;
    int32_t n;

    line = losLine;
    hit = &losHitArray[losHitCount];
    LOSVectorNormal(&losLine.v[4], &dir);
    losAnimFace.mode_14 = 3;
    losAnimFace.sub_08 = losAnimFace.sub_0c;
    for (; node != 0; node = *(uint8_t **)(node + 16)) {
        gobj = *(uint8_t **)node;
        obj = *(uint8_t **)(gobj + 8);
        info = *(uint8_t **)(obj + 16);
        vis = sfLosForced(obj, info);
        if (*(int32_t *)(info + 116) == -1)
            InitBxv(info);
        box = info + 48;
        if (!vis)
            *(int32_t *)(info + 48) = -1;
        else
            *(int32_t *)(info + 48) = 0;
        if (*(int32_t *)obj == 0 || gobj == ex1 || gobj == ex0)
            continue;
        LOSSetupGTE(*(uint32_t *)(*(uint8_t **)(gobj + 8) + 12));
        if (!LOSOnScreen(6000, 150) && !vis)
            continue;
        hit->obj_48 = obj;
        flags = *(int32_t *)(info + 40);
        D_8011F94C++;
        if (flags & 0x20000000)
            continue;
        if (D_8011F1C8 && (flags & 0x40000))
            continue;
        if (flags & 0x1000000) {
            old = losSectorHitCount;
            EGSDisplayLOSSectorPolys(*(uint8_t **)(*(uint8_t **)(obj + 16) + 32), 1, 1, D_8011F95C);
            for (n = losSectorHitCount - old; n > 0; n--) {
                losSectorHitArray[losSectorHitCount - n].obj_08 = obj;
                losSectorHitArray[losSectorHitCount - n].sector_0c = sector;
            }
        } else if (LOSRotBoxV(box, losEndPointZ, hit, &losLine)) {
            hit->node_4c = node;
            hit->sector_08 = sector;
            hit->box_0c = box;
            if (losHitCount < 19)
                losHitCount++;
            hit = &losHitArray[losHitCount];
        }
    }
}

/* iLOSGeometry_GetIntersectXYPoint2Face: SYPHON.MAP name (retail 0x8009A670, 368 bytes,
   gcc-2.7.2-psx). Tests whether the XY point lies inside the face polygon: for each edge the XY edge
   normal (LOSVectorNormal) is dotted with the point offset and compared against the tolerance on
   the face's side; when inside, the point is projected onto the face plane along Z. The shared
   "fail" return reproduces retail's single return-0 block (the side==0 test jumps into it). */
uint8_t iLOSGeometry_GetIntersectXYPoint2Face(int32_t *point, uint8_t *face, int32_t tolerance, int32_t *out)
{
    typedef struct SfLosV4 { int32_t x, y, z, w; } SfLosV4;
    extern void LOSVectorNormal(SfLosV4 *in, SfLosV4 *out);
    extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongZ(int32_t *point, uint8_t *face, int32_t *out);
    int32_t side = *(int32_t *)(face + 0x4c);
    int32_t count = *(int32_t *)face;
    SfLosV4 *verts = (SfLosV4 *)(face + 4);
    SfLosV4 n;
    SfLosV4 d;
    int32_t i, j, dot;
    SfLosV4 *a, *b;

    if (side == 0)
        goto fail;
    {
        i = 0;
        if (i < count) {
            a = verts;
            do {
                j = i + 1;
                if (j == count)
                    j = 0;
                b = (SfLosV4 *)(j * 16 + (uintptr_t)verts);
                n.x = a->y - b->y;
                n.y = b->x - a->x;
                n.z = 0;
                LOSVectorNormal(&n, &n);
                d.x = point[0] - a->x;
                d.y = point[1] - a->y;
                dot = d.x * n.x + d.y * n.y;
                if (side < 0 && dot > tolerance)
                    return 0;
                if (side > 0 && dot < -tolerance) {
fail:
                    return 0;
                }
                i++;
                a++;
            } while (i < count);
        }
        out[0] = point[0];
        out[1] = point[1];
        return EGSGeometryINT_PointProjectOnFacePlaneAlongZ(point, face, out + 2);
    }
}

/* LOSGeometry_GetIntersectLine2AnimFacePlane: name from the SF2 prototype SYPHON.MAP (same position and size, 636 bytes). Transforms an animated face into LOS-line space (losMatrix.310/inverseLosMatrix.311 are function statics in the SF2 MAP, linked as losMatrix/inverseLosMatrix), intersects it with iLOSGeometry_GetIntersectXYPoint2Face and maps the hit back to world space. SDK callees named from the SF2 MAP LIBGTE order (RotTrans, SetTransMatrix, ApplyRotMatrix, SetRotMatrix). Ported from SF3 main-b. losZeroVector (SF2 rodata 0x8010AAF0) is an authored name. Struct layouts are guesses. */
int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(SfLgLine *line, SfLgAnimFace *face, SfLgVec *out, SfLgVec *normal)
{
    extern const SfLgVec losZeroVector;
    extern SfMatrixRotation32View losMatrix;
    extern SfMatrixRotation32View inverseLosMatrix;
    extern void AnimFaceCalculateUnitNormal(SfLgAnimFace *face);
    extern void PushMatrix(void);
    extern void PopMatrix(void);
    extern void EGSGeometry_UnitVectorToRotationMatrix(SfLgVec *dir, int32_t roll, SfMatrixRotation32View *m);
    extern void SetRotMatrix(SfMatrixRotation32View *m);
    extern void SetTransMatrix(SfMatrixRotation32View *m);
    extern void RotTrans(SfLgSVec *v, SfLgVec *out, int32_t *flag);
    extern void ApplyRotMatrix(SfLgSVec *v, SfLgVec *out);
    extern uint8_t iLOSGeometry_GetIntersectXYPoint2Face(const SfLgVec *point, SfLgPoly *poly, int32_t flags, SfLgVec *out);
    SfLgPoly poly;
    SfLgVec origin;
    SfLgVec dir;
    int32_t flag;
    int32_t count = face->count;
    int32_t i;
    SfLgSVec *n;
    uint8_t hit;

    for (i = 0; i < count; i++) {
        face->verts[i]->y = -face->verts[i]->y;
    }
    n = face->normal;
    AnimFaceCalculateUnitNormal(face);
    normal->x = n->x;
    normal->y = n->y;
    normal->z = n->z;
    origin = losZeroVector;
    poly.count = count;
    PushMatrix();
    GTEMath_VectorNormal((const uint32_t *)&line->dir, (uint32_t *)&dir);
    EGSGeometry_UnitVectorToRotationMatrix(&dir, 0, &losMatrix);
    losMatrix.translation[0] = line->pos.x;
    losMatrix.translation[1] = line->pos.y;
    losMatrix.translation[2] = line->pos.z;
    EGSMath_MatrixInvert((const SfMatrixTranslation32View *)&losMatrix, (SfMatrixTranslation32View *)&inverseLosMatrix);
    SetRotMatrix(&inverseLosMatrix);
    SetTransMatrix(&inverseLosMatrix);
    for (i = 0; i < count; i++) {
        RotTrans(face->verts[i], &poly.pts[i], &flag);
    }
    ApplyRotMatrix(face->normal, &poly.normal);
    hit = iLOSGeometry_GetIntersectXYPoint2Face(&origin, &poly, 0x2140, out);
    if (hit) {
        ApplyMatrixLV((const uint8_t *)&losMatrix, (const uint32_t *)out, (uint32_t *)out);
        out->x += losMatrix.translation[0];
        out->y += losMatrix.translation[1];
        out->z += losMatrix.translation[2];
    }
    PopMatrix();
    for (i = 0; i < count; i++) {
        face->verts[i]->y = -face->verts[i]->y;
    }
    face->normal->y = -face->normal->y;
    return hit == 0;
}

/* LOSSortHits: Recomputes each LOS hit depth, drops hits nearer than the D_8011F1C4 minimum, adjusts object hits from their gobj and bubble-sorts the kept hits by depth. */
void LOSSortHits(void)
{
    typedef struct SfLosHit {
        uint32_t pad_00;
        uint32_t z;
        int32_t type;
        uint8_t pad_0c[20];
        int32_t point[3];
        uint8_t pad_2c[28];
        uint8_t *owner;
        uint8_t pad_4c[4];
    } SfLosHit;
    extern uint32_t sfLosSortedCount __asm__("losSortedCount");
    extern SfLosHit *losHitsSorted[];
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint32_t D_8011F1C4;
    extern uint8_t gEGSIdentityMatrix[];
    extern void LOSSetupGTE(void *matrix);
    extern uint32_t LOSCalculateZ(int32_t x, int32_t y, int32_t z);
    SfLosHit *hit;
    SfLosHit *a;
    SfLosHit *b;
    uint8_t *runtime;
    int32_t *t;
    uint32_t i;
    uint32_t swapped;
    uint8_t is_object;

    sfLosSortedCount = 0;
    LOSSetupGTE(gEGSIdentityMatrix);
    for (i = 0; i < losHitCount; i++) {
        hit = &losHitArray[i];
        is_object = (uint32_t)(hit->type - 1) < 2;
        hit->z = LOSCalculateZ(hit->point[0], hit->point[1], hit->point[2]);
        if (D_8011F1C4 != 0 && (hit->type != 0 ? hit->z + 27 : hit->z) < D_8011F1C4)
            continue;
        if (is_object) {
            runtime = gGobjArray[*(uint16_t *)(hit->owner + 20) & 0x3FF];
            if (runtime != 0) {
                if ((uint32_t)(runtime[38] - 1) < 2) {
                    t = (int32_t *)(*(uint8_t **)(*(uint8_t **)(runtime + 8) + 12) + 20);
                    hit->z = LOSCalculateZ(t[0], -t[1], t[2]);
                } else if (hit->z > 32) {
                    hit->z -= 32;
                }
            }
        }
        if (hit->z != 0)
            losHitsSorted[sfLosSortedCount++] = &losHitArray[i];
    }
    if (sfLosSortedCount < 2)
        return;
    swapped = sfLosSortedCount;
    while (swapped != 0) {
        swapped = 0;
        for (i = 0; i < sfLosSortedCount - 1; i++) {
            a = losHitsSorted[i];
            b = losHitsSorted[i + 1];
            if (a->z > b->z) {
                swapped++;
                losHitsSorted[i] = b;
                losHitsSorted[i + 1] = a;
            }
        }
    }
}

/* LOSVerifyHits (SYPHON.MAP name by position: prototype 0x80098F6C, 484 bytes, between LOSSortHits and
 * AnimFaceCalculateUnitNormal; SF3 split it and calls the front part LOSProcessHits). Sorts the hits, copies the
 * nearest one in front of the end point into the LOS request (distance, face, point, normal), then walks the sorted
 * hits: the first one past the end point or not a window (type 2) becomes losBlocker; windows closer than end+20 are
 * listed in losWindowHits / losWindowArray (gobj), at most 7. The sorted-array alias makes retail's reload of the
 * first hit. losWindowArray is the MAP name by position. */
void LOSVerifyHits(void *request)
{
    typedef struct SfLosVec { int32_t x, y, z, w; } SfLosVec;
    typedef struct SfLosFace { int32_t w[5]; } SfLosFace;
    typedef struct SfLosHit {
        uint8_t *gobj_00;
        uint32_t distance_04;
        int32_t type_08;
        uint8_t pad_0c[4];
        SfLosVec normal_10;
        SfLosVec point_20;
        uint8_t pad_30[0x18];
        uint8_t *anim_48;
        SfLosFace *face_4c;
    } SfLosHit;
    typedef struct SfLosRequest {
        uint8_t pad_00[0xE8];
        uint32_t distance_e8;
        uint8_t hit_ec;
        uint8_t pad_ed[3];
        SfLosVec point_f0;
        SfLosVec normal_100;
        SfLosFace face_110;
    } SfLosRequest;
    SfLosRequest *los = (SfLosRequest *)request;
    extern uint32_t losWindowCount;
    extern uint32_t losSortedCount;
    extern int16_t losEndPointZ;
    extern SfLosHit *losHitsSorted[];
    extern SfLosHit *losBlocker;
    extern SfLosHit *losWindowHits[];
    extern uint8_t *losWindowArray[];
    extern void LOSSortHits(void *los);
    SfLosHit *hit;
    uint32_t i;
    int32_t id;

    losWindowCount = 0;
    LOSSortHits(los);
    if (losSortedCount && losHitsSorted[0]->distance_04 < losEndPointZ) {
        extern SfLosHit *sorted_hits[] __asm__("losHitsSorted");
        SfLosHit *first = sorted_hits[0];

        los->hit_ec = 1;
        los->distance_e8 = first->distance_04;
        los->face_110 = *first->face_4c;
        los->point_f0 = first->point_20;
        los->normal_100 = first->normal_10;
    }
    for (i = 0; i < losSortedCount; i++) {
        hit = losHitsSorted[i];
        if (hit->distance_04 > losEndPointZ || hit->type_08 != 2) {
            losBlocker = hit;
            return;
        }
        if (hit->distance_04 < losEndPointZ + 20) {
            id = hit ? (*(uint16_t *)(hit->anim_48 + 20) & 0x3FF) : -1;
            if (losWindowCount >= 7)
                return;
            losWindowHits[losWindowCount] = hit;
            losWindowArray[losWindowCount++] = (uint8_t *)gGobjArray[id];
        }
    }
}
