#include "sf/recovered.h"

/* INIT.OVL routines recovered by agent ovl-a.  Function and global names are
 * the prototype SYPHON.MAP names. */
void SpriteCreateFootFx(SfAddress arg)
{
    extern SfAddress gFootFxTextureFnames;
    extern uint8_t gFootFxTextureList[];
    extern void SpriteInitTextureRam(SfAddress arg, SfAddress fnames, uint8_t *list);
    SpriteInitTextureRam(arg, gFootFxTextureFnames, gFootFxTextureList);
    SpriteInitTextureRam(arg, (&gFootFxTextureFnames)[1], gFootFxTextureList + 44);
}

void iFaceListInitBoundingBoxPool(uint8_t *level)
{
    struct {
        uint8_t *volatile vertices[4];
        volatile int32_t group;
        int32_t pad0;
        volatile int32_t vertexOffset;
        int32_t pad1;
        volatile int32_t nodeOffset;
        int32_t pad2;
    } scratch;
    register uint8_t *pool __asm__("$11");
    register uint8_t *storage __asm__("$2");
    register int32_t faceIndex __asm__("$22") = 0x1344;
    register int32_t groupOffset __asm__("$19");
    register int32_t offset __asm__("$23");

#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
    BIND1(faceIndex);
    offset = 4;
    BIND1(offset);
    scratch.group = 0;
    scratch.nodeOffset = offset;
    storage = *(uint8_t **)(level + 0x20);
    BIND1(storage);
    groupOffset = 0;
    BIND1(groupOffset);
    storage = *(uint8_t **)(storage + 0x108);
    BIND1(storage);
    offset = 0xfc4;
    BIND1(offset);
    scratch.vertexOffset = offset;
    __asm__ ("" : "=r"(storage) : "0"(storage) : "memory");
    pool = storage + 0xbe0;
    BIND1(pool);
    do {
        register int32_t axis __asm__("$6") = 0;
        register int32_t axisOffset __asm__("$15");
        register int32_t nextAxisOffset __asm__("$21");
        register uint8_t *points __asm__("$14");

        BIND1(axis);
        offset = scratch.vertexOffset;
        BIND1(offset);
        nextAxisOffset = 0x30;
        axisOffset = 0;
        __asm__ ("" : "=r"(nextAxisOffset), "=r"(axisOffset) : "0"(nextAxisOffset), "1"(axisOffset));
        points = pool + offset;
        BIND1(points);
        do {
            register int32_t side __asm__("$7") = 0;
            register int32_t axisIndex;
            register int32_t groupStart __asm__("$20");
            register int32_t faceOffset __asm__("$9");
            register int32_t faceIndexInPool __asm__("$2");
            register uint8_t *first __asm__("$13");
            register uint8_t *second __asm__("$12");
            register uint8_t *node __asm__("$18");
            register uint8_t *sliceX __asm__("$5");
            register uint8_t *sliceY __asm__("$8");
            register uint8_t *sliceZ __asm__("$10");
            register int32_t farY __asm__("$24");
            register int32_t nearZ __asm__("$25");
            register int32_t farZ __asm__("$16");
            register int32_t upperZ __asm__("$17");

            BIND1(side);
            axisIndex = axis * 2;
            groupStart = groupOffset;
            __asm__ ("" : "=r"(axisIndex), "=r"(groupStart) : "0"(axisIndex), "1"(groupStart));
            faceIndexInPool = axisOffset + groupOffset;
            BIND1(faceIndexInPool);
            first = pool + faceIndexInPool;
            BIND1(first);
            faceIndexInPool = nextAxisOffset + groupOffset;
            BIND1(faceIndexInPool);
            second = pool + faceIndexInPool;
            BIND1(second);
            offset = scratch.nodeOffset;
            BIND1(offset);
            faceOffset = axisOffset;
            upperZ = 0x20;
            farZ = 0x30;
            nearZ = 0x10;
            sliceZ = points;
            farY = 0x20;
            __asm__ ("" : "=r"(faceOffset), "=r"(upperZ), "=r"(farZ), "=r"(nearZ), "=r"(sliceZ)
                        : "0"(faceOffset), "1"(upperZ), "2"(farZ), "3"(nearZ), "4"(sliceZ));
            BIND1(farY);
            sliceX = sliceZ;
            BIND1(sliceX);
            sliceY = sliceX;
            BIND1(sliceY);
            storage = pool + offset;
            BIND1(storage);
            node = storage + axisOffset;
            BIND1(node);
            do {
                register uint8_t *face __asm__("$3");
                register uintptr_t relativeFace __asm__("$3");
                register uint8_t *fourth __asm__("$2");
                register uint8_t *nodeLink __asm__("$4");
                register uint8_t *faceTag __asm__("$2");
                register int32_t one __asm__("$23") = 1;
                BIND1(one);
                if (axis == one)
                    goto vertices_y;
                if (axis < 2) {
                    if (axis == 0)
                        goto vertices_x;
                    goto set_face;
                }
                if (axis == 2)
                    goto vertices_z;
                goto set_face;
vertices_x:
                fourth = sliceX + 8;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth = sliceX + 24;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = sliceX + 16;
                BIND1(fourth);
                *(uint8_t **)&scratch.vertices[0] = sliceX;
                goto save_fourth;
vertices_y:
                fourth = points + farY;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth += 8;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = sliceY + 8;
                BIND1(fourth);
                *(uint8_t **)&scratch.vertices[0] = sliceY;
                goto save_fourth;
vertices_z:
                fourth = points + nearZ;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth = points + farZ;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = points + upperZ;
                BIND1(fourth);
                scratch.vertices[0] = sliceZ;
save_fourth:
                scratch.vertices[3] = fourth;
set_face:
                relativeFace = faceOffset + groupStart;
                BIND1(relativeFace);
                face = pool + relativeFace;
                *(uint32_t *)(face + 0x20) = 4;
                if (side == 0)
                    goto first_face;
                one = 1;
                BIND1(one);
                nodeLink = node + 0x14;
                if (side == one)
                    goto second_face;
                goto advance;
first_face:
                *(uint8_t **)(first + 0x24) = scratch.vertices[0];
                *(uint8_t **)(first + 0x28) = scratch.vertices[1];
                *(uint8_t **)(first + 0x2c) = scratch.vertices[2];
                *(uint8_t **)(first + 0x30) = scratch.vertices[3];
                goto set_link;
second_face:
                *(uint8_t **)(second + 0x24) = scratch.vertices[0];
                *(uint8_t **)(second + 0x28) = scratch.vertices[3];
                *(uint8_t **)(second + 0x2c) = scratch.vertices[2];
                *(uint8_t **)(second + 0x30) = scratch.vertices[1];
set_link:
                nodeLink = node + 0x14;
advance:
                BIND1(nodeLink);
                node += 0x30;
                relativeFace = faceOffset + groupStart;
                BIND1(relativeFace);
                faceOffset += 0x30;
                upperZ += 8;
                farZ += 8;
                nearZ += 8;
                sliceZ += 8;
                farY += 0x10;
                sliceY += 0x10;
                sliceX += 0x20;
                faceTag = pool + faceIndex;
                BIND1(faceTag);
                faceTag += axisIndex;
                BIND1(faceTag);
                faceTag += side;
                BIND1(faceTag);
                ++side;
                face = pool + relativeFace;
                *(uint8_t **)(face + 0x10) = faceTag;
                *(uint8_t **)(face + 0x14) = nodeLink;
            } while (side < 2);
            nextAxisOffset += 0x60;
            axisOffset += 0x60;
            ++axis;
        } while (axis < 3);
        offset = scratch.nodeOffset;
        BIND1(offset);
        scratch.nodeOffset = offset + 0x120;
        offset = scratch.vertexOffset;
        BIND1(offset);
        faceIndex += 6;
        BIND1(faceIndex);
        scratch.vertexOffset = offset + 0x40;
        offset = scratch.group;
        BIND1(offset);
        groupOffset += 0x120;
        BIND1(groupOffset);
        {
            register int32_t more __asm__("$2");
            ++offset;
            more = offset < 14;
            BIND1(more);
            *(int32_t *)&scratch.group = offset;
            if (!more)
                break;
        }
    } while (1);
    __asm__ ("" : : : "$2");
    *(uint32_t *)pool = 0;
#undef BIND1
}

void iFaceListInitFakeFacePool(uint8_t *object)
{
    typedef struct FakeFaceShorts {
        uint8_t pad[0x5A4];
        int16_t first, second, third;
    } FakeFaceShorts;
    uint8_t *base = *(uint8_t **)(*(uint8_t **)(object + 0x20) + 0x108) + 0x1F78;
    int32_t index = 0;
    int32_t short_offset = 0x5A4;
    int32_t entry_offset = 4;
    uint8_t *short_base = base;
    do {
        uint8_t *entry = base + entry_offset;
        *(uint32_t *)(entry + 0x1C) = 0;
        {
            int32_t slot = 0;
            uint8_t *shorts = short_base;
            uint8_t *link = base + short_offset;
            uint8_t *out = entry;
            do {
                *(SfAddress *)(out + 0x20) = (SfAddress)(uintptr_t)link;
                ((volatile FakeFaceShorts *)shorts)->first = 0;
                ((volatile FakeFaceShorts *)shorts)->second = 0;
                ((volatile FakeFaceShorts *)shorts)->third = 0;
                shorts += 8;
                link += 8;
                slot++;
                out += 4;
            } while (slot < 4);
        }
        short_base += 0x20;
        short_offset += 0x20;
        entry_offset += 0x30;
        *(SfAddress *)(entry + 0x10) = (SfAddress)(uintptr_t)(entry + 0x14);
        *(int16_t *)(entry + 0x14) = 0;
        *(int16_t *)(entry + 0x16) = 0;
        *(int16_t *)(entry + 0x18) = 0;
        *(SfAddress *)(entry + 0x0C) = (SfAddress)(uintptr_t)(base + (index + 0x964));
        *(base + index + 0x964) = 0;
        *(uint32_t *)(entry + 0) = 0;
        *(uint32_t *)(entry + 4) = 0;
        index++;
    } while (index < 30);
    *(uint32_t *)base = 0;
}

void FaceListGobjInit(void *gobj)
{
    /* Internal init-overlay helpers identified by their retail call targets. */
    extern void FaceListGobjStageOne(void *gobj);
    extern void FaceListGobjStageTwo(void *gobj);
    FaceListGobjStageOne(gobj);
    FaceListGobjStageTwo(gobj);
}

/* The two 32-bit fields in the sniper's attached state start at +0x25C. */
void SniperGobjInit(uint8_t *gobj)
{
    volatile SfAddress *slot = (volatile SfAddress *)(gobj + 0x20);
    *(int32_t *)(uintptr_t)(*slot + 0x25C) = 0x33B;
    *(int32_t *)(uintptr_t)(*slot + 0x260) = 0x33B;
}

void InitMasters(void)
{
    extern int16_t initObjectCount_8011ED0C;
    extern int16_t initObjectIndex_8011ED0E;
    extern SfAddress initObjectArray_8011F4B8;
    extern SfAddress initObjectArray2_8011F4D4;
    int16_t index;
    initObjectArray_8011F4B8 = EGSMemMalloc(initObjectCount_8011ED0C * 4);
    initObjectArray2_8011F4D4 = EGSMemMalloc(initObjectCount_8011ED0C * 4);
    initObjectIndex_8011ED0E = 0;
    for (index = 0; index < initObjectCount_8011ED0C; index++) {
        ((uint32_t *)(uintptr_t)initObjectArray_8011F4B8)[index] = 0;
    }
}

/* FindMasterAnim: Finds (or creates) the master animation record for a model: initialises the masters on first use, searches masterAnimTMDs, else allocates a 120-byte record (flags, HMD registration or the 0xBADBAD00 marker flag), then clears the record's +0x20/+0x24/+0x2C and stores it in the caller's object. */
void *FindMasterAnim(int32_t *model, struct AnimObj { uint8_t pad00[0x10]; void *master; } *obj, int32_t flags)
{
    struct Master { uint8_t pad00[0x20]; int32_t f20; int32_t f24; int32_t f28; int32_t f2c; uint8_t pad30[0x44]; int32_t f74; };
    extern int16_t initObjectIndex_8011ED0E;
    extern int16_t maxMasterAnims;
    extern int32_t **masterAnimTMDs;
    extern struct Master **masterAnims;
    extern void InitMasters(void);
    extern void EGSDisplayRegisterHMD(int32_t *model);
    int32_t idx;
    int32_t i;
    struct Master *m;

    idx = -1;
    if (initObjectIndex_8011ED0E == -1)
        InitMasters();
    if (model != (int32_t *)-1) {
        for (i = 0; i < maxMasterAnims; i++) {
            if (masterAnimTMDs[i] == 0)
                break;
            if (masterAnimTMDs[i] == model) {
                idx = i;
                break;
            }
        }
    }
    if (idx == -1) {
        idx = initObjectIndex_8011ED0E;
        m = (struct Master *)EGSMemMalloc(0x78);
        masterAnims[initObjectIndex_8011ED0E] = m;
        masterAnimTMDs[initObjectIndex_8011ED0E++] = model;
        m->f28 = flags;
        m->f74 = -1;
        if (flags & 0x400000) {
            if (*model == 0xBADBAD00)
                m->f28 |= 0x800000;
            else
                EGSDisplayRegisterHMD(model);
        }
    }
    m = masterAnims[idx];
    m->f20 = 0;
    m->f24 = 0;
    m->f2c = 0;
    if (obj != 0)
        obj->master = m;
    return m;
}

int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent)
{
    /* Reload node pointers between writes, preserving overlapping headers. */
#ifdef SF_PS1_MATCHING
    ((SfFrameNode *)(uintptr_t)frame->node)->parent = (SfAddress)(uintptr_t)parent;
    ((SfFrameNode *)(uintptr_t)frame->node)->next_sibling =
        ((SfFrameNode *)(uintptr_t)parent->node)->first_child;
    ((SfFrameNode *)(uintptr_t)parent->node)->first_child = (SfAddress)(uintptr_t)frame;
#else
    const volatile SfFrame *frame_view = frame, *parent_view = parent;
    ((volatile SfFrameNode *)sf_address_to_pointer(frame_view->node))->parent = (SfAddress)(uintptr_t)parent;
    ((volatile SfFrameNode *)sf_address_to_pointer(frame_view->node))->next_sibling =
        ((const volatile SfFrameNode *)sf_address_to_pointer(parent_view->node))->first_child;
    ((volatile SfFrameNode *)sf_address_to_pointer(parent_view->node))->first_child = (SfAddress)(uintptr_t)frame;
#endif
    return 0;
}

/* EGSAnimCreateHMDCache: Builds the HMD frame cache: allocates the cache header and n entries (or uses the animation itself when n is 0, with the player's HMD as fallback model and a new root frame), and for each entry creates one frame per HMD node from the node's transposed rotation and translation, then links every frame to its parent node frame or the root. */
void EGSAnimCreateHMDCache(struct HmdHdr { int32_t f0; int32_t count; int32_t off; int32_t fc; struct HmdCache { int32_t count; struct HmdCacheEntry { int32_t f0; SfFrame **frames; SfAddress f8; uint8_t pad0c[0x30]; } *entries; } *cache; uint8_t pad14[0x10]; int32_t data[1]; } *hdr, struct HmdAnim { uint8_t pad00[0xc]; SfFrame *root; uint8_t pad10[8]; SfFrame **frames; uint8_t pad1c[8]; SfAddress f24; } *anim, int32_t n)
{
    struct HmdNode { int32_t size; uint8_t pad04[0xc]; int16_t r[3][3]; int16_t t[3]; uint8_t pad28[0x10]; int16_t parent; int16_t pad3a; SfFrame *frame; };
    struct PI8 { uint8_t pad[0x10]; struct PI10 { uint8_t pad[0x20]; struct HmdHdr *hdr; } *p10; };
    struct PI { uint8_t pad[8]; struct PI8 *p8; };
    extern struct PI *gPlayerInfoP __asm__("gPlayerInfo");
    extern void EGSFrameCreateWithNode(SfFrame **frame, int32_t a);
    extern int32_t func_801666F4(SfFrame *frame, SfFrame *parent);
    extern void EGSFrameSetMatrixParent(SfFrame *frame, SfSpMatrix *m);
    SfSpMatrix m;
    SfFrame *root;
    struct HmdCache *cache;
    struct HmdCacheEntry *entries;
    struct HmdNode *node;
    SfFrame **frames;
    int32_t i, j;

    cache = (struct HmdCache *)EGSMemMalloc(8);
    entries = (struct HmdCacheEntry *)EGSMemMalloc(n * sizeof(struct HmdCacheEntry));
    root = anim->root;
    if (n != 0) {
        cache->count = n;
        cache->entries = entries;
        hdr->cache = cache;
    }
    if (root == 0) {
        hdr = gPlayerInfoP->p8->p10->hdr;
        EGSFrameCreateWithNode(&root, 0);
    }
    for (i = 0; n != 0 ? i < n : i < 1; i++) {
        frames = (SfFrame **)EGSMemMalloc(hdr->count * 4);
        if (n != 0) {
            struct HmdCacheEntry *e = &entries[i];
            e->f0 = 0;
            e->frames = frames;
            e->f8 = EGSMemMalloc(hdr->count * 8);
        } else {
            anim->frames = frames;
            anim->f24 = EGSMemMalloc(hdr->count * 8);
        }
        { int32_t o = hdr->off * 4; node = (struct HmdNode *)(o + (int32_t)hdr + 0x24); }
        for (j = 0; j < hdr->count; j++) {
            m.m[0][0] = node->r[0][0];
            m.m[1][0] = node->r[0][1];
            m.m[2][0] = node->r[0][2];
            m.m[0][1] = node->r[1][0];
            m.m[1][1] = node->r[1][1];
            m.m[2][1] = node->r[1][2];
            m.m[0][2] = node->r[2][0];
            m.m[1][2] = node->r[2][1];
            m.m[2][2] = node->r[2][2];
            m.t[0] = node->t[0];
            m.t[1] = node->t[1];
            m.t[2] = node->t[2];
            EGSFrameCreateWithNode(&frames[j], 0);
            node->frame = frames[j];
            EGSFrameSetMatrixParent(frames[j], &m);
            node = (struct HmdNode *)((uint8_t *)node + node->size);
        }
        { int32_t o = hdr->off * 4; node = (struct HmdNode *)(o + (int32_t)hdr + 0x24); }
        for (j = 0; j < hdr->count; j++) {
            func_801666F4(frames[j], node->parent >= 0 ? frames[node->parent] : root);
            node = (struct HmdNode *)((uint8_t *)node + node->size);
        }
    }
}

void EGSAnimHMDLink(uint8_t *object, uint8_t *parent, SfAddress animation, int32_t option)
{
    extern void InitCallee_80166728(uint8_t *parent, uint8_t *object, int32_t option);
    *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x10) + 0x20) = (SfAddress)(uintptr_t)parent;
    *(uint32_t *)(uintptr_t)(*(SfAddress *)(object + 0x10) + 0x28) |= 0x400000;
    *(SfAddress *)(object + 0x18) = 0;
    *(SfAddress *)(object + 0x24) = 0;
    if (!(*(uint32_t *)(uintptr_t)(*(SfAddress *)(object + 0x10) + 0x28) & 0x800000)
        && (!option || !*(SfAddress *)(parent + 0x10))) {
        InitCallee_80166728(parent, object, option);
    }
    *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x10) + 0x2C) = animation;
    *(SfAddress *)(object + 0x20) = 0;
}

/* EGSAnimHMDCreate: Allocates and initialises an animated HMD record: links it to its master animation, clears its state bitfields and creates its frame. */
int32_t EGSAnimHMDCreate(void *model, int32_t animations, int32_t unused, uint8_t shaded, void **out, int32_t link)
{
    typedef struct { int32_t x, y, z, pad; } SfHmdBoxCorner;
    typedef struct {
        SfHmdBoxCorner min;
        SfHmdBoxCorner max;
        uint32_t opaque20[2];
        uint32_t flags;
    } SfHmdMaster;
    typedef struct {
        uint32_t word0;
        int16_t scale[3];
        int16_t pad0a;
        int16_t rotation[3];
        int16_t pad12;
    } SfHmdState;
    typedef struct {
        uint32_t word0;
        uint32_t word4;
        uint8_t byte8;
        uint8_t intensity;
        uint8_t byte10;
        uint8_t byte11;
        void *frame;
        SfHmdMaster *master;
        uint32_t half20 : 16;
        uint32_t byte22 : 8;
        uint32_t bit24 : 1;
        uint32_t bits25 : 7;
        uint32_t word24;
        SfHmdState *hmd;
        uint32_t opaque20[2];
        uint32_t word40;
    } SfHmdAnim;
    extern SfHmdBoxCorner hmdMin;
    extern SfHmdBoxCorner hmdMax;
    extern SfHmdMaster *FindMasterAnim(void *model, SfHmdAnim *anim, int32_t flags);
    extern void EGSAnimHMDLink(SfHmdAnim *anim, void *model, int32_t animations, int32_t link);
    SfHmdAnim *anim;
    SfHmdState *hmd;
    SfHmdMaster *master;

    anim = EGSMemMalloc(sizeof(SfHmdAnim));
    hmd = EGSMemMalloc(sizeof(SfHmdState));
    master = FindMasterAnim(model, anim, 0x400000);
    if (!shaded)
        master->flags |= 0x2000000;
    master->min = hmdMin;
    master->max = hmdMax;
    EGSFrameCreateWithNode(&anim->frame, 0);
    anim->intensity = 128;
    anim->word0 = 0;
    anim->word4 = 0;
    anim->byte8 = 0;
    anim->byte10 = 0;
    anim->byte11 = 0;
    anim->master = master;
    anim->half20 = 0;
    anim->byte22 = 0;
    anim->bit24 = 0;
    anim->bits25 = 0;
    anim->word40 = 0;
    hmd->scale[2] = 500;
    hmd->scale[1] = 500;
    hmd->scale[0] = 500;
    hmd->pad0a = 0;
    hmd->rotation[2] = 0;
    hmd->rotation[1] = 0;
    hmd->rotation[0] = 0;
    hmd->word0 = 0;
    anim->hmd = hmd;
    EGSAnimHMDLink(anim, model, animations, link);
    *out = anim;
    return 0;
}

int32_t EGSAnimSimpleCreate(SfAddress model, SfAddress source, uint32_t flags, uint8_t **out)
{
    extern uint8_t *FindMasterAnim(SfAddress model, uint8_t *anim, uint32_t flags);
    extern void EGSAnimInitBox(uint8_t *master, SfAddress model);
    uint8_t *master;
    if (model == 0) {
        return 1;
    }
    *out = (uint8_t *)(uintptr_t)EGSMemMalloc(28);
    master = FindMasterAnim(model, *out, flags);
    *(uint8_t **)(*out + 16) = master;
    if (!(flags & 0x1000000)) {
        EGSAnimInitBox(master, model);
    }
    *(SfAddress *)(master + 32) = model;
    (*out)[8] = 0;
    (*out)[9] = 64;
    (*out)[10] = 0;
    (*out)[11] = 0;
    *(SfAddress *)(*out + 12) = source;
    *(SfAddress *)(*out + 0) = 0;
    *(SfAddress *)(*out + 4) = 0;
    *(int16_t *)(*out + 20) = 0;
    *(SfAddress *)(*out + 24) = 0;
    return 0;
}

SfAddress EGSAnimCreateMasterAnim(SfAddress animation, uint32_t flags)
{
    extern SfAddress InitCallee_80166568(SfAddress animation, int32_t mode, uint32_t flags);
    extern void InitCallee_80017EAC(SfAddress master, SfAddress animation);
    SfAddress master;
    if (animation == 0) {
        return 0;
    }
    master = InitCallee_80166568(animation, 0, flags);
    if ((flags & 0x1000000) == 0) {
        InitCallee_80017EAC(master, animation);
    }
    *(SfAddress *)(uintptr_t)(master + 0x20) = animation;
    return master;
}

/* INIT.OVL routines recovered by agent ovl-a (round 2); names from SYPHON.MAP unless marked AUTHORED. */
void EGSDisplayReinitCameras(void)
{
    typedef struct { SfAddress head; uint32_t word[2]; } SfDisplayInterrupt;
    extern SfAddress gDisplayInterruptList;
    extern SfAddress gTextureAnimationList;
    extern SfAddress gFlashlightList;
    extern SfAddress gFlashlightFrame;
    extern uint8_t gFlashlightHeadFlag;
    extern SfAddress gFlashEffect;
    extern SfAddress gPointSourceList;
    extern SfAddress gScrimModel;
    extern uint8_t gRearViewFlag;
    extern uint8_t gFogScrimFlag;
    extern SfAddress gInfraredMode;
    extern SfAddress gMonitorCam;
    extern SfDisplayInterrupt gDisplayInterruptArray[12];
    extern SfAddress gPointSourceCount;
    extern int16_t masterAnimCount;
    extern void InitImages(void);
    extern void InitDamagePolys(void);
    int32_t i;
    gCameraID = 0;
    gHMDVertTriplets = 0;
    gDisplayInterruptList = 0;
    gTextureAnimationList = 0;
    gFlashlightList = 0;
    gFlashlightFrame = 0;
    gFlashlightHeadFlag = 1;
    gFlashEffect = 0;
    gPointSourceList = 0;
    gScrimModel = 0;
    gRearViewFlag = 0;
    gFogScrimFlag = 0;
    gInfraredMode = 0;
    gMonitorCam = 0;
    for (i = 132; i >= 0; i -= 12) {
        *(SfAddress *)((uint8_t *)gDisplayInterruptArray + i) = 0;
    }
    gPointSourceCount = 0;
    masterAnimCount = -1;
    InitImages();
    InitDamagePolys();
}

/* Bulk sweep round 32: INIT overlay routine. Compiled with gcc-2.7.2-psx and checked against its retail
 * INIT.OVL offset and SHA-256. */

/* ModelStreamInit: Opens the level model hog for streaming, reads its directory, allocates the HMD cache and records each model block header. */
void ModelStreamInit(int32_t count) {
    extern int32_t D_8013BF10;
    extern SfHogSectorHeaderView *gModelStreamHeader;
    extern SfHog D_8011F9E8;
    extern char D_80158D54[];
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern SfAddress D_8011F328;
    extern SfAddress gModelHogs[];
    extern uint8_t gModelHeaders[][0x28];
    extern int32_t D_8013BF04;
    extern void EGSAnimCreateHMDCache(void *, int32_t *, int32_t);
    char name[40];
    SfAddress block;
    SfHogSectorHeaderView *dir;
    int32_t i;
    int32_t n;
    SfAddress *file;
    if ((int16_t)gHMDVertTriplets < 100) gHMDVertTriplets = 100;
    D_8013BF10 = 0;
    D_8011F9E8.header = (SfAddress)(gModelStreamHeader = (SfHogSectorHeaderView *)EGSMemMalloc(0x80));
    dir = (SfHogSectorHeaderView *)EGSMemMalloc(0x800);
    sprintf(name, D_80158D54, gLevelNames[gSysInfo]);
    file = &D_8011F328;
    EGSFileOpen(name, file);
    EGSFileReadHogDirectory((SfFileSlot *)D_8011F328, dir);
    EGSFileClose(file);
    EGSMiscMemcpy(gModelStreamHeader, dir, 0x20);
    OpenHogForStreaming(name, gModelStreamHeader);
    EGSMemFree((SfAddress)dir);
    for (i = 0; i < count; i++) {
        gModelHogs[i] = EGSMemMalloc(0x4000);
        EGSAnimCreateHMDCache(gModelHeaders[i], &D_8013BF04, 5);
    }
    n = EGSHogGetBlockCount(&D_8011F9E8);
    for (i = 0; i < n; i++) {
        EGSHogGetBlockName(&D_8011F9E8, i, &block);
    }
}

void EGSLensFlareInitSystem(void *context)
{
    extern SfAddress lensFlareSources_80116BB0;
    extern SfAddress lensFlareResults_8013C9B0;
    extern SfAddress InitCallee_80010654(SfAddress source, void *context);
    int32_t i = 0;
    SfAddress *dest = &lensFlareResults_8013C9B0;
    SfAddress *source = &lensFlareSources_80116BB0;
    while (i < 4) {
        *dest = InitCallee_80010654(*source, context);
        source++;
        dest++;
        i++;
    }
}

/* INIT +0xE7E4. Each of the three packet groups holds four flares.
 * The piece count selects a single quad, a mirrored pair, or four quadrants. */
void EGSLensFlareInitCamera(uint8_t *camera, int32_t count, uint32_t textures)
{
    typedef struct { int16_t x, y, z, pad; } Vertex;
    typedef struct { int32_t pieces; Vertex vertices[16]; } Params;
    typedef struct { uint8_t pad[20]; uint16_t width, height; uint8_t rest[20]; } Texture;
    typedef struct { int32_t tag; uint8_t pad[11], flags, rest[32]; } Packet;
    typedef struct { Packet *first[4]; Packet packets[16]; } Group;
    typedef struct { int32_t active; Group groups[3]; int32_t lights[30][3]; } State;
    extern int32_t mTextureListIndexes[], mSizeFractions[];
    extern int32_t lensFlareLimitX[], lensFlareLimitY[];
    extern Params mEGSLensFlareParams[];
    extern void EGSDisplayBuildPoly4FT(Packet *, int, int, int, int, int, Texture *, int);
    State *state = (State *)EGSMemMalloc(0xaa0);
    int i, j, k;
    Group *group;
    int (*lights)[3];

    *(State **)(camera + 0x1d4) = state;
    state->active = 0;
    lights = state->lights;
    for (i = 29; i >= 0; --i)
        lights[i][0] = 0;
    for (i = 0, group = state->groups; i < 3; ++i, ++group) {
        Packet **first;
        int offset;
        Packet *packet;

        for (j = 0, first = group->first, offset = 0, packet = group->packets;
             j < 4; ++first, ++j, offset += sizeof(Params)) {
            int tex = mTextureListIndexes[j];
            int n = ((Params *)((uint8_t *)mEGSLensFlareParams + offset))->pieces;
            Vertex *base = ((Params *)((uint8_t *)mEGSLensFlareParams + offset))->vertices;
            Packet *head;
            int w, h, x, y;
            Texture *texture;

            *first = packet;
            if (tex >= count)
                tex %= count;
            texture = &((Texture *)textures)[tex];
            w = texture->width * mSizeFractions[j] / 8192;
            h = texture->height * mSizeFractions[j] * 320 / (8192 * 384);
            x = w >> 1;
            y = h >> 1;
            lensFlareLimitX[j] = w / 8192 + (*(int16_t **)(camera + 12))[2] / 2;
            lensFlareLimitY[j] = h / 8192 + (*(int16_t **)(camera + 12))[3] / 2;

            head = packet;
            for (k = 0; k < n; ++k) {
                Packet *cur = &head[k];
                Vertex *v = base + k * 4;

                switch (n) {
                case 1:
                    v[0].x = -x; v[0].y = y;
                    v[1].x = x; v[1].y = y;
                    v[2].x = -x; v[2].y = -y;
                    v[3].x = x; v[3].y = -y;
                    break;
                case 2:
                    v[0].x = 0; v[0].y = h;
                    if (k) v[1].x = -w; else v[1].x = w;
                    v[1].y = h;
                    v[2].x = 0; v[2].y = -h;
                    if (k) v[3].x = -w; else v[3].x = w;
                    v[3].y = -h;
                    break;
                case 4:
                    v[0].x = 0; v[0].y = 0;
                    if (k != 0 && k != 2) v[1].x = -w; else v[1].x = w;
                    v[1].y = 0;
                    v[2].x = 0;
                    if (k == 0 || k == 1) v[2].y = -h; else v[2].y = h;
                    if (k != 0 && k != 2) v[3].x = -w; else v[3].x = w;
                    if (k == 0 || k == 1) v[3].y = -h; else v[3].y = h;
                    break;
                }
                EGSDisplayBuildPoly4FT(cur, 0, 0, 0, 0, 0, &((Texture *)textures)[tex], 1);
                cur->tag = 0;
                cur->flags |= 2;
                ++packet;
            }
        }
    }
}

void SYSCameraInit(void)
{
    extern void InitCallee_80025E40(void *destination, int32_t value, int32_t size);
    extern void InitCallee_800F4190(void *destination, int32_t value, int32_t size);
    extern uint8_t CameraBuffer0;
    extern uint8_t CameraBuffer1;
    extern uint8_t CameraBuffer2;
    extern int16_t CameraGlobal0;
    extern int32_t CameraGlobal1;
    extern int32_t CameraGlobal2;
    extern int32_t CameraGlobal3;
    CameraGlobal0 = 0;
    CameraGlobal1 = 0;
    CameraGlobal2 = 0;
    InitCallee_80025E40(&CameraBuffer0, 0, 0x230);
    InitCallee_80025E40(&CameraBuffer1, 0, 0x1950);
    InitCallee_800F4190(&CameraBuffer2, 0, 8);
    CameraGlobal3 = 0;
}

/* SYPHON.MAP CameraInit (INIT offset 0xEC98, directly after the credited
 * SYSCameraInit). Creates a camera, chooses mode 0xB for split-screen,
 * level 0xE or ARENA levels, assigns the next camera id and sets its yaw. */
uint8_t *CameraInit(const SfOffset4 *defaults, int32_t angle, int32_t fov, uint8_t *fourth, uint8_t fifth, uint32_t seventh)
{
    extern void EGSDisplayProjectionAngleToDistance(int32_t angle, uint16_t *out);
    extern void EGSFrameSetRotationYXZ(void *frame, int32_t x, int32_t y);
    extern int strncmp(const char *a, const char *b, int n);
    extern uint16_t CameraGlobal0;
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern char cameraArenaLevel_80158D64[];
    uint16_t distance;
    struct { void *frame; uint16_t pad4; uint16_t flags; uint8_t pad8[0xC]; int32_t id; } *camera;
    uint32_t mode;

    EGSDisplayProjectionAngleToDistance(fov, &distance);
    mode = 2;
    if (gCameraID < 2 || gSysInfo == 0xE ||
        strncmp(gLevelNames[gSysInfo], cameraArenaLevel_80158D64, 5) == 0) {
        mode = 0xB;
    }
    EGSCameraCreate(0, defaults, distance, fourth, fifth, mode, seventh, (SfAddress *)&camera);
    camera->id = (int16_t)CameraGlobal0++;
    camera->flags |= 8;
    EGSFrameSetRotationYXZ(camera->frame, 0, angle);
    return (uint8_t *)camera;
}

/* InitFunction_0EDC0: Camera lens setup after CameraInit: copies the default 16-byte vector at 0x80158BEC twice and calls 0x80167510 with the projection distance rcos(0x19D) * 192 / rsin(0x19D), the table at 0x8011F04C, 0 and 2400. */
void InitFunction_0EDC0(void)
{
    typedef struct { int32_t v[4]; } Q;
    extern Q D_80158BEC;
    extern int32_t D_8011F04C;
    extern int32_t rsin(int32_t a);
    extern void func_80167510(Q *a, Q *b, int32_t c, int32_t *d, int32_t e, int32_t f);
    Q a, b;
    int32_t s;

    a = D_80158BEC;
    b = D_80158BEC;
    s = rcos(0x19D);
    func_80167510(&a, &b, s * 192 / rsin(0x19D), &D_8011F04C, 0, 0x960);
}

/* Bulk sweep round 41: seven INIT overlay routines and two MOVIE overlay routines. Six INIT routines
 * were written from the SF2 retail disassembly; iInterfaceCreateMultiplayer, movieGetFrameFromStream
 * and MovieOpen are ported from matched SF3 routines. Each is compiled with gcc-2.7.2-psx and checked
 * against its retail overlay file offset and SHA-256; the manifest records any assembler flags. */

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

/* Adapted from the SF3 project level_dat_overlay.c (MIT, Timur Gagiev, 2026).
 * Both complete bodies independently match the SF2 NTSC-U retail overlays. */

/* A small allocator/initializer wrapper before GameCameraInit. */
SfAddress InitFunction_0F1BC(void)
{
    extern void InitCallee_80167A6C(SfAddress object);
    SfAddress object = EGSMemMalloc(0x1CF8);
    InitCallee_80167A6C(object);
    return object;
}

/* SF3 retail BIN/INIT.OVL +0xF468 (1,272 bytes): InitFunction_0F468. Placeholder offset name; no SF1/SF2
 * name is attested. Game camera setup: clears the camera block, runs the full camera setup (InitFunction_0F108)
 * with the rcos/rsin(0x19D) projection distance, copies the default mode, target and channel tables, resets the
 * per-channel state, scrim and target slots, then seeds move channel 0 (0xAD, then 0x33B twice) through
 * CameraSetMoveValue. Retail keeps an empty five-iteration counting loop after the channel registration calls;
 * it is reproduced as written. Fresh C from the SF3 disassembly; assembled with --expand-div for the projection
 * divide-trap checks. */
void InitFunction_0F1F4(void *cam0)
{
typedef struct { int32_t vx, vy, vz, pad; } SfGcVec;
typedef struct { int32_t w[8]; } SfGcBlock;
typedef struct { int32_t w[56]; } SfGcE0;
typedef struct {
    int32_t a, b;
    int32_t z[4];
    SfGcBlock block;
    uint8_t flag;
    uint8_t pad[3];
} SfGc3C;
typedef struct { int32_t value; int32_t pad[4]; } SfGc14;
typedef struct { uint8_t flag; uint8_t pad[0x43]; } SfGc44;
typedef struct { int32_t id; int32_t pad[8]; } SfGc24;
typedef struct {
    uint8_t pad00[0xA4];
    SfCameraMoveChannel *channels;
    SfCameraMoveScratch scratch;
    uint8_t padD8[0x14];
    SfGcBlock blockEC;
    int32_t word10C;
    SfGcBlock block110;
    int32_t word130;
    int32_t word134;
    uint8_t byte138;
    uint8_t pad139[3];
    int32_t word13C;
    SfGcE0 e0[15];
    SfGc3C x3c[18];
    uint8_t byte1298;
    uint8_t byte1299;
    uint8_t byte129A;
    uint8_t pad129B[0x21];
    SfGc14 x14[5];
    void *scrim[2];
    int32_t word1328;
    uint8_t byte132C;
    uint8_t pad132D[3];
    int32_t word137C;
    SfGc44 x44[5];
    uint8_t byte14D4;
    uint8_t byte14D5;
    uint8_t byte14D6;
    uint8_t pad14D7;
    int32_t word14D8;
    int32_t word14DC;
    int32_t word14E0;
    int32_t word14E4;
    int32_t word14E8;
    int32_t word14EC;
    SfGc24 x24[4];
    uint8_t pad1580[0x7C4];
} SfGameCam;

extern SfGcVec D_8015EDC8;
extern SfGcVec D_8015EDD8;
extern SfGcBlock D_8010F0D0;
extern SfGcE0 D_8010F630[15];
extern SfGc3C D_80110350[18];
extern uint8_t D_80121D44[];
extern uint8_t D_80121D4C[];
extern uint8_t D_80110884[];
extern uint8_t D_80122374;
extern int rcos(int a);
extern int rsin(int a);
extern uint8_t InitFunction_0F108(void *cam, void **display, SfGcVec *pos, SfGcVec *angle, int32_t fov,
                                  uint8_t *view, uint8_t priority, uint32_t seventh, int32_t infoCount,
                                  int32_t dataCount, uint8_t *mode, void *params, uint8_t activate, uint8_t show);
extern void func_800372A0(SfGameCam *cam, int32_t value, int32_t index, int32_t extra);

    SfGameCam *cam = (SfGameCam *)cam0;

    SfGcVec pos = D_8015EDC8;
    SfGcVec angle = D_8015EDD8;
    int32_t s;
    int32_t i;
    int32_t j;
    SfCameraMoveChannel *ch;

    if (cam != 0) {
        memset(cam, 0, sizeof(*cam));
        s = rcos(0x19D);
        InitFunction_0F108(cam, 0, &pos, &angle, s * 192 / rsin(0x19D), D_80121D44, 0, 0x960, 2, 9,
                           D_80110884, D_80121D4C, 0, 0);
        cam->blockEC = D_8010F0D0;
        cam->word10C = 0;
        cam->block110 = D_8010F0D0;
        cam->word130 = 0;
        cam->word134 = -1;
        cam->byte138 = 0;
        cam->word13C = 0;
        for (i = 0; i < 15; i++)
            cam->e0[i] = D_8010F630[i];
        for (i = 0; i < 18; i++)
            cam->x3c[i] = D_80110350[i];
        cam->byte1298 = 1;
        cam->byte1299 = 0;
        cam->byte129A = 1;
        for (j = 0; j < 18; j++) {
            cam->x3c[j].z[0] = 0;
            cam->x3c[j].z[1] = 0;
            cam->x3c[j].z[2] = 0;
            cam->x3c[j].z[3] = 0;
            cam->x3c[j].block = D_8010F0D0;
            cam->x3c[j].flag = 0;
        }
        for (i = 0; i < 5; i++)
            cam->x14[i].value = 0;
        func_800372A0(cam, 0x22, 0, 0);
        if (D_80122374)
            func_800372A0(cam, 0x1E0, 1, 0);
        else
            func_800372A0(cam, 0x160, 1, 0);
        func_800372A0(cam, 0x33B, 2, 0);
        func_800372A0(cam, 0x13, 3, 0);
        func_800372A0(cam, 0x80000001, 4, 0);
        for (i = 0; i < 5; i++)
            ;
        for (i = 0; i < 2; i++)
            cam->scrim[i] = 0;
        cam->word1328 = 0;
        cam->byte132C = 0;
        for (i = 0; i < 5; i++)
            cam->x44[i].flag = 0;
        cam->word137C = 0;
        cam->byte14D4 = 1;
        cam->byte14D5 = 1;
        cam->byte14D6 = 1;
        cam->word14D8 = 0;
        cam->word14DC = 0;
        cam->word14E0 = 0;
        cam->word14E8 = 0;
        for (i = 0; i < 4; i++)
            cam->x24[i].id = -1;
        cam->word14EC = 0;
        cam->scratch.packet_08.word[0] = 0xAD;
        cam->scratch.enabled_2c = 1;
        CameraSetMoveValue(&cam->channels->value_9c, &cam->channels->auxiliary_bc, cam->channels->word_04,
                           &cam->scratch);
        cam->scratch.packet_08.word[0] = 0x33B;
        cam->scratch.enabled_2c = 1;
        CameraSetMoveValue(&cam->channels->value_ac, &cam->channels->auxiliary_cc, cam->channels->word_04,
                           &cam->scratch);
        ch = cam->channels;
        cam->scratch.packet_08.word[0] = 0x33B;
        CameraSetMoveValue(&ch->value_0c, 0, ch->word_04, &cam->scratch);
        ch->state_1c.word[0] = 0;
        ch->state_1c.word[1] = 0;
        ch->state_1c.word[2] = 0;
        ch->state_2c.word[0] = 0;
        ch->state_2c.word[1] = 0;
        ch->state_2c.word[2] = 0;
    }
}

void InitFunction_0F6EC(void)
{
    extern int32_t InitGlobal_8011F9D0;
    extern volatile uint8_t InitArray_8013BB10;
    extern uint8_t InitArray_8013BB40;
    int32_t outer;
    int32_t offset;
    int32_t inner;
    InitGlobal_8011F9D0 = 0;
    outer = 0;
    offset = 0;
    do {
        int32_t cell;
        inner = 0;
        cell = offset;
        do {
            *(volatile int32_t *)(&InitArray_8013BB10 + cell) = 0;
            *(int32_t *)(&InitArray_8013BB40 + offset) = 0;
            cell += 0x30;
        } while (++inner <= 0);
        outer++;
        offset += 0x3C;
    } while (outer < 6);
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

void ShadowLoadTexture(void)
{
    extern uint8_t shadowTexture_80169798;
    extern void InitCallee_800F1598(const int16_t *rect, const void *texture);
    int16_t rect[4];
    rect[0] = 0x3E0;
    rect[1] = 0x120;
    rect[2] = 0x10;
    rect[3] = 0x20;
    InitCallee_800F1598(rect, &shadowTexture_80169798);
}

void ShadowCreateAndLoadTexture(void)
{
    extern void ShadowCreateTexture(void);
    extern void ShadowLoadTexture(void);
    ShadowCreateTexture();
    ShadowLoadTexture();
}

void iSndLoadToSoundRam(int32_t slot, char *name, int32_t unused, SfHog *hog)
{
    extern SfAddress mSndBankList[];
    extern SfHog *mSndHogFile;
    extern char sndHeaderSuffix_80158D8C[];
    extern char sndBodySuffix_80158D90[];
    extern char *strcat(char *destination, const char *source);
    extern int32_t EGSHogGetBlockByName(SfHog *hog, const char *name, SfAddress *block);
    extern void snd_BankTransfer(SfAddress body, SfAddress header, uint32_t size, int32_t a, int32_t b);
    extern void snd_EndBankTransfer(SfAddress body);
    char path[16];
    uint32_t size;
    SfAddress header;
    SfAddress body;
    mSndBankList[slot] = 0;
    strcpy(path, name);
    strcat(path, sndHeaderSuffix_80158D8C);
    EGSHogGetBlockSize(hog, EGSHogGetIdByName(hog, path), &size);
    EGSHogGetBlockByName(hog, path, &header);
    strcpy(path, name);
    strcat(path, sndBodySuffix_80158D90);
    EGSHogGetBlockByName(mSndHogFile, path, &body);
    snd_BankTransfer(body, header, size, 0, 0);
    while (!snd_IsCurrentTransferComplete()) {
    }
    snd_EndBankTransfer(body);
    mSndBankList[slot] = body;
}

/* SysInitSound: Sound system init: picks the reverb type by level (2 for levels 4, 11, 15, 18, 19 and 23-42, else 3), opens the sound hog, loads the four sound banks to sound RAM, registers the MIDI data (hog block and the bank's own), resolves the bank cross references, resets the sound state words, the eight voice slots and the five music-excite records (with the fixed excite table), and restores the master volumes, stereo mode and excite level. */
void SysInitSound(const char *name, uint32_t parameter)
{
    struct SndT1 { int32_t f0; int32_t f4; int32_t f8; uint8_t pad0c[0xc]; int32_t f18; };
    struct SndT2 { int8_t b0; int8_t b1; int8_t b2; uint8_t pad3; int32_t f4; int32_t f8; };
    extern int16_t gSysInfo;
    extern int32_t *D_8011F904[];
    extern int32_t mSndHogFile;
    extern SfAddress mSndMMD;
    extern int32_t *mMMD;
    extern char D_80158D94[];
    extern char D_80158D9C[];
    extern char D_80158DA0[];
    extern char D_80158DA4[];
    extern char D_80158DA8[];
    extern uint8_t mSoundSystemInitFlag;
    extern uint8_t mExciteShootFlag;
    extern int32_t mExciteConstant;
    extern int32_t mLoopSongUpdateCounter;
    extern int32_t mPeriodicTick;
    extern int32_t mPeriodicDelay;
    extern uint8_t sf_camera_fade_flag_8011f650;
    extern uint8_t gLevelFlag_8011F6D8;
    extern struct SndT1 D_80134D4C[];
    extern struct SndT2 D_80134E2C[];
    extern int8_t mMstrVol;
    extern int8_t D_8011F1A5;
    extern int8_t D_8011F1A6;
    extern uint8_t mStereoModeFlag;
    extern void snd_SetReverbType(int32_t type);
    extern void snd_SetReverbDepth(int32_t a, int32_t b);
    extern int32_t EGSHogGetBlockByName(int32_t hog, char *name, SfAddress *out);
    extern void snd_RegisterMIDI(SfAddress mmd);
    extern void snd_ResolveBankXREFS(void);
    extern void snd_SetMasterVolume(int32_t which, int32_t vol);
    extern void snd_SetPlaybackMode(int32_t mode);
    extern void SysSoundClearCBINFO(void);
    /* Block-name buffer of the original routine. The SF1 prototype SysInitSound (SCUS_942.40, 0x8006A100) uses a
     * char[32] at sp+0x10 to turn each X.VB hog block name into X.VH (strcpy, strlen, buf[len-1] = 'H'), with the hog
     * handle right after it at sp+0x30. SF2 (and SF3 retail INIT 0x8016E60C) moved that per-bank loop into
     * iSndLoadToSoundRam, but SysInitSound keeps the same frame: 32 untouched bytes at sp+0x10, hog at sp+0x30. */
    char vhName[32];
    SfAddress hog;
    int32_t *data;
    int32_t i;
    int32_t count;

    if (name != 0) {
        if (gSysInfo == 18 || gSysInfo == 19 || gSysInfo == 15 || gSysInfo == 4 || gSysInfo == 11
            || (gSysInfo >= 23 && gSysInfo <= 42))
            snd_SetReverbType(2);
        else
            snd_SetReverbType(3);
        snd_SetReverbDepth(0, 0);
        EGSHogOpen(name, parameter, &hog);
        data = *(int32_t **)hog;
        D_8011F904[0] = data + *data;
        iSndLoadToSoundRam(3, D_80158D94, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(0, D_80158D9C, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(1, D_80158DA0, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(2, D_80158DA4, mSndHogFile, (SfHog *)hog);
        EGSMemFree((SfAddress)D_8011F904[0]);
        mSndMMD = 0;
        if (EGSHogGetBlockByName(mSndHogFile, D_80158DA8, &mSndMMD) == 0)
            snd_RegisterMIDI(mSndMMD);
        count = *D_8011F904[0];
        mMMD = 0;
        if (count != 0) {
            mMMD = D_8011F904[0] + count;
            snd_RegisterMIDI((SfAddress)mMMD);
        }
        snd_ResolveBankXREFS();
        mSoundSystemInitFlag = 1;
        mExciteShootFlag = 0;
        mExciteConstant = 0;
        mLoopSongUpdateCounter = 0;
        mPeriodicTick = 0;
        mPeriodicDelay = -1;
        sf_camera_fade_flag_8011f650 = 0;
        gLevelFlag_8011F6D8 = 0;
        for (i = 0; i < 8; i++) {
            D_80134D4C[i].f0 = -1;
            D_80134D4C[i].f4 = -1;
            D_80134D4C[i].f8 = 0;
            D_80134D4C[i].f18 = 0;
        }
        for (i = 0; i < 5; i++) {
            D_80134E2C[i].b0 = -1;
            D_80134E2C[i].b1 = -1;
            D_80134E2C[i].b2 = -1;
            D_80134E2C[i].f4 = 0;
            D_80134E2C[i].f8 = 0;
        }
        D_80134E2C[0].b0 = 1;
        D_80134E2C[0].b1 = 23;
        D_80134E2C[0].b2 = 27;
        D_80134E2C[0].f8 = 10;
        D_80134E2C[1].b0 = 2;
        D_80134E2C[1].b1 = 0;
        D_80134E2C[1].b2 = 7;
        D_80134E2C[1].f8 = 5;
        D_80134E2C[2].b0 = 2;
        D_80134E2C[2].b1 = 12;
        D_80134E2C[2].b2 = 15;
        D_80134E2C[2].f8 = 5;
        D_80134E2C[3].b0 = 2;
        D_80134E2C[3].b1 = 37;
        D_80134E2C[3].b2 = 41;
        D_80134E2C[3].f8 = 5;
        snd_SetMasterVolume(0, mMstrVol);
        snd_SetMasterVolume(1, D_8011F1A5);
        snd_SetMasterVolume(2, D_8011F1A6);
        snd_SetPlaybackMode(mStereoModeFlag);
        SysSetMusicExciteLevel(1);
        SysSoundClearCBINFO();
    }
}

void SysInitMenuSoundBank(void)
{
    typedef struct { uint32_t word[5]; } SfPath20;
    extern SfPath20 menuSoundHeaderPath_80158DB0;
    extern SfPath20 menuSoundBodyPath_80158DC4;
    extern SfAddress mSndBankList[];
    extern int32_t SysLoadData(char *path, SfAddress *buffer, int32_t flags);
    extern void snd_BankTransfer(SfAddress first, SfAddress second, int32_t size, int32_t a, int32_t b);
    extern void snd_EndBankTransfer(SfAddress first);
    extern void snd_SetReverbType(int32_t type);
    extern void snd_SetReverbDepth(int32_t left, int32_t right);
    extern void snd_ResolveBankXREFS(void);
    union { SfPath20 literal; char text[32]; } path;
    SfAddress first;
    SfAddress second;
    SfAddress heap;
    int32_t size;
    path.literal = menuSoundHeaderPath_80158DB0;
    SysLoadData(path.text, &first, 0);
    heap = EGSMemGetHeap();
    path.literal = menuSoundBodyPath_80158DC4;
    size = SysLoadData(path.text, &second, 0);
    if (second != 0 && first != 0) {
        snd_BankTransfer(first, second, size, 0, 0);
        while (!snd_IsCurrentTransferComplete()) {
        }
        snd_EndBankTransfer(first);
        mSndBankList[5] = first;
    }
    EGSMemSetHeap(heap);
    snd_SetReverbType(3);
    snd_SetReverbDepth(6553, 6553);
    snd_ResolveBankXREFS();
}
