#include "sf/recovered.h"

int32_t iCobjInfoAdd(uint8_t *info, uint8_t **list)
{
    uint8_t *entry = *list;
    while (entry && entry != info) {
        entry = *(uint8_t **)(entry + 0x10);
    }
    if (entry == info) {
        return 0;
    }
    *(uint8_t **)(info + 0x10) = *list;
    *list = info;
    return 1;
}

/* iCobjAdd: SYPHON.MAP name (mCobjInfoUnusedList from the same map); copies a collision object record into a node from the unused list unless its owner is already listed. Ported from SF3 main-b. gcc-2.7.2-psx, assembler -G8. */
uint32_t iCobjAdd(uint8_t *info_, uint8_t *list_)
{
    typedef struct SfCobjNode {
        uint32_t owner_00;
        uint8_t pad_04[3];
        uint8_t pooled_07;
        uint8_t pad_08[8];
        struct SfCobjNode *next_10;
    } SfCobjNode;
    extern SfCobjNode *mCobjInfoUnusedList;
    extern uint32_t iCobjInfoAdd(SfCobjNode *info, SfCobjNode **list);
    SfCobjNode *info = (SfCobjNode *)info_;
    SfCobjNode **list = (SfCobjNode **)list_;
    SfCobjNode *node;
    SfCobjNode *fresh;

    if (mCobjInfoUnusedList == 0)
        return 0;
    node = *list;
    while (node != 0 && node->owner_00 != info->owner_00)
        node = node->next_10;
    if (node->owner_00 == info->owner_00)
        return 0;
    fresh = mCobjInfoUnusedList;
    mCobjInfoUnusedList = fresh->next_10;
    *fresh = *info;
    fresh->pooled_07 = 1;
    iCobjInfoAdd(fresh, list);
    return 1;
}

int32_t iCobjRemove(SfAddress gobj, uint8_t **list)
{
    extern uint8_t *mCobjInfoUnusedList;
    uint8_t *entry = *list;
    uint8_t *previous = 0;
    uint8_t *unused;
    while (entry) {
        if (*(SfAddress *)entry == gobj) {
            break;
        }
        previous = entry;
        entry = *(uint8_t **)(entry + 0x10);
    }
    if (entry == 0) {
        return 0;
    }
    if (previous == 0) {
        *list = *(uint8_t **)(entry + 0x10);
    } else {
        *(uint8_t **)(previous + 0x10) = *(uint8_t **)(entry + 0x10);
    }
    if (entry[7] == 1) {
        unused = mCobjInfoUnusedList;
        mCobjInfoUnusedList = entry;
        *(uint8_t **)(entry + 0x10) = unused;
    } else {
        *(uint8_t **)(entry + 0x10) = 0;
    }
    return 1;
}

/* CobjAddBulletCollisionBoxGobj/CobjAddWindowGobj: SYPHON.MAP names (incl. gCobjDummySector_Gobj); ported from SF3 main-b; the window flag is computed into a uint8_t local before the stores. Compiled with gcc-2.7.2-psx. */
int32_t CobjAddBulletCollisionBoxGobj(SfAddress gobj, uint8_t box, SfAddress data, uint8_t window)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern int32_t iCobjAdd(void *info, uint8_t *list);
    struct {
        SfAddress gobj;
        uint8_t kind;
        uint8_t box;
        uint8_t flags;
        uint8_t pad;
        uint8_t used;
        uint8_t pad2[3];
        SfAddress data;
        SfAddress next;
    } info;
    info.gobj = gobj;
    info.box = box;
    { uint8_t f = (window != 0) << 1; info.kind = 2; info.flags = f; }
    info.pad = 0;
    info.data = data;
    info.used = 0;
    info.next = 0;
    iCobjAdd(&info, gCobjDummySector_Gobj + 0x2C);
    return 1;
}

int32_t CobjAddWindowGobj(SfAddress gobj, uint8_t box, SfAddress data, uint8_t window)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern int32_t iCobjAdd(void *info, uint8_t *list);
    struct {
        SfAddress gobj;
        uint8_t kind;
        uint8_t box;
        uint8_t flags;
        uint8_t pad;
        uint8_t used;
        uint8_t pad2[3];
        SfAddress data;
        SfAddress next;
    } info;
    info.gobj = gobj;
    info.box = box;
    { uint8_t f = (window != 0) << 1; info.kind = 2; info.flags = f; }
    info.pad = 0;
    info.data = data;
    info.used = 0;
    info.next = 0;
    iCobjAdd(&info, gCobjDummySector_Gobj + 0x30);
    return 1;
}

int32_t CobjAddCollisionBoxGobj(SfCollisionBoxOwner12 *owner,uint32_t unused_1,uint32_t unused_2,uint8_t enable_bit_1,uint8_t enable_bit_2)
{
    (void)unused_1;
    (void)unused_2;
    if(enable_bit_1)SF_COBJ_FLAGS(owner)->flags_0b|=2u;
    if(enable_bit_2)SF_COBJ_FLAGS(owner)->flags_0b|=4u;
    return 1;
}

int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner)
{
    SF_COBJ_FLAGS(owner)->flags_0b&=0xf9u;
    return 1;
}

int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern void iCobjRemove(uint8_t *gobj, uint8_t *list);
    iCobjRemove(gobj, gCobjDummySector_Gobj + 0x2C);
    return 1;
}

int32_t CobjRemoveWindowGobj(uint8_t *gobj)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern void iCobjRemove(uint8_t *gobj, uint8_t *list);
    iCobjRemove(gobj, gCobjDummySector_Gobj + 0x30);
    return 1;
}

/* CobjInit (SYPHON.MAP): builds the collision-info free list, clears the two dummy sectors, wires the
 * vertex/normal pointers of tempAnimFace/losAnimFace and resets every terrain sector's collision state. */
int32_t CobjInit(void)
{
    typedef struct SfCiInfo { uint8_t data_00[20]; } SfCiInfo;
    typedef struct SfCiSector {
        SfAddress w_00;
        uint8_t pad_04[0x10];
        SfAddress w_14;
        uint8_t b_18;
        uint8_t b_19;
        uint8_t b_1a;
        uint8_t b_1b;
        uint8_t b_1c;
        uint8_t pad_1d[3];
        int32_t w_20;
        int32_t w_24;
        int32_t list_28[5];
        int32_t w_3c;
    } SfCiSector;
    typedef struct SfCiFace {
        uint8_t pad_00[8];
        int16_t *normal_08;
        int16_t normal_0c[4];
        int32_t count_14;
        int16_t *verts_18[4];
    } SfCiFace;
    extern SfCiInfo mCobjInfoAllocation[];
    extern uint8_t *mCobjInfoUnusedList;
    extern SfCiSector gCobjDummySector_RotBox;
    extern SfCiSector gCobjDummySector_Gobj;
    extern SfCiFace tempAnimFace;
    extern SfCiFace losAnimFace;
    extern int16_t tempAnimFaceVertices[4][4];
    extern SfCiSector *gTerrSector;
    extern int32_t gTerrSectorCount;
    int32_t iCobjInfoAdd(uint8_t *info, uint8_t **list);
    int32_t i;
    int32_t j;

    mCobjInfoUnusedList = 0;
    for (i = 1; i < 115; i++) {
        iCobjInfoAdd(mCobjInfoAllocation[i].data_00, &mCobjInfoUnusedList);
    }
    gCobjDummySector_RotBox.w_00 = 0;
    gCobjDummySector_RotBox.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        gCobjDummySector_RotBox.list_28[i] = 0;
    }
    gCobjDummySector_Gobj.w_00 = 0;
    gCobjDummySector_Gobj.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        gCobjDummySector_Gobj.list_28[i] = 0;
    }
    tempAnimFace.verts_18[0] = tempAnimFaceVertices[0];
    tempAnimFace.verts_18[1] = tempAnimFaceVertices[1];
    tempAnimFace.verts_18[2] = tempAnimFaceVertices[2];
    tempAnimFace.verts_18[3] = tempAnimFaceVertices[3];
    tempAnimFace.normal_08 = tempAnimFace.normal_0c;
    losAnimFace.normal_08 = losAnimFace.normal_0c;
    for (i = 0; i < gTerrSectorCount; i++) {
        gTerrSector[i].w_14 = gTerrSector[i].w_00;
        gTerrSector[i].b_18 = 3;
        gTerrSector[i].b_19 = 1;
        gTerrSector[i].b_1a = 0;
        gTerrSector[i].b_1b = 0;
        gTerrSector[i].w_20 = 0;
        gTerrSector[i].b_1c = 0;
        gTerrSector[i].w_24 = 0;
        for (j = 4; j >= 0; j--) {
            gTerrSector[i].list_28[j] = 0;
        }
    }
    return 1;
}

/* CobjHandleHotBoxXZ: SYPHON.MAP name (SF2 port of the SF3 main-b source; SF2 player record stride 0x55C, sector
   pointer at +0xE0). Reports whether the player's current sector flag byte (+317) for the hotbox's sector is set;
   always returns 1. */
int32_t CobjHandleHotBoxXZ(uint8_t **cobj, uint8_t *player, uint8_t *inside)
{
    struct SfPlayerHotboxView {
        uint8_t pad_000[0xE0];
        uint8_t **sector_e0;
        uint8_t pad_0e4[0x55C - 0xE4];
    };
    extern struct SfPlayerHotboxView gPlayerHotboxInfo[] __asm__("gPlayerInfo");
    uint8_t *box = *(uint8_t **)(*(uint8_t **)(*cobj + 16) + 32);

    if (box == (uint8_t *)-1) {
        *inside = 0;
    } else {
        *inside = (*gPlayerHotboxInfo[*(int32_t *)(player + 32)].sector_e0 + *(int16_t *)(box + 2))[317] != 0;
    }
    return 1;
}

/* Claude MAIN matcher round 27: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* CobjHandleHotBox: Hot-box point query (SF2 form: rotated boxes only). Stores the query's self object, clears *hit, rejects the box when the centre-to-point distance on any axis exceeds the sum of the half sizes or the larger of the two-axis half-size sums, skips a type-2 box that is the query's own object, moves the point into the box frame (ApplyMatrixLV with the box matrix plus its translation) and sets *hit when it lies inside [0, size] - with a 16-unit inner margin unless the node's +8 byte is set; flagged type-2 boxes post message 24. Fresh C from the disassembly with SF1 claude/sf1-match-main d8fe596 CobjHandleHotBox (UnfilteredSyphon cobj.c helpers) as the guide: the hot-box helpers are block macros; the unrotated flag is written through its address and is constant zero, so only its dead byte store remains (retail sb zero,144(sp)), and the inverse-matrix pointer is likewise written through its address (retail sw a0,148(sp) / reload after the call). */
int32_t CobjHandleHotBox(void *node_view, void *query_view, uint8_t *hit)
{
    typedef struct SfHhVec {
        int32_t vx, vy, vz, pad;
    } SfHhVec;
    typedef struct SfHhMtx {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfHhMtx;
    typedef struct SfHhBounds {
        SfHhVec min;
        SfHhVec max;
    } SfHhBounds;
    typedef struct SfHhRot {
        uint32_t flags;
        SfHhVec center;
        SfHhMtx mtx;
        SfHhVec size;
    } SfHhRot;
    typedef struct SfHhGobj {
        uint8_t pad00[2];
        int16_t id;
    } SfHhGobj;
    typedef struct SfHhNode {
        SfHhRot *rot;
        uint8_t type;
        uint8_t unk05;
        uint8_t flags;
        uint8_t unk07;
        uint8_t loose;
    } SfHhNode;
    typedef struct SfHhQuery {
        int32_t unk00;
        SfHhGobj *unk04;
        SfHhVec point;
        SfHhGobj *self;
    } SfHhQuery;
    extern void sfHhApply(SfHhMtx *m, SfHhVec *in, SfHhVec *out) __asm__("ApplyMatrixLV");
    extern void sfHhPost(int32_t msg, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g) __asm__("SysPostMessage");
#define node ((SfHhNode *)node_view)
#define q ((SfHhQuery *)query_view)
#define CobjHotBoxIsUnrotated(nd, out) (*(out) = 0)
#define CobjHotBoxGetInvMatrix(nd, out) (*(out) = &(nd)->rot->mtx)
#define CobjHotBoxGetOrigin(nd, out)          \
    {                                         \
        (out)->vx = -(nd)->rot->mtx.t[0];     \
        (out)->vy = -(nd)->rot->mtx.t[1];     \
        (out)->vz = -(nd)->rot->mtx.t[2];     \
    }
    SfHhVec point;
    SfHhVec center;
    SfHhVec d;
    SfHhVec half;
    SfHhVec v;
    int32_t adx;
    int32_t ady;
    int32_t adz;
    int32_t sum;
    int32_t far;
    uint8_t type;

    q->unk04 = q->self;
    *hit = 0;
    type = node->type;
    point = q->point;
    center = node->rot->center;
    d.vx = center.vx - point.vx;
    adx = d.vx >= 0 ? d.vx : -d.vx;
    d.vy = center.vy - point.vy;
    ady = d.vy >= 0 ? d.vy : -d.vy;
    d.vz = center.vz - point.vz;
    adz = d.vz >= 0 ? d.vz : -d.vz;
    v = node->rot->size;
    half.vx = v.vx >> 1;
    half.vy = v.vy >> 1;
    half.vz = v.vz >> 1;
    sum = half.vx + half.vy + half.vz;
    if (sum < adx || sum < ady || sum < adz) {
        return 1;
    }
    if (ady < adx) {
        far = adz;
        if (far < adx) {
            far = adx;
        }
    } else {
        far = adz;
        if (far < ady) {
            far = ady;
        }
    }
    if (half.vx > half.vy) {
        if (half.vy < half.vz) {
            sum = half.vx + half.vz;
        } else {
            sum = half.vy + half.vx;
        }
    } else if (half.vx < half.vz) {
        sum = half.vy + half.vz;
    } else {
        sum = half.vy + half.vx;
    }
    if (sum < far) {
        return 1;
    }
    if (type == 2 && (SfHhGobj *)node->rot == q->self) {
        return 1;
    }
    {
        SfHhBounds box;
        uint8_t unrotated;
        SfHhMtx *m;

        CobjHotBoxIsUnrotated(node, &unrotated);
        if (!unrotated) {
            CobjHotBoxGetInvMatrix(node, &m);
            sfHhApply(m, &point, &point);
            point.vx += m->t[0];
            point.vy += m->t[1];
            point.vz += m->t[2];
        } else {
            CobjHotBoxGetOrigin(node, &v);
            point.vx -= v.vx;
            point.vy -= v.vy;
            point.vz -= v.vz;
        }
        box.min.vx = 0;
        box.min.vy = 0;
        box.min.vz = 0;
        box.max = node->rot->size;
        if (point.vx >= box.min.vx && point.vx <= box.max.vx && point.vy >= box.min.vy && point.vy <= box.max.vy &&
            point.vz >= box.min.vz && point.vz <= box.max.vz) {
            if (node->loose || (point.vx >= box.min.vx + 16 && point.vx <= box.max.vx - 16 && point.vy >= box.min.vy + 16 &&
                                point.vy <= box.max.vy - 16 && point.vz >= box.min.vz + 16 && point.vz <= box.max.vz - 16)) {
                *hit = 1;
                if (type == 2 && (node->flags & 2)) {
                    sfHhPost(24, 1, q->self->id, ((SfHhGobj *)node->rot)->id, 0, 0, 0, 0);
                }
            }
        }
    }
    return 1;
#undef node
#undef q
#undef CobjHotBoxIsUnrotated
#undef CobjHotBoxGetInvMatrix
#undef CobjHotBoxGetOrigin
}

/* CobjLoop: Collision-object loop: for each active sector near the object, tests its hotbox lists, updates the per-sector active bit and fires enter/exit callbacks, then forces exits from boxes no longer touched. */
int32_t CobjLoop(void *qv)
{
    typedef struct SfClObj { void *box_00; uint8_t b_04; uint8_t b_05; uint8_t b_06; uint8_t b_07; uint8_t b_08; uint8_t pad_09[3]; void (*func_0c)(struct SfClObj *, int32_t, uint8_t *); struct SfClObj *next_10; } SfClObj;
    typedef uint8_t SfClResult;
    typedef struct { uint8_t *data_00; uint8_t pad_04[16]; int32_t w_14; uint8_t pad_18[16]; SfClObj *lists_28[5]; uint32_t lo_3c : 8; uint32_t active_3c : 1; uint32_t hi_3c : 23; } SfClSector;
    typedef struct { uint32_t flags_00; uint8_t pad_04[68]; } SfClBox;
    typedef struct SfClQuery { int16_t sector_00; uint8_t pad_02[2]; int32_t kind_04; uint8_t b_08; uint8_t pad_09[3]; void (*func_0c)(void *, void *, SfClResult *); uint8_t pad_10[136]; void (*func_98)(SfClObj *, void *, SfClResult *); uint8_t *gobj_9c; uint8_t pad_a0[16]; uint8_t *gobj_b0; } SfClQuery;
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
#define BIT_ARRAY_SET(ptr, idx) do { \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    } while (0)
    extern uint8_t *D_8011F6E0;
    extern SfClSector *D_8011F680;
    extern int32_t D_8011F660;
    extern int32_t D_8011F250;
    extern SfClSector gCobjDummySector_Gobj;
    extern SfClSector gCobjDummySector_RotBox;
    extern void EGSDisplayGetSectorRotBoxList(uint8_t *data, uint32_t *count, SfClBox **list);
    extern void D_800A4C60(SfClObj *info, int32_t kind, uint8_t *gobj);
    extern void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, uint8_t all);
    SfClQuery *q = qv;
    SfClResult res;
    uint32_t count;
    SfClBox *list;
    uint8_t *gobj;
    uint8_t *ids;
    uint32_t *hit;
    uint32_t *inside;
    SfClSector *sector;
    SfClObj *obj;
    int32_t i;
    uint32_t j;
    uint8_t rotbox;
    uint8_t done;
    int32_t kind;
    int32_t id;
    int32_t n;
    void (*fn)(SfClObj *, int32_t, uint8_t *);

    auto inline void setBit(uint32_t *bits, int32_t bit);
    inline void setBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        {
            int32_t word = bit >> 5;
            int32_t shift = bit & 0x1f;
            bits[word] |= 1 << shift;
        }
    }

    gobj = q->gobj_b0;
    inside = *(uint32_t **)(*(uint8_t **)(gobj + 32) + 1348);
    hit = *(uint32_t **)(*(uint8_t **)(gobj + 32) + 1344);
    EGSMiscMemset(inside, 0, D_8011F250);
    if (q->sector_00 < 0)
        return 0;
    ids = D_8011F6E0 + (q->sector_00 * 16 + 144);
    for (i = -3; ; i++) {
        switch (i) {
        default:
            if (i == -1) {
                n = q->sector_00;
                if (n < D_8011F660 && n >= 0)
                    sector = &D_8011F680[n];
                else
                    sector = 0;
            } else {
                n = ids[i];
                if (n < D_8011F660)
                    sector = &D_8011F680[n];
                else
                    sector = 0;
            }
            break;
        case -2:
            sector = &gCobjDummySector_RotBox;
            break;
        case -3:
            sector = &gCobjDummySector_Gobj;
            break;
        }
        if (!sector)
            break;
        if (q->func_0c && sector->w_14)
            q->func_0c(&sector->w_14, &q->func_0c, &res);
        else
            res = 1;
        sector->active_3c = res != 0;
        if (!res)
            continue;
        {
        SfClObj info;
        rotbox = 0;
        j = 0;
        kind = q->kind_04;
        info.box_00 = 0;
        info.b_04 = 1;
        info.b_05 = 1;
        info.b_06 = 0;
        info.b_07 = 0;
        info.func_0c = 0;
        info.b_08 = 0;
        info.next_10 = 0;
        if (i >= -1 && (kind == 4 || kind == 0)) {
            rotbox = 1;
            EGSDisplayGetSectorRotBoxList(sector->data_00, &count, &list);
            obj = &info;
        } else {
            obj = sector->lists_28[kind];
        }
        while (obj) {
            done = 0;
            if (rotbox) {
                for (;;) {
                    uint32_t f;
                    if (j >= count) {
                        done = 1;
                        break;
                    }
                    info.box_00 = &list[j];
                    if (kind == 4 && ((f = list[j].flags_00) & 0xFF)) {
                        info.func_0c = D_800A4C60;
                        q->gobj_9c = q->gobj_b0;
                        id = (int32_t)f >> 20;
                        obj->b_08 = BIT_ARRAY_TEST(hit, id);
                        setBit(inside, id);
                        break;
                    }
                    j++;
                }
                if (done)
                    break;
            }
            if (q->func_98) {
                res = 0;
                q->func_98(obj, &q->func_98, &res);
                fn = obj->func_0c;
                if (fn && (res ? !obj->b_08 : obj->b_08 == 1))
                    fn(obj, q->kind_04, q->gobj_9c);
                if (res && q->b_08 == 1)
                    return 1;
            }
            if (rotbox)
                j++;
            else
                obj = obj->next_10;
        }
        }
    }
    SF_SCRATCHPAD_ASM_CALL2(iCobjForceExitFromHotboxesInActiveSectors, gobj, 1);
    return 1;
#undef BIT_ARRAY_TEST
#undef BIT_ARRAY_SET
}

/* iCobjForceExitFromHotboxesInActiveSectors: Walks the active collision sectors and forces the object out of every hotbox it occupies (all hotboxes, or only flagged ones), firing each box's exit callback. */
void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, uint8_t all)
{
    typedef struct { uint8_t *data_00; uint8_t pad_04[56]; uint32_t flags_3c; } SfCfSector;
    typedef struct { uint32_t flags_00; uint8_t pad_04[68]; } SfCfBox;
    typedef struct { uint8_t *gobj_00; uint8_t pad_04[220]; uint8_t **camera_e0; uint8_t pad_e4[1144]; } SfCfPlayer;
    typedef struct { SfCfBox *box_00; uint8_t b_04; uint8_t b_05; uint8_t b_06; uint8_t b_07; uint8_t b_08; uint8_t pad_09[3]; void *func_0c; int32_t w_10; } SfCfInfo;
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern SfCfPlayer D_8012A574[];
    extern uint8_t *D_8011F6E0;
    extern SfCfSector *D_8011F680;
    extern int32_t D_8011F660;
    extern SfCfSector gCobjDummySector_Gobj;
    extern SfCfSector gCobjDummySector_RotBox;
    extern void EGSDisplayGetSectorRotBoxList(uint8_t *data, uint32_t *count, SfCfBox **list);
    extern void D_800A4C60(SfCfInfo *info, int32_t kind, uint8_t *gobj);
    auto inline SfCfSector *getTerr(int32_t n);
    auto inline SfCfSector *getSector(int32_t i, int32_t current, uint8_t *ids);
    auto inline SfCfSector *getTerr(int32_t n)
    {
        if (n < D_8011F660 && n >= 0)
            return &D_8011F680[n];
        return 0;
    }
    auto inline SfCfSector *getSector(int32_t i, int32_t current, uint8_t *ids)
    {
        int32_t n;
        switch (i) {
        default:
            if (i == -1)
                return getTerr(current);
            n = ids[i];
            if (n < D_8011F660)
                return &D_8011F680[n];
            return 0;
        case -2:
            return &gCobjDummySector_RotBox;
        case -3:
            return &gCobjDummySector_Gobj;
        }
    }
    SfCfInfo info;
    SfCfInfo *p;
    uint32_t count;
    uint8_t *ids;
    SfCfBox *list;
    SfCfSector *sector;
    SfCfBox *box;
    uint32_t *hit;
    uint32_t *inside;
    int32_t player;
    int32_t current;
    int32_t i;
    uint32_t j;
    int32_t id;

    player = gobj == D_8012A574[0].gobj_00 ? 0 : gobj == D_8012A574[1].gobj_00 ? 1 : -1;
    current = *(int16_t *)(*D_8012A574[player].camera_e0 + 416);
    if (current < 0)
        return;
    hit = *(uint32_t **)(*(uint8_t **)(gobj + 32) + 1344);
    inside = *(uint32_t **)(*(uint8_t **)(gobj + 32) + 1348);
    info.box_00 = 0;
    info.b_04 = 1;
    info.b_05 = 1;
    info.b_06 = 0;
    info.b_07 = 0;
    info.func_0c = D_800A4C60;
    info.b_08 = 0;
    info.w_10 = 0;
    ids = D_8011F6E0 + 108 + current * 16 + 36;
    for (i = -1; (sector = getSector(i, current, ids)) != 0; i++) {
        if (all && (sector->flags_3c & 0x100))
            continue;
        EGSDisplayGetSectorRotBoxList(sector->data_00, &count, &list);
        p = &info;
        for (j = 0; j < count; j++) {
            box = &list[j];
            if (!(box->flags_00 & 0xFF))
                continue;
            id = (int32_t)box->flags_00 >> 20;
            if (!BIT_ARRAY_TEST(hit, id))
                continue;
            if (all && BIT_ARRAY_TEST(inside, id))
                continue;
            p->box_00 = box;
            p->b_08 = 1;
            D_800A4C60(p, 4, gobj);
        }
    }
#undef BIT_ARRAY_TEST
}

void CobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj)
{
    extern void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, int32_t all);
    iCobjForceExitFromHotboxesInActiveSectors(gobj, 0);
}

void AnimFaceCalculateUnitNormal(uint8_t *face)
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
    OuterProduct0(a, b, n);
    LOSVectorNormal(n, n);
    normal[0] = n[0];
    normal[1] = n[1];
    normal[2] = n[2];
}

/* Adapted from SF1 reconstructed C; all offsets are bounded retail observations. */
uint32_t AddFaceToFaceList(uint8_t *object, uint32_t *node)
{
    uint32_t head;
    node[0] = 0;
    head = *(uint32_t *)(uintptr_t)(*(uint32_t *)(object + 8) + 40);
    node[1] = head;
    *(uint32_t *)(uintptr_t)(*(uint32_t *)(object + 8) + 40) = (uint32_t)(uintptr_t)node;
    head = node[1];
    if (head)
        *(uint32_t *)(uintptr_t)head = (uint32_t)(uintptr_t)node;
    return 1;
}

/* iFaceListCalculateHumanBox (SYPHON.MAP): bounding box of a human game object from the world
 * positions of five skeleton frames (head raised, feet pushed forward). The 5-byte frame list
 * iFaceListHumanBoxBones (sdata 0x8011F1D4) is an authored name. */
void iFaceListCalculateHumanBox(uint8_t *gobj, int32_t *box)
{
    typedef struct SfHumanBoxBones { int8_t frame[5]; } SfHumanBoxBones;
    extern SfHumanBoxBones iFaceListHumanBoxBones;
    SfHumanBoxBones bones = iFaceListHumanBoxBones;
    int32_t pos[3];
    uint8_t *model;
    const SfFrame *relative;
    int32_t i;

    model = *(uint8_t **)(gobj + 8);
    relative = *(const SfFrame **)(model + 12);
    box[0] = box[1] = -32;
    box[4] = box[5] = 32;
    box[2] = -19;
    box[6] = 19;
    for (i = 0; i < 5; i++) {
        EGSFrameGetPosition((*(const SfFrame ***)(model + 24))[bones.frame[i]], relative, (uint32_t *)pos);
        if (bones.frame[i] == 0) {
            pos[1] += 24;
        } else if (bones.frame[i] == 8 || bones.frame[i] == 2) {
            pos[2] += 32;
        }
        if (pos[0] < box[0]) {
            box[0] = pos[0];
        } else if (box[4] < pos[0]) {
            box[4] = pos[0];
        }
        if (pos[1] < box[1]) {
            box[1] = pos[1];
        } else if (box[5] < pos[1]) {
            box[5] = pos[1];
        }
        if (pos[2] < box[2]) {
            box[2] = pos[2];
        } else if (box[6] < pos[2]) {
            box[6] = pos[2];
        }
    }
}

/* iFaceListAddCollisionBox (SF2 retail MAIN 0x8009B180, 3640 bytes; SYPHON.MAP name, prototype 0x80099450). Fresh C from the retail disassembly; no SF1/SF3 matched counterpart (SF3 has the same-size routine unmatched). */

/* iFaceListAddCollisionBox: Adds a collision box for a game object to the object's face list (at most 14 boxes, table at object->[32]->[264] + 3040): takes the model box (Y flipped, min/max Y swapped through the inlined iCollisionSwap) or, for human states 1/2, iFaceListCalculateHumanBox; builds the gobj matrix with the Y row/column negated, its transposed axes, and the eighteen EGSMathFIXMul axis*extent products; then either (simple == 0) the eight corners from corner + i*dx + j*dy + k*dz and the six face normals straight from the axes, or (simple != 0) eight hand-placed corners and AnimFaceCalculateUnitNormal on each face; finally each face gets its gobj index (bits 4..13), bit 14 = set, the mark byte (255 when mirror and ny >= 2896), Y-flipped vertices/normal, and AddFaceToFaceList. KEYS: --expand-div (div-by-zero break of the inlined swap); separate x/y/z vertex-loop counters; corner and box sums written vector-wise; '*= -1' flips (lh); inline merge setter for the gobj index and an inline set/clear helper for bit 14 (address evaluated once). */
typedef struct SfFlSVec { int16_t x, y, z, pad; } SfFlSVec; typedef struct SfFlVec { int32_t x, y, z, pad; } SfFlVec; typedef struct SfFlFace { int32_t w0; uint8_t *mark; SfFlSVec *normalp; int16_t nx, ny, nz; uint16_t flags; int32_t count; SfFlSVec *v[4]; } SfFlFace; typedef struct SfFlBoxFace { uint8_t pad00[8]; SfFlFace face; } SfFlBoxFace; typedef struct SfFlTable { int32_t count; SfFlBoxFace faces[14][3][2]; SfFlSVec verts[14][2][2][2]; } SfFlTable; typedef struct SfFlMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfFlMatrix; static inline void SfFlBitAssign(uint16_t *flags, int32_t index, uint8_t on) { if (on) { uint32_t *bits = (uint32_t *)flags; int32_t bit = index; int32_t word; uint32_t mask; uint32_t tag = (uint32_t)bits & 3; if (tag) { bit += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = bit >> 5; mask = 1 << (bit & 0x1f); bits[word] |= mask; } else { uint32_t *bits = (uint32_t *)flags; int32_t bit = index; int32_t word; uint32_t mask; uint32_t tag = (uint32_t)bits & 3; if (tag) { bit += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = bit >> 5; mask = 1 << (bit & 0x1f); bits[word] &= ~mask; } } static inline void SfFlSetGobjIndex(SfFlFace *face, int32_t index) { face->flags = (face->flags & 0xc00f) | ((index & 1023) << 4); } void iFaceListAddCollisionBox(uint8_t *gobj, uint8_t *object, uint8_t set, uint8_t mirror, uint8_t simple)
{
    /* FORCED: single-use pointer local 'p' in the simple-branch pad loop (the plain 'table->verts[..][x][y][z].pad = 0' strength-reduces the z index and a shared pointer variable shifts the address registers) */
    extern void iFaceListCalculateHumanBox(uint8_t *gobj, SfCollisionBox *box);
    extern void AnimFaceCalculateUnitNormal(SfFlFace *face);
    SfCollisionBox box;
    SfFlMatrix mat;
    SfFlVec ax[3];
    SfFlVec lo[3];
    SfFlVec hi[3];
    SfFlVec origin;
    SfFlVec corner;
    SfFlVec d[3];
    SfFlVec *axes[3];
    SfFlTable *table;
    SfFlMatrix *m;
    SfFlBoxFace *f;
    SfFlSVec *v;
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t x;
    int32_t y;
    int32_t z;

    table = (SfFlTable *)(*(uint8_t **)(*(uint8_t **)(object + 32) + 264) + 3040);
    if (table->count >= 14) {
        return;
    }
    if (gobj[38] != 1 && gobj[38] != 2) {
        box = **(SfCollisionBox **)(*(uint8_t **)(gobj + 8) + 16);
        iCollisionSwap(&box.min[1], &box.max[1], 4);
        box.min[1] = -box.min[1];
        box.max[1] = -box.max[1];
    } else {
        iFaceListCalculateHumanBox(gobj, &box);
    }
    m = *(SfFlMatrix **)(*(uint8_t **)(gobj + 8) + 12);
    mat.m[0][0] = m->m[0][0];
    mat.m[0][1] = -m->m[0][1];
    mat.m[0][2] = m->m[0][2];
    mat.m[1][0] = -m->m[1][0];
    mat.m[1][1] = m->m[1][1];
    mat.m[1][2] = -m->m[1][2];
    mat.m[2][0] = m->m[2][0];
    mat.m[2][1] = -m->m[2][1];
    mat.m[2][2] = m->m[2][2];
    mat.t[0] = m->t[0];
    mat.t[1] = -m->t[1];
    mat.t[2] = m->t[2];
    ax[0].x = mat.m[0][0];
    ax[0].y = mat.m[1][0];
    ax[0].z = mat.m[2][0];
    ax[1].x = mat.m[0][1];
    ax[1].y = mat.m[1][1];
    ax[1].z = mat.m[2][1];
    ax[2].x = mat.m[0][2];
    ax[2].y = mat.m[1][2];
    ax[2].z = mat.m[2][2];
    lo[0].x = EGSMathFIXMul(ax[0].x, box.min[0]);
    lo[0].y = EGSMathFIXMul(ax[0].y, box.min[0]);
    lo[0].z = EGSMathFIXMul(ax[0].z, box.min[0]);
    lo[1].x = EGSMathFIXMul(ax[1].x, box.min[1]);
    lo[1].y = EGSMathFIXMul(ax[1].y, box.min[1]);
    lo[1].z = EGSMathFIXMul(ax[1].z, box.min[1]);
    lo[2].x = EGSMathFIXMul(ax[2].x, box.min[2]);
    lo[2].y = EGSMathFIXMul(ax[2].y, box.min[2]);
    lo[2].z = EGSMathFIXMul(ax[2].z, box.min[2]);
    hi[0].x = EGSMathFIXMul(ax[0].x, box.max[0]);
    hi[0].y = EGSMathFIXMul(ax[0].y, box.max[0]);
    hi[0].z = EGSMathFIXMul(ax[0].z, box.max[0]);
    hi[1].x = EGSMathFIXMul(ax[1].x, box.max[1]);
    hi[1].y = EGSMathFIXMul(ax[1].y, box.max[1]);
    hi[1].z = EGSMathFIXMul(ax[1].z, box.max[1]);
    hi[2].x = EGSMathFIXMul(ax[2].x, box.max[2]);
    hi[2].y = EGSMathFIXMul(ax[2].y, box.max[2]);
    hi[2].z = EGSMathFIXMul(ax[2].z, box.max[2]);
    origin.x = mat.t[0];
    origin.y = mat.t[1];
    origin.z = mat.t[2];
    if (!simple) {
        corner.x = origin.x + lo[0].x;
        corner.y = origin.y + lo[0].y;
        corner.z = origin.z + lo[0].z;
        corner.x += lo[1].x;
        corner.y += lo[1].y;
        corner.z += lo[1].z;
        corner.x += lo[2].x;
        corner.y += lo[2].y;
        corner.z += lo[2].z;
        d[0].x = hi[0].x - lo[0].x;
        d[0].y = hi[0].y - lo[0].y;
        d[0].z = hi[0].z - lo[0].z;
        d[1].x = hi[1].x - lo[1].x;
        d[1].y = hi[1].y - lo[1].y;
        d[1].z = hi[1].z - lo[1].z;
        d[2].x = hi[2].x - lo[2].x;
        d[2].y = hi[2].y - lo[2].y;
        d[2].z = hi[2].z - lo[2].z;
        for (x = 0; x < 2; x++) {
            for (y = 0; y < 2; y++) {
                for (z = 0; z < 2; z++) {
                    v = &table->verts[table->count][x][y][z];
                    v->x = corner.x;
                    v->y = corner.y;
                    v->z = corner.z;
                    if (x == 1) {
                        v->x += d[0].x;
                        v->y += d[0].y;
                        v->z += d[0].z;
                    }
                    if (y == 1) {
                        v->x += d[1].x;
                        v->y += d[1].y;
                        v->z += d[1].z;
                    }
                    if (z == 1) {
                        v->x += d[2].x;
                        v->y += d[2].y;
                        v->z += d[2].z;
                    }
                    v->pad = 0;
                }
            }
        }
        axes[0] = &ax[0];
        axes[1] = &ax[1];
        axes[2] = &ax[2];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                f = &table->faces[table->count][i][j];
                if (j == 0) {
                    f->face.nx = -axes[i]->x;
                    f->face.ny = -axes[i]->y;
                    f->face.nz = -axes[i]->z;
                } else {
                    f->face.nx = axes[i]->x;
                    f->face.ny = axes[i]->y;
                    f->face.nz = axes[i]->z;
                }
            }
        }
    } else {
        {
            SfFlSVec *w = &table->verts[table->count][0][0][0];

            w->x = origin.x + lo[0].x;
            w->y = origin.y + lo[0].y;
            w->z = origin.z + lo[0].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][0][1];

            w->x = origin.x + hi[2].x;
            w->y = origin.y + hi[2].y;
            w->z = origin.z + hi[2].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][1][0];

            w->x = origin.x + lo[0].x;
            w->y = origin.y + lo[0].y;
            w->z = origin.z + lo[0].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][1][1];

            w->x = origin.x + hi[2].x;
            w->y = origin.y + hi[2].y;
            w->z = origin.z + hi[2].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][0][0];

            w->x = origin.x + lo[2].x;
            w->y = origin.y + lo[2].y;
            w->z = origin.z + lo[2].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][0][1];

            w->x = origin.x + hi[0].x;
            w->y = origin.y + hi[0].y;
            w->z = origin.z + hi[0].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][1][0];

            w->x = origin.x + lo[2].x;
            w->y = origin.y + lo[2].y;
            w->z = origin.z + lo[2].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][1][1];

            w->x = origin.x + hi[0].x;
            w->y = origin.y + hi[0].y;
            w->z = origin.z + hi[0].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        for (x = 0; x < 2; x++) {
            for (y = 0; y < 2; y++) {
                for (z = 0; z < 2; z++) {
                    /* FORCED: single-use pointer local (see the note at the top of the body). */
                    SfFlSVec *p = &table->verts[table->count][x][y][z];

                    p->pad = 0;
                }
            }
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                AnimFaceCalculateUnitNormal(&table->faces[table->count][i][j].face);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            SfFlBoxFace *bf = &table->faces[table->count][i][j];

            bf->face.flags = 0;
            SfFlSetGobjIndex(&bf->face, *(int16_t *)(gobj + 2) + 1);
            bf->face.w0 = 0;
            SfFlBitAssign(&bf->face.flags, 14, set);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            SfFlFace *face;

            face = &table->faces[table->count][i][j].face;
            if (mirror && face->ny >= 2896) {
                *face->mark = 255;
            } else {
                *face->mark = 0;
            }
            for (k = 0; k < face->count; k++) {
                face->v[k]->y *= -1;
            }
            face->ny *= -1;
            AddFaceToFaceList(object, (uint32_t *)&table->faces[table->count][i][j]);
        }
    }
    table->count++;
}

int32_t GetFuzzyDistancePoint2Point(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}

void GobjCollideLoop(uint8_t *input)
{
#define I16(p, n) (*(int16_t *)((uint8_t *)(p) + (n)))
#define U16(p, n) (*(uint16_t *)((uint8_t *)(p) + (n)))
#define I32(p, n) (*(int32_t *)((uint8_t *)(p) + (n)))
#define U32(p, n) (*(uint32_t *)((uint8_t *)(p) + (n)))
#define PTR(p, n) (*(uint8_t **)((uint8_t *)(p) + (n)))
#define TEST(state, n)                                                                                       \
    ({                                                                                                       \
        uint32_t *words = (uint32_t *)(state);                                                               \
        int bit = (n);                                                                                       \
        uint32_t tag = (uintptr_t)words & 3;                                                                 \
        int word;                                                                                            \
        uint32_t bits;                                                                                       \
        register uint32_t mask __asm__("$3");                                                                \
        if (tag) {                                                                                           \
            bit += tag << 3;                                                                                 \
            words = (uint32_t *)((uintptr_t)words & ~3u);                                                    \
        }                                                                                                    \
        word = bit >> 5;                                                                                     \
        bit &= 31;                                                                                           \
        bits = words[word];                                                                                  \
        __asm__ volatile("" : : "r"(bits));                                                                  \
        one = 1;                                                                                             \
        mask = one << bit;                                                                                   \
        (bits & mask) != 0;                                                                                  \
    })
#define POINT(out, frame)                                                                                    \
    do {                                                                                                     \
        uint8_t *point_frame = (frame);                                                                      \
        int32_t y, z;                                                                                        \
        (out).x = I32(point_frame, 20);                                                                      \
        y = I32(point_frame, 24);                                                                            \
        (out).y = y;                                                                                         \
        z = I32(point_frame, 28);                                                                            \
        (out).y = -y;                                                                                        \
        (out).z = z;                                                                                         \
    } while (0)
    typedef struct {
        int32_t x, y, z;
        uint32_t spare;
    } ContactPoint;
    typedef union {
        ContactPoint halves[2];
        int32_t bounds[8];
    } ContactBox;
    typedef struct {
        int16_t rotation[10];
        int32_t x, y, z;
    } ContactFrame;
    extern void GsSetProjection(int32_t);
    extern void EGSDisplaySetAlternateViewpoint(ContactFrame *);
    extern void InitBxv(uint8_t *);
    extern void UpdateContact(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);
    extern int32_t ParticleFireGetRadius(int32_t);
    extern uint8_t CollisionHumanSphere2Cylinder(uint8_t *, int32_t, int32_t, uint8_t *);
    extern uint8_t CollisionHumanSphere2Box(uint8_t *, int32_t, int32_t, uint8_t *);
    extern uint8_t *contactList, *specialModel;
    extern uint16_t specialContact;
    extern ContactFrame contactFrame;
    extern int32_t contactMode;
    extern void *contactScratch, *contactModeBase;
    extern uint8_t contactScratchBase[];
    extern int32_t contactRayX, contactRayY, contactRayZ;
    extern int32_t contactDirX, contactDirY, contactDirZ;
    extern uint8_t *contactObjectInfo;
    extern uint8_t contactClassParams[];
    extern unsigned int D_8011F1DC[2];
    extern ContactBox contactReplacementBounds;
    struct {
        ContactPoint origin, position;
        ContactBox saved, replacement;
        uint8_t *owner_model;
    } scratch;
    register uint8_t *object __asm__("$23") = input;
    register uint8_t *node __asm__("$22");
    register uint32_t kind;
    register uint32_t grow;
    uint8_t *model;
    uint8_t *other;
    uint8_t *radius;
    register ContactBox *box;
    register uint32_t flags;
    register uint8_t *physics __asm__("$3");
    register uint8_t *owner __asm__("$9");
    register uint32_t one __asm__("$9");
    register uint8_t *info;
    register uint32_t replace __asm__("$8");
    uint32_t saved_replace;
    uint32_t mode;
    int32_t hit, active;
    uint32_t status;

    __asm__("" : "=r"(object) : "0"(object));
    physics = PTR(object, 12);
    node = contactList;
    owner = PTR(object, 8);
    status = U32(physics, 340);
    scratch.owner_model = owner;
    U32(physics, 340) = status & 0xdfffffffU;
    I32(PTR(PTR(object, 32), 264), 3040) = 0;
    GsSetProjection(50);
    POINT(scratch.origin, PTR(PTR(object, 8), 12));
    physics = PTR(object, 12);
    owner = scratch.owner_model;
    __asm__("" : "=r"(owner), "=r"(physics) : "0"(owner), "1"(physics));
    scratch.origin.x = I16(physics, 264);
    scratch.origin.y = I16(physics, 266);
    scratch.origin.z = I16(physics, 268);
    contactFrame = *(ContactFrame *)PTR(owner, 12);
    contactFrame.y = -17 - scratch.origin.y;
    EGSDisplaySetAlternateViewpoint(&contactFrame);
    {
        register uint8_t *base __asm__("$2") = contactScratchBase;
        int32_t *address = &contactMode;
        __asm__("" : "=r"(address) : "0"(address));
        contactScratch = base;
        *address = 3;
        contactModeBase = (void *)((uintptr_t)address - 8u);
    }
    {
        int32_t dx, dy, dz;
        dx = contactFrame.rotation[2];
        contactRayX = contactFrame.x;
        dy = contactFrame.rotation[5];
        contactRayY = contactFrame.y;
        contactRayZ = contactFrame.z;
        dz = contactFrame.rotation[8];
        __asm__ volatile("" : : "r"(dx));
        contactRayY = -contactRayY;
        contactDirX = dx;
        contactDirY = dy;
        contactDirZ = dz;
        contactDirY = -dy;
    }

    while (node) {
        uint8_t local_flags;
        int32_t *from, *to;
        model = PTR(node, 0);
        owner = scratch.owner_model;
        local_flags = model[11];
        box = (ContactBox *)PTR(model, 16);
        flags = local_flags;
        radius = (uint8_t *)box + 48;
        if (model == owner)
            goto next;
        __asm__("" : "=r"(box) : "0"(box));
        if (!(flags & 6))
            goto next;
        if ((U32(box, 40) & 0x01000000) && (local_flags & 0x40))
            goto next;
        if (I32(radius, 68) == -1)
            InitBxv(PTR(model, 16));
        owner = scratch.owner_model;
        POINT(scratch.origin, PTR(owner, 12));
        {
            uint8_t *frame = PTR(model, 12);
            int32_t y, z;
            from = &scratch.origin.x;
            to = &scratch.position.x;
            scratch.position.x = I32(frame, 20);
            y = I32(frame, 24);
            scratch.position.y = y;
            z = I32(frame, 28);
            scratch.position.y = -y;
            scratch.position.z = z;
        }
        if (GetFuzzyDistancePoint2Point(from, to) > I16(radius, 10) + 344)
            goto next;
        other = (uint8_t *)(uintptr_t)gGobjArray[U16(model, 20) & 1023];
        {
            uintptr_t index;
            uintptr_t table;
            uintptr_t sum;
            index = (uintptr_t)(I16(other, 2) * 76);
            table = (uintptr_t)contactObjectInfo;
            sum = index + table;
            info = (uint8_t *)sum;
        }
        kind = info[42];
        if (flags & 2) {
            mode = other[38];
            {
                register uint32_t swap __asm__("$3") = mode - 1 < 2;
                uint32_t expand = mode == 13;
                __asm__("" : "=r"(swap), "=r"(expand) : "0"(swap), "1"(expand));
                grow = expand;
                replace = swap;
                __asm__("" : "=r"(grow) : "0"(grow));
            }
            if ((uint8_t)grow) {
                box->bounds[4] += 16;
                box->bounds[6] += 16;
                box->bounds[0] -= 16;
                box->bounds[2] -= 16;
            } else if ((uint8_t)replace) {
                uint8_t *form = PTR(contactClassParams, (U16(info, 36) & 63) * 36);
                scratch.replacement.halves[0] = contactReplacementBounds.halves[0];
                scratch.replacement.halves[1] = contactReplacementBounds.halves[1];
                scratch.saved = *box;
                *box = scratch.replacement;
                if (form) {
                    if (TEST(U32(other, 16), 8))
                        box->bounds[6] = I16(PTR(form, 32), 18) + 16;
                }
            }
            active = 0;
            if (TEST(D_8011F1DC, other[38]) || kind == 117)
                active = 1;
            {
                register uint32_t restore __asm__("$17") = (uint8_t)replace;
                __asm__("" : "=r"(restore) : "0"(restore));
                UpdateContact(other, object, flags & 4, active, restore);
                saved_replace = restore;
            }
            if ((uint8_t)grow) {
                box->bounds[4] -= 16;
                box->bounds[6] -= 16;
                box->bounds[0] += 16;
                box->bounds[2] += 16;
            } else if (saved_replace) {
                *box = scratch.saved;
            }
            if ((uint8_t)grow) {
                if (model == specialModel) {
                    register int set __asm__("$9") = 1;
                    specialContact = set;
                } else {
                    register uint8_t set __asm__("$9") = 1;
                    model[22] = set;
                }
            }
        }
        if ((flags & 4) && (!(flags & 2) || kind == 43)) {
            if (kind - 26 < 2 || kind - 28 < 2) {
                int32_t radius = ParticleFireGetRadius(I16(other, 2));
                hit = CollisionHumanSphere2Cylinder(object, 24, radius, other);
            } else {
                hit = CollisionHumanSphere2Box(object, 24, 0, other);
            }
            if ((uint8_t)hit)
                SysPostMessage(24, 1, I16(object, 2), I16(other, 2), 0, 0, 0, 0);
        }
        if (other[38] == 12 && CollisionHumanSphere2Box(object, 48, 64, other))
            U32(PTR(object, 12), 340) |= 0x20000000U;
    next:
        node = PTR(node, 8);
    }
#undef TEST
#undef POINT
#undef PTR
#undef U32
#undef I32
#undef U16
#undef I16
}

void CollisionGetHumanSphereCenter(const uint8_t *gobj, uint32_t height, int32_t *output)
{
    const uint8_t *sphere = (const uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 12);
    int32_t y;
    output[0] = *(const int16_t *)(sphere + 0x108);
    output[1] = *(const int16_t *)(sphere + 0x10a);
    y = *(volatile int32_t *)(output + 1);
    output[2] = *(const int16_t *)(sphere + 0x10c);
    output[1] = y + height;
}

/* CollisionGetBox / CollisionHumanSphere2Cylinder: SYPHON.MAP names (retail 0x8009C7C4 and 0x8009C908, both 324 bytes; Sphere2Cylinder calls CollisionGetHumanSphereCenter, EGSFrameTransformPoint, CollisionGetBox as in SF2). CollisionGetBox copies the model box, flips Y and swaps min/max Y through the engine's inlined generic swap; the cylinder radius falls back to the largest box extent via a max helper. */
void CollisionGetBox(uint8_t *gobj, SfCollisionBox *box)
{
    *box = **(SfCollisionBox **)(*(uint8_t **)(gobj + 8) + 0x10);
    box->min[1] = -box->min[1];
    box->max[1] = -box->max[1];
    iCollisionSwap(&box->min[1], &box->max[1], 4);
}

int32_t CollisionHumanSphere2Cylinder(uint8_t *human, int32_t radius, int32_t cylinder_radius, uint8_t *gobj)
{
    typedef struct SfSphereCenter { int32_t x, y, z, pad; } SfSphereCenter;
    SfSphereCenter center;
    SfCollisionBox box;
    int32_t r;
    int32_t hit = 0;

    CollisionGetHumanSphereCenter(human, radius, &center.x);
    EGSFrameTransformPoint((uint32_t *)&center, 0, *(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), (uint32_t *)&center);
    CollisionGetBox(gobj, &box);
    if (center.y >= box.min[1] - radius && center.y <= box.max[1] + radius) {
        r = cylinder_radius;
        if (r < 0)
            r = iCollisionMax(iCollisionMax(iCollisionMax(-box.min[0], box.max[0]), -box.min[2]), box.max[2]);
        if (center.x * center.x + center.z * center.z <= (r + radius) * (r + radius))
            hit = 1;
    }
    return hit;
}

/* CollisionHumanSphere2Box (SYPHON.MAP; port of SF3 main-b): the human sphere center, in the gobj's frame, against
 * the gobj's box grown by radius + extra. */
uint8_t CollisionHumanSphere2Box(uint8_t *human, int32_t radius, int32_t extra, uint8_t *gobj)
{
    typedef struct SfSphereCenter { int32_t x, y, z, pad; } SfSphereCenter;
    SfSphereCenter center;
    SfCollisionBox box;
    uint8_t inside;

    CollisionGetHumanSphereCenter(human, radius, &center.x);
    EGSFrameTransformPoint((uint32_t *)&center, 0, *(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), (uint32_t *)&center);
    CollisionGetBox(gobj, &box);
    iCollisionIsPointInBox(&center.x, &box, radius + extra, &inside);
    return inside;
}

/* Static duplicate of SYPHON.MAP MATRIX_180_AROUND_Y (header copy compiled into the collision code); suffix authored. */
void MATRIX_180_AROUND_Y_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[1][0];
    m[4] = v[1][1];
    m[7] = v[1][2];
    m[2] = v[2][0];
    m[5] = v[2][1];
    m[8] = v[2][2];
}

/* Static duplicate of SYPHON.MAP RUARM_MATRIX_TRANSFORM_AFTER_GET (header copy compiled into the collision code); suffix authored. */
void RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* Static duplicate of SYPHON.MAP RUARM_MATRIX_TRANSFORM_BEFORE_SET (header copy compiled into the collision code); suffix authored. */
void RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}

/* Static duplicate of SYPHON.MAP LUARM_MATRIX_TRANSFORM_AFTER_GET (header copy compiled into the collision code); suffix authored. */
void LUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* Static duplicate of SYPHON.MAP LUARM_MATRIX_TRANSFORM_BEFORE_SET (header copy compiled into the collision code); suffix authored. */
void LUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}
