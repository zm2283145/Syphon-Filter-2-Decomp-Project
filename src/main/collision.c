#include "sf/recovered.h"

int32_t EGSCollideGetUntransformedBox(SfAddress anim, int32_t *box)
{
    int32_t result = EGSAnimGetBox((const SfAnim *)(uintptr_t)anim, 0, (SfBounds *)box);
    int32_t y;
    if (result != 0) {
        return result;
    }
    y = box[1];
    box[1] = -box[5];
    box[5] = -y;
    return 0;
}

/* collideTransformBox: SYPHON.MAP name; scales the transposed rotation axes by the box extents and transforms the box
   origin. Ported from SF3 main-b. gcc-2.7.2-cdk. */
int32_t collideTransformBox(uint8_t *box_, uint8_t *matrix_, uint8_t *out_)
{
    typedef struct SfBoxVector {
        int32_t vx, vy, vz, pad;
    } SfBoxVector;
    typedef struct SfCollideBox {
        SfBoxVector min;
        SfBoxVector max;
    } SfCollideBox;
    typedef struct SfCollideMatrix16 {
        int16_t m[3][3];
    } SfCollideMatrix16;
    typedef struct SfCollideBoxAxes {
        SfBoxVector origin;
        int32_t axis[3][4];
    } SfCollideBoxAxes;
    extern void EGSGeometry_TransformPoint(uint8_t *box, uint8_t *matrix, uint8_t *out);
#define box ((SfCollideBox *)box_)
#define matrix ((SfCollideMatrix16 *)matrix_)
#define out ((SfCollideBoxAxes *)out_)
    int32_t axis[3][4];

    axis[0][0] = matrix->m[0][0];
    axis[0][1] = matrix->m[1][0];
    axis[0][2] = matrix->m[2][0];
    axis[1][0] = matrix->m[0][1];
    axis[1][1] = matrix->m[1][1];
    axis[1][2] = matrix->m[2][1];
    axis[2][0] = matrix->m[0][2];
    axis[2][1] = matrix->m[1][2];
    axis[2][2] = matrix->m[2][2];
    out->axis[0][0] = EGSMathFIXMul(axis[0][0], box->max.vx - box->min.vx);
    out->axis[0][1] = EGSMathFIXMul(axis[0][1], box->max.vx - box->min.vx);
    out->axis[0][2] = EGSMathFIXMul(axis[0][2], box->max.vx - box->min.vx);
    out->axis[1][0] = EGSMathFIXMul(axis[1][0], box->max.vy - box->min.vy);
    out->axis[1][1] = EGSMathFIXMul(axis[1][1], box->max.vy - box->min.vy);
    out->axis[1][2] = EGSMathFIXMul(axis[1][2], box->max.vy - box->min.vy);
    out->axis[2][0] = EGSMathFIXMul(axis[2][0], box->max.vz - box->min.vz);
    out->axis[2][1] = EGSMathFIXMul(axis[2][1], box->max.vz - box->min.vz);
    out->axis[2][2] = EGSMathFIXMul(axis[2][2], box->max.vz - box->min.vz);
    EGSGeometry_TransformPoint(box_, matrix_, out_);
    return 0;
#undef box
#undef matrix
#undef out
}

int32_t EGSCollideGetTransformedBox(uint8_t *gobj, uint32_t unused, void *box)
{
    extern int32_t EGSCollideGetUntransformedBox(uint8_t *gobj, int32_t *box);
    extern void collideTransformBox(int32_t *box, SfMatrixTranslation32View *matrix, void *out);
    int32_t local[8];
    SfMatrixTranslation32View matrix;
    const SfFrame *frame = *(const SfFrame **)(gobj + 12);
    EGSCollideGetUntransformedBox(gobj, local);
    EGSFrameGetMatrix(frame, 0, &matrix);
    collideTransformBox(local, &matrix, box);
    return 0;
}

int32_t iCollisionGobj2Faces(uint8_t *gobj)
{
    typedef struct Detector {
        uint8_t pad000[48];
        int32_t origin[4];
        uint8_t pad040[64];
        int32_t position[4];
        uint8_t pad090[160];
        int32_t resultOrigin[4];
        int32_t resultPosition[4];
        int32_t displacement[4];
        uint8_t pad160[4];
        uint32_t contact;
        void *faces;
    } Detector;
    typedef struct CollideInfo {
        uint8_t type;
        uint8_t pad001[287];
        Detector *current, *alternate, *preferred;
        uint8_t pad12c[4];
        Detector *secondary;
    } CollideInfo;
    typedef struct Runtime {
        struct Vec4 { int32_t x, y, z, pad; } origin;
        uint8_t pad010[64];
        struct Vec4 position;
        uint8_t pad060[256];
        CollideInfo *collision;
    } Runtime;
    typedef struct {
        uint8_t pad000[12];
        Runtime *runtime;
    } Object;
    extern int32_t iCollisionGobjUpdateDetectorsInfo(Object *);
    extern int32_t iCollisionGobjUpdateStiffDetectorInfo(Object *, uint8_t);
    extern void CollisionGobjSetPushDetector(Object *, int32_t);
    extern void MovementGobjUpdateVelocity(Object *, int32_t, int32_t);
    extern void registerContact(Object *, int32_t, Detector *, void *, uint32_t);
    extern void solveContact(Object *, Detector *, int32_t, void *, uint32_t *);
    Object *object = (Object *)gobj;
    CollideInfo *collision = object->runtime->collision;
    Detector *detector, *current;
    register Detector *selected __asm__("$5");
    struct Vec4 origin, position;
    uint32_t disabled;

    iCollisionGobjUpdateDetectorsInfo(object);
    iCollisionGobjUpdateStiffDetectorInfo(object, 1);
    detector = collision->current;
    if (detector && object->runtime->collision->type == 3)
        registerContact(object, 0, detector, detector->faces, detector->contact);
    detector = collision->secondary;
    if (detector)
        registerContact(object, 0, detector, detector->faces, detector->contact);
    MovementGobjUpdateVelocity(object, 1, 0);
    if (object->runtime->collision->type == 3) {
        if (!collision->alternate)
            CollisionGobjSetPushDetector(object, -1);
        collision->current = collision->alternate;
        CollisionGobjSetPushDetector(object, 0);
    }
    iCollisionGobjUpdateStiffDetectorInfo(object, 0);

    origin = object->runtime->origin;
    position = object->runtime->position;
    selected = collision->preferred;
    __asm__ ("" : "=r"(selected) : "0"(selected));
    detector = selected;
    if (!selected) {
        selected = collision->current;
        __asm__ ("" : "=r"(selected) : "0"(selected));
        detector = selected;
    }
    current = collision->current;
    if (detector) {
        detector->resultOrigin[0] = origin.x + detector->origin[0];
        detector->resultOrigin[1] = origin.y + detector->origin[1];
        detector->resultOrigin[2] = origin.z + detector->origin[2];
        detector->resultPosition[0] = position.x + detector->position[0];
        detector->resultPosition[1] = position.y + detector->position[1];
        detector->resultPosition[2] = position.z + detector->position[2];
        detector->displacement[0] = 0;
        detector->displacement[1] = 0;
        detector->displacement[2] = 0;
        if (detector != collision->preferred) {
            detector->contact = 0;
            current->contact = 0;
        } else {
            solveContact(object, detector, 0x7fffffff, current->faces, &current->contact);
        }
        if (current->contact) {
            /* Retail retains this disabled branch rather than folding it away. */
            disabled = 0;
            __asm__ ("" : "=r"(disabled) : "0"(disabled));
            if (!disabled) {
                position.x += detector->displacement[0];
                position.y += detector->displacement[1];
                position.z += detector->displacement[2];
                object->runtime->position = position;
            }
        }
    }
    return 1;
}

void CollisionGobjSetPushDetector(uint8_t *gobj, int32_t which)
{
    uint8_t *info;
    uint8_t *det;
    int32_t best;
    int32_t n;
    if (gobj == 0) return;
    gobj = *(uint8_t **)(gobj + 0xC);
    if (gobj == 0) return;
    info = *(uint8_t **)(gobj + 0x160);
    if (info == 0) return;
    if (which < 0) {
        best = 0x7FFFFFFF;
        for (det = *(uint8_t **)(info + 0x134); det != 0; det = *(uint8_t **)(det + 0x16C)) {
            int32_t d = *(int32_t *)(det + 0x34) - *(int16_t *)(det + 0x14);
            if (d < best) {
                best = d;
                *(uint8_t **)(info + 0x124) = det;
            }
        }
    } else if (which == 0) {
        *(uint8_t **)(info + 0x124) = 0;
    } else {
        n = 1;
        det = *(uint8_t **)(info + 0x134);
        if (which != 1) {
        loop:
            if (det != 0) {
                n++;
                det = *(uint8_t **)(det + 0x16C);
                if (n != which) goto loop;
            }
        }
        *(uint8_t **)(info + 0x124) = det;
    }
}

/* iCollisionGobjUpdateDetectorsInfo: SYPHON.MAP name by position (SF2 0x8008A940, same size and callees
 * EGSFrameTransformPoint, MovementBasicInfoUpdateCurrent, MovementBasicInfoUpdate, EGSMath_VectorModulus,
 * EGSMathINT_VectorScaleToLength). Moves the collision detectors (collision work +0x120 main, +0x130 root,
 * +0x134 list linked through +0x16C) to their skeleton frame points relative to the object position; for
 * detector kind 3 the main detector's movement is clamped to 16 units. mCollisionDetectorOffset (SF2 rdata 0x8010AA60,
 * the zero offset added to frame points) is an authored name (port of SF3 main-b). Always returns 1. */
int32_t iCollisionGobjUpdateDetectorsInfo(uint8_t *gobj)
{
    extern const SfDetVec mCollisionDetectorOffset;
    extern void EGSMath_VectorModulus(SfDetVec *vector, int32_t *modulus);
    extern void EGSMathINT_VectorScaleToLength(int32_t *vector, int32_t length, SfDetVec *output);
    SfDetVec position;
    SfDetVec offset;
    SfDetVec point;
    SfDetVec target;
    SfDetVec move;
    int32_t length;
    uint8_t *info;
    uint8_t *det;

    offset = mCollisionDetectorOffset;
    info = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 352);
    position = **(SfDetVec **)(gobj + 12);
    det = *(uint8_t **)(info + 288);
    if (det != 0) {
        EGSFrameTransformPoint((uint32_t *)(det + 4), *(SfFrame **)det, 0, (uint32_t *)&point);
        target.x = point.x - position.x;
        target.y = point.y - position.y;
        target.z = point.z - position.z;
        target.x += offset.x;
        target.y += offset.y;
        target.z += offset.z;
        MovementBasicInfoUpdateCurrent((uint32_t *)(det + 48));
        MovementBasicInfoUpdate((uint32_t *)(det + 48), (SfOffset4 *)&target);
        if (**(uint8_t **)(*(uint8_t **)(gobj + 12) + 352) == 3) {
            move.x = *(int32_t *)(det + 112) - *(int32_t *)(det + 48);
            move.y = *(int32_t *)(det + 116) - *(int32_t *)(det + 52);
            move.z = *(int32_t *)(det + 120) - *(int32_t *)(det + 56);
            EGSMath_VectorModulus(&move, &length);
            if (length >= 17) {
                EGSMathINT_VectorScaleToLength((int32_t *)(det + 128), 16, &move);
            }
            target.x = *(int32_t *)(det + 48) + move.x;
            target.y = *(int32_t *)(det + 52) + move.y;
            target.z = *(int32_t *)(det + 56) + move.z;
            MovementBasicInfoUpdate((uint32_t *)(det + 48), (SfOffset4 *)&target);
        }
    }
    det = *(uint8_t **)(info + 304);
    if (det != 0) {
        EGSFrameTransformPoint((uint32_t *)(det + 4), *(SfFrame **)(*(uint8_t **)(gobj + 8) + 12), 0, (uint32_t *)&point);
        target.x = point.x - position.x;
        target.y = point.y - position.y;
        target.z = point.z - position.z;
        MovementBasicInfoUpdateCurrent((uint32_t *)(det + 48));
        MovementBasicInfoUpdate((uint32_t *)(det + 48), (SfOffset4 *)&target);
    }
    for (det = *(uint8_t **)(info + 308); det != 0; det = *(uint8_t **)(det + 364)) {
        if (det != *(uint8_t **)(info + 288)) {
            EGSFrameTransformPoint((uint32_t *)(det + 4), *(SfFrame **)det, 0, (uint32_t *)&point);
            target.x = point.x - position.x;
            target.y = point.y - position.y;
            target.z = point.z - position.z;
            target.x += offset.x;
            target.y += offset.y;
            target.z += offset.z;
            MovementBasicInfoUpdateCurrent((uint32_t *)(det + 48));
            MovementBasicInfoUpdate((uint32_t *)(det + 48), (SfOffset4 *)&target);
        }
    }
    return 1;
}

/* iCollisionGobjUpdateStiffDetectorInfo: SYPHON.MAP name by position (SF2 0x8008AC4C, same size and callees
 * CASGetHipMotion, EGSFrameTransformVector, MovementBasicInfoUpdateCurrent, MovementBasicInfoUpdate,
 * JoystickGobjAlterHipMotion). Keeps the stiff detector (collision work +0x128/+0x12C) in step with the hip motion:
 * while a hip motion plays (mode 1, no pending push) it moves the detector to the hip height (scaled down for
 * crawling models), sets the push vector from the hip X/Z motion and copies the previous detector's face list;
 * with no hip motion and mode 0 it restores the detector relative to the previous one. Always returns 1. Field
 * names are authored. */
int32_t iCollisionGobjUpdateStiffDetectorInfo(uint8_t *gobj, uint8_t mode)
{
    extern int8_t *CASGetHipMotion(int32_t id);
    extern void JoystickGobjAlterHipMotion(uint8_t *gobj, int32_t *push);
    /* Both branches end by setting the detector height; written per branch (cross-jumped into one tail in retail). */
#define iCollisionStiffSetHeight(gobj, stiff) { \
        int32_t height = *(int16_t *)(*(uint8_t **)((gobj) + 12) + 274) - *(int16_t *)(*(uint8_t **)((gobj) + 12) + 266); \
        *(int16_t *)((stiff) + 22) = height; \
    }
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
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 352);
    int8_t *hip = CASGetHipMotion(*(int16_t *)(gobj + 2));
    uint8_t *stiff;
    uint8_t *prev;
    SfStiffVec v;
    int32_t reserved[6];
    int32_t scale;
    int32_t i;

    if (hip != 0 && mode == 1 && *(int32_t *)(info + 8) == 0 && *(int32_t *)(info + 12) == 0
        && *(int32_t *)(info + 16) == 0) {
        if (*(uint8_t **)(info + 296) == 0) {
            *(uint8_t **)(info + 296) = *(uint8_t **)(info + 300);
            *(uint8_t **)(info + 300) = 0;
        }
        stiff = *(uint8_t **)(info + 296);
        if (stiff == 0) {
            return 1;
        }
        if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 36) && **(int32_t **)(gobj + 8) == 0) {
            scale = 1024;
        } else {
            scale = 4096;
        }
        v.x = 0;
        {
            int32_t lift = hip[1] * scale / 4096;
            v.y = *(int16_t *)(stiff + 20) - lift;
        }
        v.z = 0;
        EGSFrameTransformVector((uint32_t *)&v, *(SfFrame **)(*(uint8_t **)(gobj + 8) + 12), 0, (uint32_t *)&v);
        MovementBasicInfoUpdateCurrent((uint32_t *)(stiff + 48));
        MovementBasicInfoUpdate((uint32_t *)(stiff + 48), (SfOffset4 *)&v);
        {
            int32_t hx = hip[0];
            *(int32_t *)(info + 12) = 0;
            *(int32_t *)(info + 8) = -(hx << 12);
        }
        *(int32_t *)(info + 16) = -(hip[2] << 12);
        JoystickGobjAlterHipMotion(gobj, (int32_t *)(info + 8));
        if (*(uint8_t **)(info + 288) != 0) {
            *(int32_t *)(stiff + 356) = *(int32_t *)(*(uint8_t **)(info + 288) + 356);
            for (i = 0; i < 18; i++) {
                (*(int32_t **)(stiff + 360))[i] = (*(int32_t **)(*(uint8_t **)(info + 288) + 360))[i];
            }
        } else {
            *(int32_t *)(stiff + 356) = 0;
        }
        *(uint8_t **)(info + 288) = stiff;
        info[284] = 1;
        info[285] = 1;
        info[286] = 1;
        iCollisionStiffSetHeight(gobj, stiff);
    } else {
        if (hip != 0 || mode != 0) {
            return 1;
        }
        if (*(uint8_t **)(info + 300) == 0) {
            *(uint8_t **)(info + 300) = *(uint8_t **)(info + 296);
            *(uint8_t **)(info + 296) = 0;
        }
        stiff = *(uint8_t **)(info + 296);
        if (stiff == 0) {
            return 1;
        }
        if (*(uint8_t **)(info + 288) == 0) {
            goto done;
        }
        v.x = 0;
        v.y = 0;
        v.z = 0;
        prev = *(uint8_t **)(info + 288);
        v.y = *(int32_t *)(prev + 116) - *(int16_t *)(prev + 20) + *(int16_t *)(stiff + 20);
        MovementBasicInfoUpdateCurrent((uint32_t *)(stiff + 48));
        MovementBasicInfoUpdate((uint32_t *)(stiff + 48), (SfOffset4 *)&v);
        iCollisionStiffSetHeight(gobj, stiff);
    }
done:
    return 1;
#undef BIT_ARRAY_TEST
#undef iCollisionStiffSetHeight
}

int32_t CollisionInit(void)
{
    FriendlyInit();
    return 1;
}

uint32_t CollisionGobjGetInfo(SfAddress gobj, uint32_t *info)
{
    SfAddress collision;
    if (gobj == 0) {
        return 0;
    }
    collision = *(SfAddress *)(uintptr_t)(gobj + 0xcu);
    if (collision != 0) {
        *info = *(uint32_t *)(uintptr_t)(collision + 0x160u);
        return 1;
    }
    return 0;
}

uint32_t CollisionGobjSetMode(const SfCollisionGobj *gobj, const uint8_t *mode)
{
    SfCollisionModeRoot *root = (SfCollisionModeRoot *)(uintptr_t)gobj->collision_0c;
    uint8_t *destination = (uint8_t *)(uintptr_t)root->mode_pointer_160;
    *destination = *mode;
    return 1;
}

void CollisionGobjAllowSlidingFlag(uint8_t *gobj, int32_t flag)
{
    uint8_t *p = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160);
    *(uint32_t *)(p + 4) = (*(uint32_t *)(p + 4) & ~2) | ((flag & 1) << 1);
}

void *CollisionGobjGetFaceBelow(uint8_t *gobj)
{
    uint8_t *p = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160);
    void *r = p + 0x138;
    if (*(int32_t *)(p + 0x14C) == 0)
        r = 0;
    return r;
}

/* sf_collision_gobj_get_mode_word (authored name; retail-only helper after CollisionGobjGetFaceBelow with no prototype
 * SYPHON.MAP counterpart): returns the 16-bit word at +2 of the gobj's collision mode block (collision +0x160). */
int32_t sf_collision_gobj_get_mode_word(uint8_t *gobj)
{
    return *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) + 2);
}

/* sf_collision_gobj_clamp_by_mode_word (authored name; retail-only helper with no prototype SYPHON.MAP counterpart):
 * unless the gobj's info flags (+8 -> +0x14) have bit 24 set, clamps value to the collision mode word
 * (sf_collision_gobj_get_mode_word) plus extra when that is positive. */
int32_t sf_collision_gobj_clamp_by_mode_word(uint8_t *gobj, int32_t value, int32_t extra)
{
    extern int32_t sf_collision_gobj_get_mode_word(uint8_t *gobj);
    int32_t word;

    if (!(*(uint32_t *)(*(uint8_t **)(gobj + 8) + 0x14) & 0x1000000)) {
        word = sf_collision_gobj_get_mode_word(gobj);
        if (word > 0) {
            word += extra;
            if (word > 0 && word < value) {
                value = word;
            }
        }
    }
    return value;
}

/* iCollisionGobjFaceScreenDepth: GUESSED name (SF3-only routine between GobjClampByInfoField2 and CollisionAnimFaceGetTextureClass, no SYPHON.MAP counterpart). For player 1/2 gobjs it averages EGSFastCalculateZ over the face vertices in the gobj camera's world-to-screen transform (sum>>4, or sum*3>>6 for quads), clamped at 0. */
int32_t iCollisionGobjFaceScreenDepth(uint8_t *gobj, void *face_arg)
{
    typedef struct SfFaceDepthVertex { int16_t x, y, z; } SfFaceDepthVertex;

    typedef struct SfFaceDepthFace {
        uint8_t pad_00[20];
        int32_t count_14;
        SfFaceDepthVertex *verts_18[4];
    } SfFaceDepthFace;

    extern uint8_t *gPlayerInfo;

    extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x55C");

    extern void PushMatrix(void);

    extern void PopMatrix(void);

    extern void EGSDisplaySetupTransformWorldToScreen(uint8_t *camera);

    extern int32_t EGSFastCalculateZ(int32_t x, int32_t y, int32_t z);
#define face ((SfFaceDepthFace *)face_arg)
    int32_t result = 0;
    int32_t sum;
    int32_t i;
    int32_t n;
    uint8_t *camera;
    SfFaceDepthVertex **verts;

    if (face != 0 && (gobj == gPlayerInfo || gobj == gPlayer2Gobj[0])) {
        sum = 0;
        i = 0;
        camera = **(uint8_t ***)(*(uint8_t **)(gobj + 32) + 224);
        n = face->count_14;
        verts = face->verts_18;
        PushMatrix();
        EGSDisplaySetupTransformWorldToScreen(camera);
        for (; i < n; i++) {
            sum += EGSFastCalculateZ(verts[i]->x, verts[i]->y, verts[i]->z);
        }
        PopMatrix();
        if (n == 4) {
            result = (sum * 3) >> 6;
        } else {
            result = sum >> 4;
        }
        if (result < 0) {
            result = 0;
        }
    }
    return result;
#undef face
}

/* CollisionGobjSetFaceDepthInfo: SF3 port (relocation-masked match); the name is
 * an SF3 guess from its callers and the depth it stores. */
void CollisionGobjSetFaceDepthInfo(uint8_t *gobj, uint8_t *face)
{
    extern int32_t iCollisionGobjFaceScreenDepth(uint8_t *gobj, uint8_t *face);
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 352);

#ifdef SF_PS1_MATCHING
    {
        /* Retail keeps the incoming face in a1 until the two info loads finish. */
        register uint8_t *incoming __asm__("$5") = face;
        __asm__ __volatile__("" : "=r"(incoming) : "0"(incoming), "r"(info));
        face = incoming;
    }
#endif
    if (face != 0) {
        EGSMiscMemcpy(info + 312, face, 10);
        *(int16_t *)(info + 2) = iCollisionGobjFaceScreenDepth(gobj, face);
    } else {
        *(int32_t *)(info + 332) = 0;
        *(int16_t *)(info + 2) = 0;
    }
}

int32_t CollisionAnimFaceGetTextureClass(uint8_t *face)
{
    uint32_t bits;
    uint32_t tag, mask;
    int32_t idx, word;
    uint8_t *p;
    if ((int32_t)((((uint32_t)*(uint16_t *)(face + 0x12) << 18) >> 22) - 1) < 0 || *(int32_t *)face != 0) {
        bits = (uint32_t)(face + 0x12);
        tag = bits & 3;
        idx = 15;
        if (tag) {
            idx = tag * 8 + 15;
            bits &= ~3u;
        }
        word = idx >> 5;
        mask = 1u << (idx & 0x1f);
        if (((uint32_t *)bits)[word] & mask)
            return 0;
        p = *(uint8_t **)(face + 4);
        return *(*(int32_t *)(face + 0x14) == 4 ? p - 2 : p - 13) & 0x1F;
    }
    return 0;
}

uint32_t CollisionGobjBasicInit(SfAddress gobj, int16_t mode, int32_t a, int32_t b, int32_t c, int32_t d)
{
    SfAddress collision;
    if (gobj == 0) {
        return 0;
    }
    collision = *(SfAddress *)(uintptr_t)(gobj + 0xcu);
    if (collision == 0) {
        return 0;
    }
    *(uint8_t *)(uintptr_t)(collision + 0x102u) = 2;
    *(int16_t *)(uintptr_t)(collision + 0x106u) = mode;
    if (a < 0) {
        a = 0;
    }
    if (b < 0) {
        b = 4096;
    }
    if (c < 0) {
        c = 0;
    }
    if (d < 0) {
        d = 4096;
    }
    *(int16_t *)(uintptr_t)(collision + 0x118u) = a;
    *(int16_t *)(uintptr_t)(collision + 0x11au) = b;
    *(int16_t *)(uintptr_t)(collision + 0x11cu) = c;
    *(int16_t *)(uintptr_t)(collision + 0x11eu) = d;
    *(uint32_t *)(uintptr_t)(collision + 0x154u) = 0;
    return 1;
}

/* CollisionGobj2ConstrainingEdge: SYPHON.MAP name by position (SF2 order CollisionGobjBasicInit, CollisionGobj2ConstrainingEdge, CollisionGobjSetGrabInfo; same size, callees GTEMath_VectorNormal and EGSMathFIXMul x12). Tests the gobj's reference point(s) (body position, or the two hand bones for object type 8, plus an offset) against an edge plane through 'point' along 'edge': sets the two hit flags and the push-out vector (halved when both sides hit). The dot product goes through an addressable local (EDGE_DOT macro) as retail reloads it after each push store. Parameter names are authored. */
void CollisionGobj2ConstrainingEdge(uint8_t *gobj, int32_t radius, int32_t radius_hand, int32_t *offset,
                                    int32_t *point, int32_t *edge, uint8_t *hit_a, uint8_t *hit_b,
                                    int32_t *push)
{
    typedef struct SfEdgeCVec { int32_t x, y, z, w; } SfEdgeCVec;
#define EDGE_DOT(a, b, out) (*(out) = EGSMathFIXMul((a)->x, (b)->x) + EGSMathFIXMul((a)->y, (b)->y) + EGSMathFIXMul((a)->z, (b)->z))
    SfEdgeCVec a;
    SfEdgeCVec b;
    SfEdgeCVec n;
    SfEdgeCVec end;
    SfEdgeCVec d;
    int32_t dot;
    int32_t dist;
    int32_t r;
    uint8_t ha = 0;
    uint8_t hb = 0;
    int32_t *p;

    if (push) {
        push[0] = 0;
        push[1] = 0;
        push[2] = 0;
    }
    if (*(*(uint8_t **)(gobj + 16) + 12) == 8) {
        p = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
        a.x = p[5];
        a.y = p[6];
        a.z = p[7];
        a.y = -a.y;
        a.x += offset[0];
        a.y += offset[1];
        a.z += offset[2];
        p = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 8);
        b.x = p[5];
        b.y = p[6];
        b.z = p[7];
        b.y = -b.y;
        b.x += offset[0];
        b.y += offset[1];
        b.z += offset[2];
        r = radius_hand;
    } else {
        p = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        a.x = p[5];
        a.y = p[6];
        a.z = p[7];
        a.y = -a.y;
        a.x += offset[0];
        a.y += offset[1];
        a.z += offset[2];
        b = a;
        r = radius;
    }
    GTEMath_VectorNormal((uint32_t *)edge, (uint32_t *)&n);
    end.x = point[0] + edge[0];
    end.y = point[1] + edge[1];
    end.z = point[2] + edge[2];
    d.x = point[0] - a.x;
    d.y = point[1] - a.y;
    d.z = point[2] - a.z;
    EDGE_DOT(&d, &n, &dot);
    dist = -dot;
    if (dist < r) {
        ha = 1;
        if (push) {
            push[0] = EGSMathFIXMul(n.x, r - dist);
            push[1] = EGSMathFIXMul(n.y, r + dot);
            push[2] = EGSMathFIXMul(n.z, r + dot);
        }
    }
    d.x = end.x - b.x;
    d.y = end.y - b.y;
    d.z = end.z - b.z;
    EDGE_DOT(&d, &n, &dot);
    if (dot < r) {
        hb = 1;
        if (push) {
            push[0] = EGSMathFIXMul(n.x, -r + dot);
            push[1] = EGSMathFIXMul(n.y, -r + dot);
            push[2] = EGSMathFIXMul(n.z, -r + dot);
        }
    }
    if (push && ha && hb) {
        push[0] /= 2;
        push[1] /= 2;
        push[2] /= 2;
    }
    if (hit_a) {
        *hit_a = ha;
    }
    if (hit_b) {
        *hit_b = hb;
    }
}

/* CollisionGobjSetGrabInfo: SYPHON.MAP name. Installs a new grab-info record in the gobj's collision mode block
 * (+0x118). The record's type comes from the previous record when flag 0x100 is set (and that type is valid),
 * otherwise from the low byte of its flags; its id is taken from the gobj's current grab target. Records of type
 * 15 or above are rejected (the slot is cleared and 0 returned). When the type and id are unchanged the previous
 * record's position/orientation vectors and valid bit are carried over. Field names are authored. */
int32_t CollisionGobjSetGrabInfo(uint8_t *gobj, void *info_arg)
{
    typedef struct SfGrabVec { int32_t x, y, z, w; } SfGrabVec;
    typedef struct SfGrabInfo {
        uint32_t flags_00;
        uint8_t pad_04[20];
        int32_t word_18;
        int32_t word_1c;
        SfGrabVec vec_20;
        uint32_t valid_30 : 1;
        int8_t type_31;
        SfGrabVec vec_34;
        int32_t id_44;
        int32_t word_48;
        SfGrabVec vec_4c;
        SfGrabVec vec_5c;
    } SfGrabInfo;
    SfGrabInfo *info = info_arg;
    SfGrabInfo *old;
    int8_t type;
    int32_t id;
    int32_t target;
    int32_t result = 1;

    if (info) {
        old = *(SfGrabInfo **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 352) + 280);
        info->word_48 = 0;
        if (old) {
            type = old->type_31;
            id = old->id_44;
        } else {
            type = -1;
            id = 0;
        }
        if ((info->flags_00 & 0x100) && type >= 0) {
            info->type_31 = type;
        } else {
            info->type_31 = *(uint8_t *)&info->flags_00;
        }
        target = 0;
        if (*(uint8_t **)(*(uint8_t **)(gobj + 12) + 388)) {
            target = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 388) + 8) + 12);
        }
        info->id_44 = target;
        if ((uint8_t)info->type_31 < 15) {
            info->word_18 = 0;
            info->word_1c = 0;
            if (info->type_31 == type && info->id_44 == id) {
                info->valid_30 = old->valid_30;
                info->vec_20 = old->vec_20;
                info->vec_34 = old->vec_34;
                info->vec_4c = old->vec_4c;
                info->vec_5c = old->vec_5c;
            } else {
                info->valid_30 = 0;
            }
        } else {
            info = 0;
            result = 0;
        }
    }
    *(SfGrabInfo **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 352) + 280) = info;
    return result;
}

/* CollisionGobjSetModeGrab: name from the SF2 prototype SYPHON.MAP (neighbour after CollisionGobjBasicInit, same 228-byte size as SF2 0x80090204); switches a game object's collision mode into/out of grab (mode 1), remembering the previous mode. */
int32_t CollisionGobjSetModeGrab(uint8_t *gobj, uint32_t grab)
{
    extern uint8_t CollisionGobjSetGrabInfo(uint8_t *gobj, uint32_t grab);
    uint8_t value;
    uint8_t *mode;
    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0 || *(uint8_t **)(*(uint8_t **)(gobj + 12) + 0x160) == 0) {
        return 0;
    }
    if (!CollisionGobjSetGrabInfo(gobj, grab)) {
        return 0;
    }    if (grab == 0) {
        mode = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 0x160);
        if (mode[0] == 1) {
            mode[0] = mode[1];
        }
    } else {
        uint8_t *m = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 0x160);
        value = m[0];
        if (value != 1) {
            m[1] = value;
        }
        **(uint8_t **)(*(uint8_t **)(gobj + 12) + 0x160) = 1;
    }
    return 1;
}

int32_t iCollisionGobjUpdateModeGrab(uint8_t *input)
{
#define WORD(base, offset) (*(int32_t *)((base) + (offset)))
#define POINTER(base, offset) (*(uint8_t **)((base) + (offset)))
#define VECTOR(base, offset) (*(GrabVector *)((base) + (offset)))
#define PHYS() (*(uint8_t *volatile *)(gobj + 12))
#define FRAME(base, offset) (*(SfFrame **)((base) + (offset)))
#define TRANSFORM(vector, frame, relative, out) \
    EGSFrameTransformPoint((const uint32_t *)(vector), (frame), (relative), (uint32_t *)(out))

    typedef struct {
        int32_t x, y, z;
        uint32_t opaque;
    } GrabVector;
    typedef void (*GrabStart)(uint8_t *, void *);
    extern void iCollisionGobjUpdateDetectorsInfo(uint8_t *);
    extern void iCollisionGobjUpdateStiffDetectorInfo(uint8_t *, int32_t);
    extern void CollisionGobjSetPushDetector(uint8_t *, int32_t);
    extern int32_t CollisionGobjSetModeGrab(uint8_t *, uint32_t);
    extern void MovementGobjUpdateVelocity(char *, unsigned char, unsigned char);
    extern uint8_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *);
    extern void CollisionGobj2ConstrainingEdge(uint8_t *, int32_t, int32_t, int32_t *,
                                             int32_t *, int32_t *, uint8_t *, uint8_t *, int32_t *);
    extern void EGSMathINT_VectorClipToLength(int32_t *, int32_t, int32_t *);
    extern GrabVector sf_grab_mode_zero[];
    struct {
        GrabVector hand, target, request, push, delta, correction;
        GrabVector rotation;
        volatile int32_t angle;
    } scratch;
    register uint8_t *gobj __asm__("$18") = input;
    register uint8_t *grab __asm__("$16");
    register uint8_t *item __asm__("$17");
    uint8_t *physics;
    uint8_t *bone;
    uint8_t *detector;
    GrabStart on_start;
    int32_t tick, limit, gain, maximum, y, z, angle, yaw;
    uint8_t use_normal;
    SfFrame *relative;

    __asm__("" : "=r"(gobj) : "0"(gobj));
    if (!gobj)
        goto no_grab;
    {
        register uint8_t *initial __asm__("$2") = PHYS();
        __asm__("" : "=r"(initial) : "0"(initial));
        if (!initial)
            goto no_grab;
        grab = POINTER(initial, 352);
    }
    if (!grab)
        return 0;

    item = POINTER(grab, 296);
    iCollisionGobjUpdateDetectorsInfo(gobj);
    iCollisionGobjUpdateStiffDetectorInfo(gobj, 1);
    if (!POINTER(grab, 292))
        CollisionGobjSetPushDetector(gobj, -1);
    POINTER(grab, 288) = POINTER(grab, 292);
    CollisionGobjSetPushDetector(gobj, 0);
    iCollisionGobjUpdateStiffDetectorInfo(gobj, 0);
    WORD(item, 304) = WORD(PHYS(), 0) + WORD(item, 48);
    WORD(item, 308) = WORD(PHYS(), 4) + WORD(item, 52);
    {
        register uintptr_t source __asm__("$2") = (uintptr_t)PHYS();
        register int32_t item_z __asm__("$3");
        __asm__ volatile("lw %1,56(%2)\n\tlw %0,8(%0)\n\tsw $0,352(%2)"
                         : "=r"(source), "=&r"(item_z)
                         : "r"(item), "0"(source) : "memory");
        WORD(item, 312) = (int32_t)source + item_z;
    }
    grab = POINTER(POINTER(PHYS(), 352), 280);
    if (grab)
        goto update_grab;
no_grab:
    __asm__ volatile("" : : "r"(gobj));
    return 0;

update_grab:
    limit = WORD(grab, 20);
    if (limit >= 0 && WORD(grab, 72) >= limit) {
        CollisionGobjSetModeGrab(gobj, 0);
        return 1;
    }
    if (WORD(grab, 72) == 0) {
        on_start = *(GrabStart *)(grab + 24);
        if (on_start)
            on_start(gobj, POINTER(grab, 28));
    }
    {
        register char *move_object __asm__("$4");
        register int32_t keep_velocity __asm__("$2");
        physics = PHYS();
        keep_velocity = WORD(physics, 388);
        move_object = (char *)gobj;
        if (!keep_velocity) {
            __asm__ volatile("" : "=r"(keep_velocity) : "0"(keep_velocity));
            WORD(physics, 32) = 0;
            WORD(PHYS(), 36) = 0;
            WORD(PHYS(), 40) = 0;
            WORD(PHYS(), 96) = 0;
            WORD(PHYS(), 100) = 0;
            WORD(PHYS(), 104) = 0;
            WORD(PHYS(), 48) = 0;
            WORD(PHYS(), 52) = 0;
            WORD(PHYS(), 56) = 0;
            WORD(PHYS(), 112) = 0;
            WORD(PHYS(), 116) = 0;
            WORD(PHYS(), 120) = 0;
        }
        __asm__("" : "=r"(move_object) : "0"(move_object));
        MovementGobjUpdateVelocity(move_object, 1, 0);
    }

    bone = ((uint8_t **)POINTER(POINTER(gobj, 8), 24))[(int8_t)grab[49]];
    scratch.hand.x = WORD(bone, 20);
    y = WORD(bone, 24);
    scratch.hand.y = y;
    __asm__ volatile("" : : "m"(scratch.hand.y));
    z = WORD(bone, 28);
    scratch.hand.y = -y;
    scratch.hand.z = z;
    if (WORD(grab, 72) == 0 && (WORD(grab, 48) & 1) == 0) {
        VECTOR(grab, 32) = scratch.hand;
        WORD(grab, 48) |= 1;
        VECTOR(grab, 52) = scratch.hand;
        relative = FRAME(grab, 68);
        if (!relative)
            goto local_target_ready;
        TRANSFORM(&VECTOR(grab, 32), 0, relative, &VECTOR(grab, 76));
        VECTOR(grab, 92) = VECTOR(grab, 76);
    }
    {
        register SfFrame *current __asm__("$5") = FRAME(grab, 68);
        __asm__("" : "=r"(current) : "0"(current));
        if (current) {
            TRANSFORM(&VECTOR(grab, 76), current, 0, &VECTOR(grab, 32));
            TRANSFORM(&VECTOR(grab, 92), FRAME(grab, 68), 0, &VECTOR(grab, 52));
        }
    }

local_target_ready:
    scratch.target = VECTOR(grab, 32);
    if (WORD(grab, 0) & 512) {
        register uint8_t *edge __asm__("$2");
        register uint8_t *actor __asm__("$4");
        register int32_t extent __asm__("$5");
        register int32_t scale __asm__("$6");
        register int32_t *request __asm__("$7");
        register int32_t *end __asm__("$2");
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$8");
        register int32_t x __asm__("$8");
        register int32_t y __asm__("$9");
        register int32_t z __asm__("$10");
        edge = EdgeGobjGetUpdatedGrabEdge(gobj);
        __asm__ volatile("" : "=r"(edge) : "0"(edge));
        actor = gobj;
        extent = 32;
        scale = 4;
        request = &scratch.request.x;
        __asm__ volatile("" : "=r"(actor), "=r"(extent), "=r"(scale), "=r"(request)
                         : "0"(actor), "1"(extent), "2"(scale), "3"(request));
        item = edge;
        __asm__ volatile("" : "=r"(item) : "0"(item));
        end = (int32_t *)(item + 16);
        __asm__ volatile("" : "=r"(end) : "0"(end));
        first = scratch.target.x;
        __asm__ volatile("" : "=r"(first) : "0"(first));
        x = scratch.hand.x;
        y = scratch.hand.y;
        z = scratch.hand.z;
        __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z));
        scratch.request.x = first - x;
        __asm__ volatile("" : : "m"(scratch.request.x));
        first = scratch.target.y;
        second = scratch.target.z;
        __asm__ volatile("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
        scratch.request.y = first - y;
        scratch.request.z = second - z;
        CollisionGobj2ConstrainingEdge(actor, extent, scale, request,
                                     (int32_t *)item, end, 0, 0, &scratch.push.x);
        scratch.target.x += scratch.push.x;
        scratch.target.y += scratch.push.y;
        scratch.target.z += scratch.push.z;
        detector = POINTER(grab, 28);
        scratch.delta = sf_grab_mode_zero[0];
        use_normal = detector[125];
        if (use_normal) {
            if (use_normal == 1) {
                scratch.delta.x = -WORD(item, 32);
                scratch.delta.y = -WORD(item, 36);
                scratch.delta.z = -WORD(item, 40);
            } else {
                scratch.delta = VECTOR(item, 32);
            }
            VECTOR(POINTER(PHYS(), 344), 24) = scratch.delta;
        } else {
            scratch.delta = VECTOR(POINTER(PHYS(), 344), 24);
        }
        scratch.rotation = sf_grab_mode_zero[0];
        scratch.correction = VECTOR(PHYS(), 128);
        angle = ratan2(scratch.delta.x, scratch.delta.z);
        scratch.angle = angle;
        yaw = (angle - scratch.correction.y) & 4095;
        scratch.rotation.y = yaw;
        if (yaw > 2048)
            scratch.rotation.y = yaw - 4096;
        if (POINTER(gobj, 16)[12] == 8) {
            gain = 3481;
            maximum = 0x11C71C;
        } else {
            gain = 1024;
            maximum = 0x38E38;
        }
        scratch.rotation.y *= gain;
        if (scratch.rotation.y > maximum)
            scratch.rotation.y = maximum;
        else if (scratch.rotation.y < -maximum)
            scratch.rotation.y = -maximum;
        WORD(PHYS(), 208) += scratch.rotation.x;
        WORD(PHYS(), 212) += scratch.rotation.y;
        WORD(PHYS(), 216) += scratch.rotation.z;
    }

    scratch.delta.x = scratch.target.x - WORD(grab, 52);
    scratch.delta.y = scratch.target.y - WORD(grab, 56);
    scratch.delta.z = scratch.target.z - WORD(grab, 60);
    if (POINTER(gobj, 16)[12] == 8) {
        scratch.delta.x /= 2;
        scratch.delta.y /= 2;
        scratch.delta.z /= 2;
    } else {
        EGSMathINT_VectorClipToLength(&scratch.delta.x, 11, &scratch.delta.x);
    }
    {
        register int32_t updated_x __asm__("$2") = WORD(grab, 52);
        register int32_t delta_x __asm__("$3") = scratch.delta.x;
        __asm__ volatile("" : "=r"(delta_x) : "0"(delta_x));
        updated_x += delta_x;
        __asm__ volatile("" : "=r"(updated_x) : "0"(updated_x));
        WORD(grab, 52) = updated_x;
    }
    {
        register int32_t updated_y __asm__("$2") = WORD(grab, 56);
        register int32_t delta_y __asm__("$3") = scratch.delta.y;
        __asm__ volatile("" : "=r"(delta_y) : "0"(delta_y));
        updated_y += delta_y;
        __asm__ volatile("" : "=r"(updated_y) : "0"(updated_y));
        WORD(grab, 56) = updated_y;
    }
    {
        register int32_t updated_z __asm__("$2") = WORD(grab, 60);
        register int32_t delta_z __asm__("$3") = scratch.delta.z;
        __asm__ volatile("" : "=r"(delta_z) : "0"(delta_z));
        updated_z += delta_z;
        __asm__ volatile("" : "=r"(updated_z) : "0"(updated_z));
        WORD(grab, 60) = updated_z;
    }
    {
        register uint32_t first __asm__("$3") = WORD(grab, 52);
        register uint32_t hand __asm__("$2");
        register uint32_t scaled_x __asm__("$5");
        register uint32_t second __asm__("$4");
        register uint32_t scaled_y __asm__("$2");
        register uint32_t scaled_z __asm__("$2");
        __asm__ volatile("" : "=r"(first) : "0"(first));
        hand = scratch.hand.x;
        __asm__ volatile("" : "=r"(hand) : "0"(hand));
        first -= hand;
        scaled_x = first * 3;
        __asm__ volatile("" : "=r"(scaled_x) : "0"(scaled_x));
        scratch.correction.x = first;
        __asm__ volatile("" : : "m"(scratch.correction.x));
        second = WORD(grab, 56);
        hand = scratch.hand.y;
        __asm__ volatile("" : "=r"(second), "=r"(hand) : "0"(second), "1"(hand));
        scaled_x <<= 10;
        __asm__ volatile("" : "=r"(scaled_x) : "0"(scaled_x));
        second -= hand;
        scaled_y = second * 3;
        __asm__ volatile("" : "=r"(scaled_y) : "0"(scaled_y));
        scratch.correction.y = second;
        __asm__ volatile("" : : "m"(scratch.correction.y));
        first = WORD(grab, 60);
        second = scratch.hand.z;
        __asm__ volatile("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
        scaled_y <<= 10;
        __asm__ volatile("" : "=r"(scaled_y) : "0"(scaled_y));
        scratch.correction.x = scaled_x;
        scratch.correction.y = scaled_y;
        __asm__ volatile("" : : "m"(scratch.correction.x), "m"(scratch.correction.y));
        first -= second;
        scaled_z = first * 3072;
        __asm__ volatile("" : "=r"(scaled_z) : "0"(scaled_z));
        scratch.correction.z = first;
        __asm__ volatile("" : : "m"(scratch.correction.z));
        scratch.correction.z = scaled_z;
        __asm__ volatile("" : : "m"(scratch.correction.y), "m"(scratch.correction.z) : "memory");
        WORD(PHYS(), 80) += scaled_x;
        WORD(PHYS(), 84) += scratch.correction.y;
        WORD(PHYS(), 88) += scratch.correction.z;
    }
    relative = FRAME(grab, 68);
    if (relative)
        TRANSFORM(&VECTOR(grab, 52), 0, relative, &VECTOR(grab, 92));
    tick = WORD(grab, 72);
    if (tick <= 0x7FFFFFFE)
        WORD(grab, 72) = tick + 1;
    return 1;

#undef TRANSFORM
#undef FRAME
#undef PHYS
#undef VECTOR
#undef POINTER
#undef WORD
}

/* Sweep round 39: MAIN routines written fresh from the SF2 disassembly.
 * Each is compiled with gcc-2.7.2-psx and checked against its SF2 retail
 * address and SHA-256; the manifest records any assembler flags. Types and
 * helpers sit on each function's definition line so the routines share one
 * translation unit. */

/* ===== iCollisionGobjGrabEdgeInitCallback (SF2 0x80090AEC) ===== */
/* Edge-grab init callback: finds the grab point on the updated grab edge by
 * intersecting the hand position with the edge in XZ, offsets it along the edge
 * normal and its perpendicular, then stores the point and the hand position in
 * the grab record (and in the parent frame's space when one is attached).
 * The XZ intersection helper is the SF3 iEdgeINT_IsIntersectXZLine2Line form,
 * inlined as in retail. Fresh C from the SF2 disassembly. */
typedef struct SfGeVec { int32_t x, y, z, pad; } SfGeVec; static inline int iGeIsZero(int32_t *v) { return v[0] == 0 && v[1] == 0 && v[2] == 0; } static inline void iGeIntersect(SfEdgeLine *a, SfEdgeLine *b, uint8_t *intersects, int32_t *y, SfGeVec *point) { int32_t num; int32_t den; int32_t t; iEdgeXZCross(a, b, &num, &den); if (den != 0) *intersects = 1; else *intersects = 0; if (*intersects) { if (y || point) iEdgeXZFraction(&t, num, den); if (y) { *y = EGSMathFIXMul(b->dy, t); *y += b->y; } if (point) { ((int32_t *)point)[0] = EGSMathFIXMul(b->dx, t); point->y = b->dy; point->z = EGSMathFIXMul(b->dz, t); point->x += b->x; point->z += b->z; } } } typedef struct SfGeK { int32_t v; } SfGeK; static inline void iGeScale(int32_t *out, SfGeVec *in, SfGeK *k) { out[0] = EGSMathFIXMul(in->x, k->v); out[1] = EGSMathFIXMul(in->y, k->v); out[2] = EGSMathFIXMul(in->z, k->v); } void iCollisionGobjGrabEdgeInitCallback(uint8_t *gobj, uint8_t *grab)
{
    extern SfEdgeLine *EdgeGobjGetUpdatedGrabEdge(uint8_t *);
    SfGeVec pos;
    SfEdgeLine line;
    SfGeVec pt;
    uint8_t hit;
    int32_t y;
    SfEdgeLine *edge;
    uint8_t *frame;
    int32_t *p;

    if (grab == 0 || gobj == 0 || *(int32_t *)(gobj + 0xc) == 0)
        return;
    edge = EdgeGobjGetUpdatedGrabEdge(gobj);
    if (!(*(uint32_t *)(grab + 0x7c) & 1))
        return;
    if (*(uint32_t *)(grab + 0x30) & 1)
        return;
    frame = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[*(int8_t *)(grab + 0x31)];
    if (iGeIsZero((int32_t *)(grab + 4)) == 1) {
        pos.x = *(int32_t *)(frame + 0x14);
        pos.y = *(int32_t *)(frame + 0x18);
        pos.z = *(int32_t *)(frame + 0x1c);
        pos.y = -pos.y;
    } else {
        EGSFrameTransformPoint((uint32_t *)(grab + 4), (SfFrame *)frame, 0, (uint32_t *)&pos);
    }
    *(SfGeVec *)&line.x = pos;
    *(SfGeVec *)&line.dx = *(SfGeVec *)((uint8_t *)edge + 0x20);
    iGeIntersect(&line, edge, &hit, &y, &pt);
    pt.y = y;
    if (hit) {
        pt.y += *(int32_t *)(grab + 0x70);
        if (*(int32_t *)(grab + 0x6c) != 0 || *(int32_t *)(grab + 0x74) != 0) {
            SfGeVec v;
            SfGeVec scaled;

            v = *(SfGeVec *)((uint8_t *)edge + 0x10);
            v.y = 0;
            GTEMath_VectorNormal((uint32_t *)&v, (uint32_t *)&v);
            iGeScale((int32_t *)&scaled, &v, (SfGeK *)(grab + 0x6c));

            pt.x += scaled.x;
            pt.y += scaled.y;
            pt.z += scaled.z;
            if (*(int32_t *)(grab + 0x74) != 0) {
                SfGeVec perp;
                SfGeVec scaled2;

                perp.x = -v.z;
                perp.y = 0;
                perp.z = v.x;
                iGeScale((int32_t *)&scaled2, &perp, (SfGeK *)(grab + 0x74));

                pt.x += scaled2.x;
                pt.y += scaled2.y;
                pt.z += scaled2.z;
            }
        }
        *(SfGeVec *)(grab + 0x20) = pt;
        *(uint32_t *)(grab + 0x30) |= 1;
        p = (int32_t *)(grab + 0x34);
        p[0] = *(int32_t *)(frame + 0x14);
        p[1] = *(int32_t *)(frame + 0x18);
        p[2] = *(int32_t *)(frame + 0x1c);
        p[1] = -p[1];
        if (*(int32_t *)(grab + 0x44) != 0) {
            EGSFrameTransformPoint((uint32_t *)(grab + 0x20), 0, *(SfFrame **)(grab + 0x44), (uint32_t *)(grab + 0x4c));
            EGSFrameTransformPoint((uint32_t *)(grab + 0x34), 0, *(SfFrame **)(grab + 0x44), (uint32_t *)(grab + 0x5c));
        }
    }
}

/* Name and callee names from the SF2 prototype SYPHON.MAP (same 672-byte size and call sequence as SF2 0x8008C388). */
int32_t CollisionGobjSetModeEdgeGrab(uint8_t *gobj, SfGrabEdge *grab)
{
    extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj);
    extern void MovementGobjAttachToParent(uint8_t *gobj, int32_t parent);
    extern int32_t CollisionGobjSetModeGrab(uint8_t *gobj, SfGrabEdge *edge);
    extern uint8_t iCollisionGobjGrabEdgeInitCallback[];
    SfGrabMode *mode = *(SfGrabMode **)(*(uint8_t **)(gobj + 0x0c) + 0x160);
    int32_t *edge = EdgeGobjGetUpdatedGrabEdge(gobj);
    SfGrabEdge *target;
    SfEdgeVector position;
    SfEdgeVector delta;
    int32_t distance[2];
    int32_t first;
    uint8_t *frame;

    if (mode->current_118 == &mode->edges[0]) {
        mode->edges[1] = *grab;
        target = &mode->edges[1];
    } else {
        mode->edges[0] = *grab;
        target = &mode->edges[0];
    }
    if ((target->flags_7c & 2) && (*(SfGrabMode **)(*(uint8_t **)(gobj + 0x0c) + 0x160))->opaque_00[0] != 1) {
        frame = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x08);
        position.vx = *(int32_t *)(frame + 0x14);
        position.vy = *(int32_t *)(frame + 0x18);
        position.vz = *(int32_t *)(frame + 0x1c);
        position.vy = -position.vy;
        delta.vx = position.vx - edge[0];
        delta.vy = position.vy - edge[1];
        delta.vz = position.vz - edge[2];
        first = EGSMathFIXMul(delta.vx, edge[8]) + EGSMathFIXMul(delta.vz, edge[10]);
        frame = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x20);
        position.vx = *(int32_t *)(frame + 0x14);
        position.vy = *(int32_t *)(frame + 0x18);
        position.vz = *(int32_t *)(frame + 0x1c);
        position.vy = -position.vy;
        delta.vx = position.vx - edge[0];
        delta.vy = position.vy - edge[1];
        delta.vz = position.vz - edge[2];
        distance[0] = first;
        distance[1] = EGSMathFIXMul(delta.vx, edge[8]) + EGSMathFIXMul(delta.vz, edge[10]);
        if (abs(distance[0]) > abs(distance[1]))
            target->type_00 = 8;
        else
            target->type_00 = 2;
    }
    MovementGobjAttachToParent(gobj, edge[20]);
    *(uint32_t *)(*(uint8_t **)(gobj + 0x0c) + 0x104) &= ~0x200;
    CollisionGobjSetModeGrab(gobj, target);
    target->callback_18 = (SfAddress)iCollisionGobjGrabEdgeInitCallback;
    target->data_1c = target;
    return 1;
}

void CollisionGobjReleaseModeGrabCAS(uint32_t index)
{
    extern void MovementGobjDetachFromParent(uint8_t *gobj);
    extern void CollisionGobjSetModeGrab(uint8_t *gobj, uint32_t on);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    MovementGobjDetachFromParent(object);
    *(uint32_t *)(*(uint8_t **)(object + 12) + 0x104) |= 0x200;
    CollisionGobjSetModeGrab(object, 0);
}

int32_t iCollisionGobjUpdateModeDetectorMotion(uint8_t *gobj)
{
    extern void iCollisionGobj2Faces(uint8_t *gobj);
    iCollisionGobj2Faces(gobj);
    return 1;
}

/* iCollisionGobjUpdateFallState (SYPHON.MAP; LevelGetDeathLandDistance). Clears the landing flags (0x100 hard
 * landing, 0x200, 0x400, 0x80000) of the collision object and sets them again from the old flags, the drop from the
 * last ground height (+0x158 -> +0x170) and the level's death-landing distance; finally remembers the current
 * height as the last ground height while airborne/grabbing. Returns 1. Field and local names are authored. */
int32_t iCollisionGobjUpdateFallState(uint8_t *gobj)
{
#define FS_COLL(g) (*(uint8_t **)((g) + 0xC))
#define FS_FLAGS(g) (*(uint32_t *)(FS_COLL(g) + 0x154))
#define FS_GRABBING(g) ((g) && FS_COLL(g) && *(uint8_t **)(FS_COLL(g) + 0x160) && **(uint8_t **)(FS_COLL(g) + 0x160) == 1)
    typedef struct { int32_t vx, vy, vz, pad; } FsVector;
    FsVector velocity;
    FsVector position;
    int32_t deathDistance;
    uint32_t old;
    uint8_t wasHard, b17, b19;
    int32_t lastY;
    int32_t drop;

    deathDistance = LevelGetDeathLandDistance();
    old = FS_FLAGS(gobj);
    FS_FLAGS(gobj) = old & ~0x100;
    FS_FLAGS(gobj) &= ~0x200;
    FS_FLAGS(gobj) &= ~0x400;
    FS_FLAGS(gobj) &= ~0x80000;
    velocity = *(FsVector *)(FS_COLL(gobj) + 0x20);
    {
        uint8_t *coll = FS_COLL(gobj);
        lastY = *(int32_t *)(*(uint8_t **)(coll + 0x158) + 0x170);
        wasHard = (old >> 8) & 1;
        b17 = (old >> 17) & 1;
        b19 = (old >> 19) & 1;
        position.vx = *(int16_t *)(coll + 0x108);
        position.vy = *(int16_t *)(coll + 0x10A);
        position.vz = *(int16_t *)(coll + 0x10C);
    }
    if (FS_GRABBING(gobj) || *(int32_t *)(FS_COLL(gobj) + 0x184) != 0 || lastY == (int32_t)0x80000001) {
        drop = 0;
    } else {
        drop = lastY - position.vy;
    }
    if (wasHard || (deathDistance < drop && b19 && !b17)) {
        if (FS_FLAGS(gobj) & 2) {
            FS_FLAGS(gobj) |= 0x200;
        } else {
            FS_FLAGS(gobj) |= 0x80000;
            if (drop > 704) FS_FLAGS(gobj) |= 0x100;
        }
    } else if (b19 || velocity.vy < -73626) {
        if ((FS_FLAGS(gobj) & 0x40000) || FS_GRABBING(gobj)) {
            if (drop > 288) FS_FLAGS(gobj) |= 0x400;
        } else {
            FS_FLAGS(gobj) |= 0x80000;
        }
    }
    if ((FS_FLAGS(gobj) & 2) || FS_GRABBING(gobj) || *(int32_t *)(FS_COLL(gobj) + 0x184) != 0 || lastY == (int32_t)0x80000001) {
        *(int32_t *)(*(uint8_t **)(FS_COLL(gobj) + 0x158) + 0x170) = position.vy;
    }
    return 1;
#undef FS_COLL
#undef FS_FLAGS
#undef FS_GRABBING
}

/* iCollisionGobjBasicUpdateInAir (SYPHON.MAP name by position, SF2 prototype 0x8008C9A0 with the same size) */

/* iCollisionGobjBasicUpdateInAir (SYPHON.MAP name by position: SF2 prototype 0x8008C9A0, same size, between
 * iCollisionGobjUpdateFallState and iCollisionGobjUpdateRotation). Updates the airborne bits of the collision
 * flags (gobj+0xC -> +0x154) from the fall speed: on ground (bit 1) clears 0x80, bit 18 clears bit 17; slow
 * falls (<= 0x40000) or grounded objects set bit 17 unless bit 18 is set; fast falls while airborne set 0x80. */
void iCollisionGobjBasicUpdateInAir(uint8_t *gobj, int32_t fall)
{

#define AIR_FLAGS (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154))
    if (AIR_FLAGS & 2) AIR_FLAGS &= ~0x80;
    if (AIR_FLAGS & 0x40000) AIR_FLAGS &= ~0x20000;
    if (fall <= 0x40000 || (AIR_FLAGS & 2)) {
        if (!(AIR_FLAGS & 0x40000)) AIR_FLAGS |= 0x20000;
    }
    if (fall > 0x40000 && !(AIR_FLAGS & 2)) AIR_FLAGS |= 0x80;
#undef AIR_FLAGS
}
