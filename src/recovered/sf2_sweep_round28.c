#include "sf/recovered.h"

/* Bulk sweep round 28: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* SysPlaySong: Plays a sound of the given type: type 3 plays directly; otherwise throttles repeats per type/song range, computes volume and pan, and registers looping sounds with their source and position for later updates. */
int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t *position)
{
    typedef struct { int8_t type; int8_t min; int8_t max; int8_t pad; uint32_t last; uint32_t interval; } SfSongThrottle;
    typedef struct { int32_t type; int32_t song; int32_t source; int32_t pos[4]; } SfLoopSong;
    typedef struct { int32_t v[4]; } SfPos16;
    extern uint16_t gSysInfo[];
    extern int32_t mSndBankList[];
    extern SfSongThrottle D_80134E2C[];
    extern SfLoopSong mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern int32_t snd_PlaySoundVolPan(int32_t bank, int32_t id, int16_t vol, int16_t pan);
    extern int32_t snd_IsSoundALooper(int32_t bank, int32_t song);
    extern void iSndCalcVolPan(int32_t type, int32_t song, int32_t source, int32_t *position, int16_t *vol, int16_t *pan);
    int16_t handle;
    uint32_t now;
    SfSongThrottle *e;
    int16_t vol;
    int16_t pan;
    int32_t i;

    if (type == 3) {
        if ((uint16_t)(gSysInfo[0] - 21) >= 2)
            snd_PlaySoundVolPan(mSndBankList[3], song, -2, -2);
        return -1;
    }
    i = 0;
    now = gSystemTick[0];
    for (; i < 5; i++) {
        e = &D_80134E2C[i];
        if (e->type == type && song >= e->min && song <= e->max) {
            if (now - e->last <= e->interval)
                return -1;
            D_80134E2C[i].last = now;
            break;
        }
    }
    iSndCalcVolPan(type, song, source, position, &vol, &pan);
    if (vol == 0 && !snd_IsSoundALooper(mSndBankList[type], song))
        return -1;
    handle = snd_PlaySoundVolPan(mSndBankList[type], song, vol, pan);
    if ((int16_t)handle == -1)
        handle = song;
    if ((source != 0 || position != 0) && snd_IsSoundALooper(mSndBankList[type], (int16_t)handle)) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].type == -1) {
                mLoopSongUpdateList[i].type = type;
                mLoopSongUpdateList[i].song = (int16_t)handle;
                mLoopSongUpdateList[i].source = source;
                if (position != 0) {
                    *(SfPos16 *)mLoopSongUpdateList[i].pos = *(SfPos16 *)position;
                    mLoopSongUpdateList[i].pos[3] = 1;
                }
                mLoopSongUpdateCounter++;
                break;
            }
        }
    }
    return handle;
}

/* SpriteRecenterMulti: Recenters a multi-sprite: averages the member sprite positions and shifts every member so the group is centred on the multi-sprite origin. */
void SpriteRecenterMulti(void *arg)
{
    typedef struct { uint8_t pad[4]; int16_t x; int16_t y; uint8_t pad8[36]; } SfMultiRecord44;
    typedef struct { int16_t x; int16_t y; int32_t count; SfMultiRecord44 *sprites; } SfSpriteMulti;
    typedef struct { int32_t x; int32_t y; } SfMultiXY;
    auto inline void getXY(SfMultiRecord44 *s, int32_t *px, int32_t *py) { *px = s->x; *py = s->y; }
    SfSpriteMulti *multi = arg;
    SfMultiXY position;
    int32_t sx, sy;
    int32_t i;

    if (multi->count > 0) {
        sx = 0;
        sy = 0;
        for (i = 0; i < multi->count; i++) {
            getXY(&multi->sprites[i], &position.x, &position.y);
            sx += position.x;
            sy += position.y;
        }
        multi->x = sx / multi->count;
        multi->y = sy / multi->count;
    }
}

/* iJoystickModifyVirtualStickDestination: Adjusts the virtual-stick destination from the linked trigger and link records, testing and setting their bit-array flags. */
void iJoystickModifyVirtualStickDestination(uint8_t *obj)
{
    typedef struct { int32_t a; int32_t b; } SfVsdPair;
    typedef struct { int32_t a; int32_t b; int32_t pad[4]; int32_t idx; } SfVsdRec;
    typedef struct { int32_t id; int32_t bit; int32_t val; } SfVsdLink;
    typedef struct { int32_t pad[2]; int32_t bit; } SfVsdTrig;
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
#define BIT_ARRAY_SET(ptr, idx) ({ \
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
    })
    uint8_t *vs = *(uint8_t **)(*(uint8_t **)(obj + 32) + 220);
    SfVsdRec *rec = *(SfVsdRec **)(vs + 96);
    SfVsdPair *dst;
    SfVsdLink *link;
    uint32_t mask;
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t id;
    int32_t bit;
    int32_t trig;
    SfVsdPair *base;

    auto inline int32_t bitTest(void *ptr, int32_t index);
    auto inline int32_t bitTest(void *ptr, int32_t index)
    {
        uint32_t *bits = ptr;
        int32_t word;
        uint32_t mask;
        if ((uint32_t)bits & 3) {
            index += ((uint32_t)bits & 3) << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    auto inline void fix(int32_t *f, int32_t *v);
    auto inline void fix(int32_t *f, int32_t *v)
    {
        if (!BIT_ARRAY_TEST(f, 7))
            *f = *v;
    }

    base = (SfVsdPair *)(*(uint8_t **)(vs + 460) + (*(int32_t *)(vs + 580) << 5));
    for (i = 0; i < 4; i++, rec++) {
        dst = base + rec->idx;
        fix(&rec->a, &dst->a);
        fix(&rec->b, &dst->b);
    }
    trig = *(int32_t *)(vs + 472);
    mask = 0;
    *(int32_t *)(vs + 584) = *(int32_t *)(vs + 588);
    for (j = 0; j < 19; j++) {
        if (bitTest(vs + 476, j))
            BIT_ARRAY_SET(&mask, (*(SfVsdTrig **)(vs + 468))[trig].bit);
    }
    link = *(SfVsdLink **)(vs + 464);
    k = 0;
    id = link[0].id;
    while (id != *(int32_t *)(vs + 580) && id != -1) {
        k++;
        id = link[k].id;
    }
    if (id != *(int32_t *)(vs + 580))
        return;
    bit = link[k].bit;
    while (!BIT_ARRAY_TEST(&mask, bit) && bit != -1) {
        if (id != *(int32_t *)(vs + 580))
            return;
        k++;
        id = link[k].id;
        bit = link[k].bit;
    }
    if (id == *(int32_t *)(vs + 580))
        *(int32_t *)(vs + 588) = link[k].val;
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

/* iMovementGobjUpdateCASBeforeDisplay: CAS pre-display update: for the player, aims the CAS vector at the grab edge; turns the object, runs its sub-update, maintains CAS flag bits 0x8/0x20 and requests a shadow draw. */
extern uint8_t *D_8012A574; extern uint8_t *D_8012AAD0; extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj); extern void iMovementGobjTurn(uint8_t *gobj); extern void D_8006B414(uint8_t *gobj); extern void ShadowRequestDraw(uint8_t *gobj); void iMovementGobjUpdateCASBeforeDisplay(uint8_t *gobj, uint8_t *other)
{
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
    uint8_t *cas = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
    uint8_t isPlayer;
    uint8_t *st;
    int32_t *edge;
    uint32_t flags;
    int32_t unused[18];

    isPlayer = gobj == D_8012A574 ? 1 : gobj == D_8012AAD0;
    if (gobj[0x26] != 1 && gobj[0x26] != 2)
        return;
    if (isPlayer) {
        st = *(uint8_t **)(gobj + 0x10);
        if ((BIT_TEST(st, 12) || st[0xC] == 4) && BIT_TEST(st, 1) && gobj && *(uint8_t **)(gobj + 0xC) &&
            *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) && (BIT_TEST(st, 12) || st[0xC] == 4)) {
            edge = EdgeGobjGetUpdatedGrabEdge(gobj);
            *(int32_t *)(cas + 0x18) = -edge[8];
            *(int32_t *)(cas + 0x1C) = -edge[9];
            *(int32_t *)(cas + 0x20) = -edge[10];
        }
    }
    iMovementGobjTurn(gobj);
    D_8006B414(gobj);
    if (BIT_TEST(*(uint8_t **)(gobj + 0x10), 12)) {
        if (!(*(uint32_t *)(cas + 0x40) & 8))
            *(uint32_t *)(cas + 0x40) |= 8;
    } else if (*(uint32_t *)(cas + 0x40) & 8) {
        if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2) ||
            (*(uint8_t **)(other + 0x160) && **(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) == 1))
            *(uint32_t *)(cas + 0x40) &= ~8;
    }
    flags = *(uint32_t *)(cas + 0x40);
    if (flags & 0x20) if (!(flags & 0x10)) {
        if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2) || (*(uint8_t **)(gobj + 0x10))[0xC] == 8)
            *(uint32_t *)(cas + 0x40) = flags & ~0x20;
    }
    if (!gMultiPlayerFlag && (isPlayer || !(*(uint32_t *)(cas + 0x40) & 8)) && (*(uint32_t *)(cas + 0x40) & 2))
        ShadowRequestDraw(gobj);
#undef BIT_TEST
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
