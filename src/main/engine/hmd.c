#include "sf/recovered.h"

void EGSHAnimationInit(void)
{
    extern char gHAnimationArray[];
    int i;
    for (i = 13 * 172; i >= 0; i -= 172)
        *(int *)(gHAnimationArray + i) = 0;
}

void *FindFreeHAnimation(void)
{
    extern struct { int used; char pad[168]; } gHAnimationArray[];
    int i;
    for (i = 0; i < 14; i++) {
        if (gHAnimationArray[i].used == 0)
            return &gHAnimationArray[i];
    }
    return 0;
}

uint8_t *EGSDisplayGetHA(const uint8_t *gobj, int32_t type)
{
    uint8_t *node = (uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 32);
    while (node) {
        uint8_t *item = (uint8_t *)(uintptr_t)*(const uint32_t *)node;
        if (type < 0 || *(int16_t *)(item + 4) == type)
            return item;
        node = (uint8_t *)(uintptr_t)*(uint32_t *)(node + 8);
    }
    return 0;
}

/* Adapted from SF1 reconstructed C; all offsets are bounded retail observations. */
uint32_t EGSDisplayGetHAWithType(const uint8_t *owner, int32_t type)
{
    uint32_t node = *(const uint32_t *)(owner + 32);
    while (node) {
        uint32_t payload = *(const uint32_t *)(uintptr_t)node;
        if (type < 0 || *(const uint32_t *)(uintptr_t)(payload + 40) == (uint32_t)type)
            return payload;
        node = *(const uint32_t *)(uintptr_t)(node + 8);
    }
    return 0;
}

/* Adapted from the SF3 project's MIT-licensed matching C, then rebuilt
 * independently against the SF2 NTSC-U retail executable. */
uint8_t *EGSDisplayHAGetHipMotionArray(const uint8_t *owner)
{
    SfAddress animation = *(const SfAddress *)(owner + 0x0c);
    uint32_t marker = *(const uint32_t *)(uintptr_t)(animation - 4);
    uint32_t distance;
    uint8_t *header;
    if ((marker & 0xffffu) != 0xefefu)
        return 0;
    distance = ((int32_t)marker >> 8 & 0xff00) + (marker >> 24);
    header = (uint8_t *)(uintptr_t)(animation - distance);
    if (*header != 0xeau)
        return 0;
    return header + 4;
}

uint8_t *EGSDisplayHAStart3(uint8_t *obj, int anim, int loop, int callback, int extra)
{
    extern void EGSDisplayHAStop_l(uint8_t *obj, int anim) __asm__("EGSDisplayHAStop");
    extern uint8_t *FindFreeHAnimation_l(void) __asm__("FindFreeHAnimation");
    extern void *EGSListAdd_l(void *list, void *item) __asm__("EGSListAdd");
    extern void EGSDisplayHASetCurrentFrame_l(uint8_t *obj, int anim, int frame) __asm__("EGSDisplayHASetCurrentFrame");
    uint8_t *model = *(uint8_t **)(obj + 16);
    uint8_t *data;
    uint8_t **node;
    uint8_t *ha;

    if (*(uint32_t *)(model + 40) & 0x02000000) {
        data = *(uint8_t **)(model + 44);
    } else {
        data = (*(uint8_t ***)(model + 44))[anim];
    }
    node = *(uint8_t ***)(obj + 32);
    if (data[0] == 234) {
        data += data[1] + (data[2] << 8);
    }
    while (node != 0) {
        uint8_t *h = node[0];
        uint8_t **next = (uint8_t **)node[2];
        if (*(uint8_t **)(h + 12) == data) {
            return 0;
        }
        if (*(int32_t *)(h + 40) == callback || callback == 0 || *(int32_t *)(h + 40) == 0) {
            EGSDisplayHAStop_l(obj, *(int16_t *)(h + 4));
        }
        node = next;
    }
    ha = FindFreeHAnimation_l();
    if (ha == 0) {
        return 0;
    }
    *(void **)ha = EGSListAdd_l(obj + 32, ha);
    *(uint32_t *)(ha + 8) = 0x40000000;
    if (loop) {
        *(uint32_t *)(ha + 8) = 0x50000000;
    }
    *(uint8_t **)(ha + 12) = data;
    *(uint8_t **)(ha + 16) = data;
    *(int32_t *)(ha + 20) = -1;
    *(int32_t *)(ha + 24) = -1;
    *(int16_t *)(ha + 4) = anim;
    *(int16_t *)(ha + 6) = extra;
    *(int32_t *)(ha + 48) = 0;
    *(int32_t *)(ha + 32) = 0;
    *(int32_t *)(ha + 28) = 0;
    *(int32_t *)(ha + 36) = 0;
    *(int32_t *)(ha + 40) = callback;
    *(int32_t *)(ha + 44) = loop;
    EGSDisplayHASetCurrentFrame_l(obj, anim, 1);
    return ha;
}

int32_t EGSDisplayHAStop(uint8_t *owner, int32_t type)
{
    uint32_t callback, flags;
    SfDisplayHaView *payload = (SfDisplayHaView *)EGSDisplayGetHA(owner, type);
    if (!payload)
        return 45;
    if (payload->state_20 < 0) {
        callback = payload->callback;
        if (callback)
            ((void (*)(uint8_t *, uint32_t, uint32_t))(uintptr_t)callback)(
                owner, 0x80000000u, payload->word_24);
    }
    EGSListRemove((SfAddress *)(owner + 32),
                  (SfListNode *)(uintptr_t)payload->node);
    payload->type = -1;
    flags = payload->flags;
    payload->node = 0;
    payload->state_2c = -1;
    payload->flags = flags & 0xAFFFFFFFu;
    return 0;
}

/* EGSDisplayHMDCache: SYPHON.MAP name. Maintains the model's display cache (hmd+16 -> +32 -> +16: count + 60-byte entries):
 * drops entries whose owner no longer validates, then either claims a free entry for hmd (linking its frame under the
 * entry's frame node) or releases hmd's entry. Ported from the SF3 match. */
void EGSDisplayHMDCache(uint8_t *hmd, int32_t add)
{
    typedef struct { uint8_t *owner; uint8_t *frame; int32_t data; int32_t used; uint8_t pad[44]; } SfHMDCacheEntry;
    typedef struct { int32_t count; SfHMDCacheEntry *entries; } SfHMDCache;
    extern uint8_t ValidateHMD(int32_t id);
    extern void EGSFrameAddNode_l(int32_t parent, int32_t node) __asm__("EGSFrameAddNode");
    SfHMDCache *cache = *(SfHMDCache **)(*(uint8_t **)(*(uint8_t **)(hmd + 16) + 32) + 16);
    uint8_t *self = hmd;
    int32_t i;

    if (cache == 0)
        return;
    for (i = 0; i < cache->count; i++) {
        uint8_t *owner = cache->entries[i].owner;
        if (owner != 0 && !ValidateHMD(*(uint16_t *)(owner + 20) & 0x3FF))
            cache->entries[i].owner = 0;
    }
    for (i = 0; i < cache->count; i++) {
        SfHMDCacheEntry *e = &cache->entries[i];
        if (add) {
            if (e->owner == 0) {
                e->owner = hmd;
                *(uint8_t **)(self + 24) = e->frame;
                *(int32_t *)(self + 36) = e->data;
                e->used = 0;
                EGSFrameAddNode_l(*(int32_t *)(e->frame + 56), *(int32_t *)(hmd + 12));
                return;
            }
        } else if (e->owner == hmd) {
            e->owner = 0;
            *(uint8_t **)(self + 24) = 0;
            *(int32_t *)(self + 36) = 0;
            return;
        }
    }
}

/* EGSDisplayRegisterHMD: SYPHON.MAP name. Sums the vertex-triplet counts (+8) of an HMD's primitive blocks (count +4,
 * blocks chained by their size word from 36 + 4 * word +8) and raises gHMDVertTriplets to it; a 15-block model gets
 * its fixed light offsets patched (+420/+436/+452/+468 of the block at +20). */
void EGSDisplayRegisterHMD(int32_t *hmd)
{
    extern int16_t gHMDVertTriplets_s __asm__("gHMDVertTriplets");
    int32_t pad[1];
    int32_t i;
    int32_t total = 0;
    int32_t *blk = (int32_t *)(hmd[2] * 4 + (uintptr_t)hmd + 36);

    for (i = 0; i < hmd[1]; i++) {
        total += blk[2];
        blk = (int32_t *)((uint8_t *)blk + blk[0]);
    }
    if (gHMDVertTriplets_s < total)
        gHMDVertTriplets_s = total;
    if (hmd[1] == 15) {
        typedef struct { int32_t a[4]; } L4;
        L4 *l = (L4 *)((uint8_t *)hmd + hmd[5] + 420);

        l[0].a[0] = -51;
        l[1].a[0] = -10;
        l = (L4 *)((uint8_t *)hmd + hmd[5] + 420);
        l[2].a[0] = -20;
        l[3].a[0] = 20;
    }
}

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

/* InitPointSources: SYPHON.MAP name. Builds the frame's point-source table gPointSourceArray (44-byte records):
 * refreshes the colours of the static lights (fixed 1200 in multiplayer, otherwise colour / divisor * 16 + 500;
 * light 0 only while gGabeInCamera), sets entries 0/1 from the camera (+156, +424), then appends every active
 * light of gPointSourceList (up to 10 entries) with its frame position, and records the count in gPointSourceHMD. */
void InitPointSources(uint8_t *cam)
{
    typedef struct {
        int32_t w0;
        int32_t w4;
        int32_t w8;
        int32_t w12;
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad22;
        int32_t div;
        int32_t r;
        int32_t g;
        int32_t b;
        uint8_t *obj;
    } PointSource;
    typedef struct { uint8_t *light; uint32_t pad; uint8_t *next; } PointSourceNode;
    extern int32_t gPointSourceCount;
    extern int32_t gPointSourceHMD;
    extern uint8_t gGabeInCamera;
    extern PointSource gPointSourceArray[];
    PointSourceNode *node = (PointSourceNode *)gPointSourceList;
    int32_t c156 = *(int32_t *)(cam + 156);
    uint8_t multi = gMultiPlayerFlag;
    int i;
    PointSource *ps;

    for (i = 0; i < gPointSourceCount; i++) {
        ps = &gPointSourceArray[i];
        if (ps->obj != 0) {
            int16_t *col = *(int16_t **)(ps->obj + 28);
            int32_t div = ps->div;

            if (multi) {
                col[4] = 1200;
                col[3] = 1200;
                col[2] = 1200;
            } else if (div != 0 && (i != 0 || gGabeInCamera)) {
                col[2] = ps->r / div * 16 + 500;
                col[3] = ps->g / div * 16 + 500;
                col[4] = ps->b / div * 16 + 500;
            }
        }
    }
    {
        int32_t w0;

        gPointSourceArray[0].w8 = c156;
        gPointSourceArray[0].obj = (uint8_t *)c156;
        gPointSourceArray[1].w8 = (int32_t)(cam + 424);
        gPointSourceArray[1].obj = 0;
        w0 = *(int32_t *)cam;
        gPointSourceCount = 2;
        *(int16_t *)(cam + 444) = 0;
        *(int32_t *)(cam + 436) = w0;
    }
    for (; node != 0; node = node->next) {
        int n = gPointSourceCount;
        PointSource *src;
        uint8_t *frame;

        if (n + 1 >= 10)
            break;
        src = (PointSource *)node->light;
        frame = *(uint8_t **)((uint8_t *)src + 4);
        if (frame != 0) {
            src->x = *(int32_t *)(frame + 20);
            src->y = *(int32_t *)(frame + 24);
            src->z = *(int32_t *)(frame + 28);
            gPointSourceCount = n + 1;
            src->w8 = 0;
            src->obj = 0;
            gPointSourceArray[n] = *src;
        }
    }
    gPointSourceHMD = gPointSourceCount;
}

/* sf_func_80016778: Updates the point light sources for a camera, following their attached objects and the player light. */
void sf_func_80016778(uint8_t *cam)
{
    typedef struct {
        int32_t w0;
        int32_t w4;
        uint8_t *w8;
        int32_t w12;
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t h22;
        int32_t w24;
        int32_t w28;
        int32_t w32;
        int32_t w36;
        uint8_t *obj;
    } PointSource;
    typedef struct { int32_t vx, vy, vz; } Vec;
    extern int32_t gPointSourceCount;
    extern PointSource gPointSourceArray[];
    extern void sf_func_800169C8(uint8_t *cam);
    int32_t i;

    for (i = 0; i < gPointSourceCount; i++) {
        PointSource *ps = &gPointSourceArray[i];
        uint8_t *obj = ps->obj;
        uint8_t *src = ps->w8;
        int32_t v;

        if (i == 1 || obj != 0) {
        int32_t *pos = 0;
        if (i == 1) {
            pos = (int32_t *)(*(int32_t *)(src + 12) + 20);
            *(int32_t *)(src + 40) = 0;
            src[10] |= 2;
            ps->w4 = *(int32_t *)(src + 12);
        } else {
            ps->w4 = *(int32_t *)(obj + 12);
            pos = (int32_t *)(ps->w4 + 20);
            if (obj == *(uint8_t **)(cam + 156)) {
                *(int32_t *)(obj + 40) = 0;
                obj[10] |= 2;
            } else {
                ps->w8 = 0;
            }
        }
        ps->w12 = 0;
        ps->x = pos[0];
        v = pos[1];
        if (i != 1)
            if (i != 0)
                v += 128;
        ps->y = v;
        ps->z = pos[2];
        ps->w24 = 0;
        ps->w36 = 0;
        ps->w32 = 0;
        ps->w28 = 0;
        if (i != 1) {
            v = gCollideXZ;
            ps->h22 = v;
            if (i != 0)
                ps->h22 = v - 140;
        } else
            ps->h22 = gCollideXZ + 64;
        if (obj != 0 && (obj[10] & 0x10)) {
            ps->w12 = *(int32_t *)(*(int32_t *)(obj + 16) + 28);
            if (i != 0) {
                int16_t *p = **(int16_t ***)(obj + 24);
                Vec t;
                t.vx = p[2];
                t.vy = p[5];
                t.vz = p[8];
                t.vy = -t.vy;
                ps->x -= t.vx >> 5;
                ps->z -= t.vz >> 5;
            }
        }
    }
    }
    gPointSourceArray[gPointSourceCount].w4 = 0;
    sf_func_800169C8(cam);
}
