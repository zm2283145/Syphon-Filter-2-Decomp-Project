#include "sf/recovered.h"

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

int HotboxCallback(uint8_t **info, int kind, uint8_t *obj)
{
    extern uint8_t ready[] __asm__("gLevelReady");
    extern uint8_t gMissionFailed[], D_8011F68C[];
    extern uint32_t *gbfHotboxOn;
    extern void CASRequestAction(int, int);
    extern void NPCEnableGenerator(int);
    extern void CollisionGobjSetLowCeilingBox(uint8_t *, void *);
    extern void JoystickSetCamtrollerModeFixedPosition(int, uint8_t, int, int, uint8_t);
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define H(p,n) (*(int16_t *)((p)+(n)))
#define FLAGS (*(uint32_t **)(PTR(obj,32)+1344))
    /* Fold the byte offset of an unaligned bit array into its bit index. */
#define BIT_SETUP(bits) \
    int index = id; \
    uint32_t *words = (bits); \
    uint32_t tag = (uintptr_t)words & 3; \
    int word; \
    uint32_t mask; \
    if (tag) { \
        index += tag << 3; \
        words = (uint32_t *)((uintptr_t)words & ~3u); \
    } \
    word = index >> 5; \
    mask = 1u << (index & 31)
#define TEST(bits) ({ BIT_SETUP(bits); (words[word] & mask) != 0; })
#define EVENT(n) SysPostMessage(1, 2, 65535, 65535, ((n) << 16) | (id & 65535), 0, 0, 0)
#define ACTION(n) CASRequestAction(H(obj,2), n)
    uint8_t *box;
    int id, type;
    uint8_t enter;

    if (!ready[0] || gMissionFailed[0] || H(PTR(obj,24),8) <= 0)
        return 0;
    box = *info;
    id = W(box,0) >> 20;
    type = W(box,0) & 255;
    enter = !TEST(FLAGS);
    if (TEST(gbfHotboxOn)) {
        if (type == 3) {
            if (!D_8011F68C[0])
                SysPostMessage(12, 4, 666, H(obj,2), 0, 0, 0, 0);
        } else if ((type == 4 || type == 5) || (type == 6 || type == 7) ||
                   type == 9 || (type == 10 || type == 11)) {
            uint8_t *state = PTR(PTR(obj,12),344);
            uint8_t *data = PTR(PTR(obj,32),220);
            if (!enter) {
                EVENT(4);
                switch (type) {
                case 6:
                case 11:
                    if (!--state[408])
                        ACTION(122);
                    if (type == 11) {
                        H(data,608) = 0;
                        H(data,610) = 0;
                        H(data,612) = 0;
                    }
                    break;
                case 7:
                    if (!--state[409])
                        ACTION(113);
                    break;
                case 4:
                    if (!--state[410])
                        ACTION(55);
                    break;
                case 5:
                    if (!--state[411])
                        ACTION(56);
                    break;
                case 9:
                    if (!--state[412])
                        W(PTR(obj,12),340) &= ~0x08000000;
                    break;
                case 10:
                    W(PTR(obj,12),340) &= ~0x10000000;
                    break;
                }
            } else {
                EVENT(3);
                switch (type) {
                case 6:
                case 11:
                    if (!state[408])
                        ACTION(108);
                    state[408]++;
                    if (type == 11) {
                        int32_t xyz[4];
                        xyz[0] = H(box,32);
                        xyz[1] = H(box,34);
                        xyz[2] = H(box,36);
                        H(data,608) = xyz[0];
                        H(data,610) = xyz[1];
                        H(data,612) = xyz[2];
                    }
                    break;
                case 7:
                    if (!state[409])
                        ACTION(112);
                    state[409]++;
                    break;
                case 4:
                    if (!state[410])
                        ACTION(53);
                    state[410]++;
                    break;
                case 5:
                    if (!state[411])
                        ACTION(54);
                    state[411]++;
                    break;
                case 9:
                    if (!state[412])
                        W(PTR(obj,12),340) |= 0x08000000;
                    state[412]++;
                    break;
                case 10:
                    W(PTR(obj,12),340) |= 0x10000000;
                    CollisionGobjSetLowCeilingBox(obj, box);
                    break;
                }
            }
        } else if (type == 2) {
            if (!enter) {
                EVENT(4);
                JoystickSetCamtrollerModeFixedPosition((int)(uintptr_t)obj, 0, W(box,68), 0, 1);
            } else {
                EVENT(3);
                JoystickSetCamtrollerModeFixedPosition((int)(uintptr_t)obj, 1, W(box,68), 0, 1);
            }
        } else if (type == 1) {
            if (!enter) {
                EVENT(4);
                if (W(box,68) >= 0)
                    SysPostMessage(17, 4, 65534, W(box,68), H(obj,2), (uintptr_t)box, 0, 0);
            } else {
                EVENT(3);
                if (W(box,68) < 0)
                    NPCEnableGenerator(W(box,68) & 0x7fffffff);
                else
                    SysPostMessage(16, 4, 65534, W(box,68), H(obj,2), (uintptr_t)box, 0, 0);
            }
        } else if (type == 8) {
            if (!enter)
                EVENT(4);
            else
                EVENT(3);
        }
    }
    if (enter) {
        if (TEST(gbfHotboxOn)) {
            BIT_SETUP(FLAGS);
            words[word] |= mask;
        }
    } else {
        BIT_SETUP(FLAGS);
        words[word] &= ~mask;
    }
    return 1;
#undef PTR
#undef W
#undef H
#undef FLAGS
#undef BIT_SETUP
#undef TEST
#undef EVENT
#undef ACTION
}

/* HotboxIDMatchToObjectID: SF3 port (relocation-masked match). Searches the
 * camera sector and its neighbour list in single player, or every cached terrain
 * sector in multiplayer, for a rotated box of type 1 whose object is `object`,
 * and stores the box id (flags >> 20) in *out. */
void HotboxIDMatchToObjectID(int32_t object, int32_t *out)
{
    typedef struct SfHotboxRotBox {
        uint32_t flags_00;
        uint8_t pad_04[0x40];
        int32_t object_44;
    } SfHotboxRotBox;
    extern uint8_t *gLevData;
    extern uint8_t **gPlayerCameraF8;
    extern uint8_t *gTerrSector;
    extern int32_t gTerrSectorCount;
    extern void EGSDisplayGetSectorRotBoxList(uint8_t *sector, uint32_t *count, SfHotboxRotBox **list);
    extern int32_t TerrainSectorIsCached(int32_t sector);
    /* Retail keeps the completed sector record address in v1 for the pointer load. */
#define hotboxSectorData(sector) ({ \
        uintptr_t offset = (uint32_t)(sector) << 6; \
        register uintptr_t base __asm__("$3") = (uintptr_t)gTerrSector; \
        base += offset; \
        __asm__("" : "=r"(base) : "0"(base)); \
        *(uint8_t **)base; })
    uint8_t *neighbours;
    uint8_t *entry;
    int32_t sector;
    int32_t current;
    int32_t i;
    uint32_t j;
    uint32_t count;
    SfHotboxRotBox *box;
    uint32_t flags;

    i = 0;
    neighbours = gLevData + 108;
    *out = -1;
    if (!gMultiPlayerFlag) {
        current = *(int16_t *)(*gPlayerCameraF8 + 416);
    } else {
        current = -1;
    }
    if (current != -1) {
        entry = (uint8_t *)(current * 16 + (uintptr_t)neighbours) + 36;
        do {
            sector = entry[i];
            if (sector != -1) {
                if (sector == 255 || i == 14) {
                    sector = *(int16_t *)(*gPlayerCameraF8 + 416);
                }
                if (sector != 254) {
                    EGSDisplayGetSectorRotBoxList(hotboxSectorData(sector), &count, &box);
                    for (j = 0; j < count; j++) {
                        flags = box[j].flags_00;
                        if ((flags & 0xFF) == 1 && box[j].object_44 == object) {
                            *out = (int32_t)flags >> 20;
                            return;
                        }
                    }
                }
            }
            i++;
        } while (sector != *(int16_t *)(*gPlayerCameraF8 + 416));
        return;
    }
    for (i = 0; i < gTerrSectorCount; i++) {
        if (TerrainSectorIsCached(i)) {
            EGSDisplayGetSectorRotBoxList(hotboxSectorData(i), &count, &box);
            for (j = 0; j < count; j++) {
                flags = box[j].flags_00;
                if ((flags & 0xFF) == 1 && box[j].object_44 == object) {
                    *out = (int32_t)flags >> 20;
                    return;
                }
            }
        }
    }
#undef hotboxSectorData
}

void iMaybeTextUpdate(void)
{
    uint32_t paused = (uint8_t)SysIsPaused();
    if ((gSystemTick[0] + 1u < mNextUpdate && paused == 0) ||
        mNextUpdate < gSystemTick[0]) {
        if (mNextUpdate != 0xffffffffu)
            EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)sf2_text_update_entry,
                                     0, 0);
        SysPostMessage(29, 4, 0xfffe, 0xfffe, 0, 0, 0, 0);
        mNextUpdate = gSystemTick[0] + 1u;
    }
}

uint8_t *iGetString(uint32_t ticket)
{
    int32_t index = ticket & 0xFF;
    uint8_t *string = (uint8_t *)&mStringCache[index];
    if ((ticket >> 8) != string[0x15]) {
        return 0;
    }
    return index < 64 ? string : 0;
}

void iPlaceString(SfTextStringView *string)
{
    SfTextGlyphView *first = (SfTextGlyphView *)(uintptr_t)string->glyphs;
    SfTextGlyphView *last = first;
    while ((SfAddress)(uintptr_t)first <
           string->glyphs + ((uint32_t)string->count << 4)) {
        int32_t delta;
        while ((last + 1)->x > last->x &&
               last < (SfTextGlyphView *)(uintptr_t)string->glyphs +
                      (string->count - 1))
            ++last;
        if (string->flags & 0x40)
            delta = string->anchor_x - (last->x + last->width);
        else if (string->flags & 8)
            delta = string->anchor_x -
                ((last->x + last->width - first->x) / 2 + first->x);
        else
            delta = string->anchor_x - first->x;
        if (delta != 0) {
            while ((SfAddress)(uintptr_t)first <= (SfAddress)(uintptr_t)last) {
                first->x += delta;
                ++first;
            }
        } else
            first = last + 1;
        ++last;
    }
}

/* Adapted from the SF3 project's MIT-licensed matching C, then rebuilt
 * independently against the SF2 NTSC-U retail executable. */
void iTranslateString(uint8_t *node, int32_t dx, int32_t dy)
{
    /* Retail reserves eight stack bytes; the original local is unknown. */
    volatile uint8_t frame[8];
    register uint8_t *cursor __asm__("$8") = node;
    while (cursor) {
        int32_t count = *(const uint16_t *)(cursor + 0x0c);
        int32_t i = 0;
        if (count > 0) {
            do {
                register uint32_t offset __asm__("$4") = (uint32_t)i << 4;
                {
                    register uint8_t *sprite __asm__("$3") = (uint8_t *)(uintptr_t)
                                              (offset + *(const SfAddress *)cursor);
                    *(uint16_t *)(sprite + 8) += dx;
                }
                {
                    register uint8_t *sprite __asm__("$4") = (uint8_t *)(uintptr_t)
                                              (offset + *(const SfAddress *)cursor);
                    *(uint16_t *)(sprite + 10) += dy;
                }
                ++i;
            } while (i < *(const uint16_t *)(cursor + 0x0c));
        }
        cursor = (uint8_t *)(uintptr_t)
                 *(const SfAddress *)(cursor + 0x18);
    }
}

void iMoveString(SfTextStringView *string, int32_t x, int32_t y)
{
    SfTextGlyphView *first = (SfTextGlyphView *)(uintptr_t)string->glyphs;
    uint32_t delta;
    string->anchor_x = (int16_t)x;
    delta = (uint32_t)y - (uint32_t)(int32_t)first->y;
    iPlaceString(string);
    if (string->count != 0)
        iTranslateString((uint8_t *)string, 0, (int32_t)delta);
    else
        ((SfTextGlyphView *)(uintptr_t)string->glyphs)->y = (int16_t)y;
}

int32_t iCollisionGobj2HotBoxes(uint8_t *gobj)
{
    typedef struct { int32_t v[4]; } SfVec4;
    typedef struct {
        uint16_t sector;
        int32_t mode;
        int8_t flag;
        SfAddress handler;
        int32_t pad10;
        SfVec4 pos;
        uint8_t *gobj;
        int32_t radius;
        int32_t player;
        uint8_t pad30[0x98 - 0x30];
        SfAddress handler2;
        int32_t pad9c;
        SfVec4 pos2;
        uint8_t *gobj2;
        int32_t radius2;
        uint8_t padb8[0x128 - 0xB8];
    } SfCobjRequest;
    extern SfAddress gPlayerInfo[];
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *, int32_t);
    extern void CobjHandleHotBoxXZ();
    extern void CobjHandleHotBox();
    extern void CobjLoop(SfCobjRequest *);
    SfVec4 v;
    SfCobjRequest req;
    SfCobjRequest *p = &req;
    int32_t player;
    if (gobj != (uint8_t *)gPlayerInfo[0]) {
        player = -1;
        if (gobj == (uint8_t *)gPlayerInfo[0x157])
            player = 1;
    } else
        player = 0;
    v = **(SfVec4 **)(gobj + 0xC);
    v.v[1] = FriendlyGobjGetReferenceY(gobj, 1) + 105;
    req.sector = *(uint16_t *)(**(uint8_t ***)&gPlayerInfo[player * 0x157 + 0x38] + 0x1A0);
    req.mode = 4;
    req.flag = 0;
    req.handler = (SfAddress)CobjHandleHotBoxXZ;
    req.pos = v;
    req.radius = 9600;
    req.gobj = gobj;
    req.player = player;
    req.handler2 = (SfAddress)CobjHandleHotBox;
    req.pos2 = v;
    req.gobj2 = gobj;
    req.radius2 = 2560;
    CobjLoop(p);
    return 0;
}

/* iCollisionGobjGetFaceBelow: Finds the collision face below an object by testing nearby faces with the bit-array helpers. */
int32_t iCollisionGobjGetFaceBelow(uint8_t *gobj, uint8_t **faceOut, int32_t *yOut, int32_t *distOut)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfBelowVector;
    typedef struct { int32_t count; SfBelowVector v[5]; } SfBelowPoly;
    auto inline uint8_t iBitArrayTestL(uint32_t *bits, int32_t index)
    {
        typedef struct { int32_t vx, vy, vz, pad; } SfBelowVector;
        typedef struct { int32_t count; SfBelowVector v[5]; } SfBelowPoly;
        extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(SfBelowVector *point, SfBelowPoly *poly, int32_t *y);
        uint32_t tag = (uint32_t)bits & 3;
        int32_t word;
        uint32_t mask;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    auto inline uint8_t iFaceHasVertexBelow(int16_t **verts, int32_t count, int32_t limit)
    {
        uint8_t below = 0;
        if (verts[0][1] <= limit || verts[1][1] <= limit || verts[2][1] <= limit || (count == 4 && verts[3][1] <= limit))
            below = 1;
        return below;
    }
    auto inline uint8_t iPointInPolyXZ(SfBelowVector *p, SfBelowPoly *poly)
    {
        uint32_t result;
        SfBelowVector *v = poly->v;
        int32_t i;
        int32_t next;
        int32_t n = poly->count;
        for (i = 0; i < n; i++) {
            int32_t ax, az;
            next = i + 1;
            if (next == n)
                next = 0;
            ax = v[i].vx;
            az = v[i].vz;
            if ((az - v[next].vz) * (p->vx - ax) + (v[next].vx - ax) * (p->vz - az) > 0) {
                result = 0;
                goto done;
            }
        }
        result = 1;
    done:
    #ifdef SF_PS1_MATCHING
        __asm__("" : "=&r"(result) : "0"(result) : "$2");
    #endif
        return result;
    }
    SfBelowVector pos;
    SfBelowPoly poly;
    int32_t y;
    uint8_t *coll;
    uint8_t *det;
    uint8_t *node;
    int32_t limit;
    int32_t found;
    int32_t i;
    int32_t d;
    SfBelowVector *pv;

    coll = *(uint8_t **)(gobj + 0xC);
    det = *(uint8_t **)(*(uint8_t **)(coll + 0x160) + 0x128);
    pos = *(SfBelowVector *)coll;
    pos.vx += *(int32_t *)(det + 0x30);
    pos.vy += *(int32_t *)(det + 0x34);
    found = 0;
    pos.vz += *(int32_t *)(det + 0x38);
    pos.vy -= *(int16_t *)(det + 0x14);
    *faceOut = 0;
    *distOut = 0x7FFFFFFF;
    *yOut = -32767;
    node = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x28);
    limit = pos.vy + 83;
    while (node) {
        uint8_t *face = node + 8;
        int32_t count = *(int32_t *)(node + 0x1C);
        int16_t **verts = (int16_t **)(node + 0x20);

        pv = poly.v;
        if (!(iBitArrayTestL((uint32_t *)(node + 0x1A), 0) && (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2)) &&
            (*(int16_t **)(node + 0x10))[1] >= 2048 && iFaceHasVertexBelow(verts, count, limit)) {
            poly.count = count;
            for (i = 0; i < poly.count; i++) {
                pv[i].vx = verts[i][0];
                pv[i].vy = verts[i][1];
                pv[i].vz = verts[i][2];
            }
            if (iPointInPolyXZ(&pos, &poly)) {
                uint8_t ok = EGSGeometryINT_PointProjectOnFacePlaneAlongY(&pos, &poly, &y);

                d = pos.vy - y;
                if (ok && d >= -83 && d < *distOut) {
                    *faceOut = face;
                    found = 1;
                    *yOut = y;
                    *distOut = d;
                }
            }
        }
        node = *(uint8_t **)(node + 4);
    }
    *(int16_t *)(*(uint8_t **)(gobj + 0xC) + 0x106) = *yOut;
    return found;
}

/* iCollisionGobjUpdateInAir: SYPHON.MAP name by position (SF2 prototype 0x800A40A0, 940 bytes, same callees).  SF2 (1156 bytes) adds a tail: on levels 5/6 a gobj of class 8 standing (dist < 65) on a steep-enough flagged face posts collision message 24/4 to the face's owner when that owner's type byte is 0.*/

/* iCollisionGobjUpdateInAir (SYPHON.MAP name by position: SF2 prototype 0x800A40A0, 940 bytes, calls
 * iCollisionGobjGetFaceBelow, ShadowCalculateProjectionMatrix and ShadowCalculateProjectionMatrixTranslation).
 * Updates a gobj's airborne/sliding state: finds the face below, records it (0x800922D0), tags the gobj when the face
 * is of class 3, stores the face's first vertex and normal in the collision work block and recomputes its projection
 * matrix, then sets the sliding flag (0x20000) on steep ground or clears it once the gobj is off the ground.
 * Field names and the callee name CollisionGobjSetFaceDepthInfo (0x800922D0, SF3-only) are authored guesses. */
void iCollisionGobjUpdateInAir(void *gobj_)
{
    typedef struct SfAirVec { int32_t x, y, z, pad; } SfAirVec;

    typedef struct SfAirShort { int16_t x, y, z; } SfAirShort;

    typedef struct SfAirFace {
        uint8_t pad_00[8];
        SfAirShort *normal_08;
        uint8_t pad_0c[2];
        int16_t normal_y_0e;
        uint8_t pad_10[4];
        int32_t class_14;
        SfAirShort *vertex_18;
    } SfAirFace;

    typedef struct SfAirDetector { uint8_t type_00; } SfAirDetector;

    typedef struct SfAirCollision {
        uint8_t pad_000[340];
        uint32_t flags_154;
        uint8_t *work_158;
        uint8_t pad_15c[4];
        SfAirDetector *detector_160;
    } SfAirCollision;

    typedef struct SfAirGobj {
        uint8_t pad_00[8];
        uint8_t *model_08;
        SfAirCollision *collision_0c;
        uint32_t *bits_10;
    } SfAirGobj;

    extern uint8_t iCollisionGobjGetFaceBelow(SfAirGobj *gobj, SfAirFace **face, int32_t *y, int32_t *dist);

    extern void CollisionGobjSetFaceDepthInfo(SfAirGobj *gobj, SfAirFace *face);

    extern uint16_t gSysInfo;
    extern int32_t ShadowCalculateProjectionMatrix(SfAirVec *normal, uint8_t *matrix);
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
    SfAirFace *face;
    int32_t y;
    int32_t dist;
    uint8_t onGround;
    int32_t valid;
    uint8_t *work;

#define gobj ((SfAirGobj *)gobj_)
    if (gobj == 0 || gobj->collision_0c == 0 || gobj->collision_0c->detector_160 == 0)
        return;
    if (gobj->collision_0c->detector_160->type_00 == 1) {
        gobj->collision_0c->flags_154 &= ~0x80;
        gobj->collision_0c->flags_154 &= ~0x20000;
    } else {
        if (gobj->collision_0c->flags_154 & 2)
            gobj->collision_0c->flags_154 &= ~0x80;
        if (gobj->collision_0c->flags_154 & 0x40000)
            gobj->collision_0c->flags_154 &= ~0x20000;
    }
    onGround = iCollisionGobjGetFaceBelow(gobj, &face, &y, &dist);
    CollisionGobjSetFaceDepthInfo(gobj, face);
    if (face && face->class_14 == 3)
        gobj->model_08[11] |= 0x80;
    else
        gobj->model_08[11] &= 0x7F;
    {
    SfAirVec end;
    SfAirVec normal;
    uint8_t *w;

    work = gobj->collision_0c->work_158;
    if (face && !BIT_ARRAY_TEST(gobj->bits_10, 36)) {
        SfAirShort *v = face->vertex_18;
        SfAirShort *n = face->normal_08;

        end.x = v->x;
        end.y = v->y;
        end.z = v->z;
        normal.x = n->x;
        normal.y = n->y;
        normal.z = n->z;
        valid = ShadowCalculateProjectionMatrix(&normal, work + 372);
        ShadowCalculateProjectionMatrixTranslation((uint8_t *)gobj, work + 372);
    } else {
        valid = 0;
        end.x = 0;
        end.y = 0;
        end.z = 0;
        normal.x = 0;
        normal.y = 0;
        normal.z = 0;
    }
    w = gobj->collision_0c->work_158;
    *(SfAirVec *)(w + 120) = end;
    *(SfAirVec *)(w + 136) = normal;
    }
    ((struct { uint32_t low : 1; uint32_t valid : 1; uint32_t high : 30; } *)(work + 64))->valid = valid;
    if (((onGround && dist < 65 && face->normal_y_0e < 2896) || (gobj->collision_0c->flags_154 & 2)) &&
        gobj->collision_0c->detector_160->type_00 != 1 && !(gobj->collision_0c->flags_154 & 0x40000)) {
        gobj->collision_0c->flags_154 &= ~0x80;
        gobj->collision_0c->flags_154 |= 0x20000;
    } else if ((!onGround || dist >= 65) && gobj->collision_0c->detector_160->type_00 != 1 &&
               !(gobj->collision_0c->flags_154 & 2)) {
        gobj->collision_0c->flags_154 |= 0x80;
        gobj->collision_0c->flags_154 &= ~0x20000;
    }
    if ((uint16_t)(gSysInfo - 5) < 2 && face && *(int32_t *)face && dist < 65 && face->normal_y_0e >= 2896 &&
        ((uint8_t *)gobj->bits_10)[12] == 8) {
        int32_t id = ((uint32_t)(*(uint16_t *)((uint8_t *)face + 18) << 18) >> 22) - 1;
        if (((uint8_t *)gGobjArray[id])[38] == 0)
            SysPostMessage(24, 4, *(int16_t *)((uint8_t *)gobj + 2), id, 0, 0, 0, 0);
    }
#undef BIT_ARRAY_TEST
}

/* FriendlyGobjGetReferenceY: reference height of a friendly gobj: for type-8 objects in states 1-2 with an active animation whose target record has bone index 8 or 2, that bone's negated y minus 209, otherwise the larger of two reads of bone 8's negated y minus 209; for other types the sub-object point y minus 6 unless the flag/type/floor tests send it to the floor value. Port of SF3 claude/sf3-match-main FriendlyGobjGetReferenceY; SF2 tests the animation flag byte before the sub-object pointer and has no bone-table null test */
int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t flag)
{
    typedef struct { int32_t x, y, z, pad; } SfRefVec;
    #define BIT_TEST(ptr, idx) ({ \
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
    SfRefVec a;
    SfRefVec b;
    SfRefVec c;
    uint8_t *info;
    uint8_t *st;
    uint8_t *anim;
    uint8_t *bone;
    uint8_t *q;
    int32_t idx;
    int32_t type;
    int32_t floor;
    uint8_t *t;
    uint8_t *bone2;
    uint8_t *bone3;

    info = (gobj != 0 && *(uint8_t **)(gobj + 0xC) != 0 && *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) != 0) ? *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) : 0;
    type = (*(uint8_t **)(gobj + 0x10))[0xC];
    if (type == 8) {
        if ((uint8_t)(gobj[0x26] - 1) < 2) {
            anim = *(uint8_t **)(gobj + 8);
            if ((*(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) & 0x400000) && !(anim[8] & 0x10) &&
                *(uint8_t **)(gobj + 0xC) != 0 && info != 0 && info[0] == 1 &&
                (q = *(uint8_t **)(info + 0x118)) != 0) {
                idx = (int8_t)q[0x31];
                if (idx == type || idx == 2) {
                    bone = (*(uint8_t ***)(anim + 0x18))[idx];
                    a.x = *(int32_t *)(bone + 0x14);
                    a.y = *(int32_t *)(bone + 0x18);
                    a.z = *(int32_t *)(bone + 0x1C);
                    a.y = -a.y;
                    return a.y - 209;
                }
            }
        }
        bone2 = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[8];
        b.x = *(int32_t *)(bone2 + 0x14);
        b.y = *(int32_t *)(bone2 + 0x18);
        b.z = *(int32_t *)(bone2 + 0x1C);
        b.y = -b.y;
        bone3 = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[8];
        c.x = *(int32_t *)(bone3 + 0x14);
        c.y = *(int32_t *)(bone3 + 0x18);
        c.z = *(int32_t *)(bone3 + 0x1C);
        c.y = -c.y;
        return (b.y >= c.y ? b.y : c.y) - 209;
    }
    t = *(uint8_t **)(gobj + 0xC);
    floor = *(int16_t *)(t + 0x106);
    a.x = *(int16_t *)(t + 0x108);
    a.y = *(int16_t *)(t + 0x10A);
    a.z = *(int16_t *)(t + 0x10C);
    a.y -= 6;
    st = *(uint8_t **)(gobj + 0x10);
    if (BIT_TEST(st, 12) || BIT_TEST(st, 15) || st[0xC] == 4 || st[0xC] == 10 || BIT_TEST(st, 23) ||
        (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 0x80) || floor < -0x7FFE || a.y - floor > 0x40 ||
        (info != 0 && info[0] == 1)) {
        if (flag)
            return a.y;
        b = **(SfRefVec **)(gobj + 0xC);
        return b.y - 105;
    }
    return floor;
    #undef BIT_TEST
}

/* FriendlyGobjUpdateAfterCollision: SYPHON.MAP name; iCollisionGobj2HotBoxes, then CollisionClearFakeFaces on the
   scratchpad stack (SF_SCRATCHPAD_CALL_LAST, include/sf/psx_inline.h). Ported from SF3 main-b. gcc-2.7.2-psx. */
void FriendlyGobjUpdateAfterCollision(uint8_t *gobj)
{
    extern void iCollisionGobj2HotBoxes(uint8_t *gobj);

    iCollisionGobj2HotBoxes(gobj);
    SF_SCRATCHPAD_CALL_LAST(CollisionClearFakeFaces(gobj));
}
