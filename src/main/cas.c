#include "sf/recovered.h"

void SYSCasInit(void)
{
    extern int mCASRtBuf[];
    extern int mCASGobjList;
    extern short mCASDelayGobjID;
    extern int mCASDelayTime;
    extern int mCASDelayStartTime;
    mCASRtBuf[1] = 0;
    mCASGobjList = 0;
    mCASDelayGobjID = -1;
    mCASDelayTime = 0;
    mCASDelayStartTime = 0;
}

void BFClear(unsigned int *field, unsigned int *mask, int bits)
{
    unsigned int offset = (bits >> 5) * 4;
    unsigned int *p = (unsigned int *)(offset + (unsigned int)field);
    unsigned int *q = (unsigned int *)(offset + (unsigned int)mask);
    unsigned int *stop = field - 1;
    do {
        if (mask == 0)
            *p = 0;
        else
            *p &= ~*q;
        p--;
        q--;
    } while (p != stop);
}

void BFSet(uint32_t *dst, const uint32_t *src, int32_t bits)
{
    int32_t index = bits >> 5;
    int32_t end = -1;
    do {
        dst[index] |= src[index];
        --index;
    } while (index != end);
}

uint32_t BFCompEQ(const uint32_t *data, const uint32_t *mask, int32_t bits)
{
    int32_t index = bits >> 5;
    int32_t current = index;
    uint32_t count = 0;
    int32_t end = -1;
    do {
        if ((data[current] & mask[current]) == mask[current])
            ++count;
        --current;
    } while (current != end);
    return count == (uint32_t)(index + 1);
}

uint8_t BFCompNZ(const uint32_t *data, const uint32_t *mask, int32_t bits)
{
    int32_t current = bits >> 5;
    uint32_t count = 0;
    int32_t end = -1;
    do {
        if (data[current] & mask[current])
            ++count;
        --current;
    } while (current != end);
    return count;
}

/* sf_func_80041DE4: CAS animation request. Clears the request bits on the object's display
 * handle, runs the matching entry of the animation's callback sequence (selecting the follow-on key
 * when the request is a 0x04000000-class key), then records the request in the first matching
 * channel slot (state 1 -> 2) and, for 0x80000000 requests, queues it and raises CAS action 0x5B. */
void sf_func_80041DE4(int32_t unused, uint32_t flags, int32_t *req)
{
    typedef struct {
        int32_t key;
        void (*fn)(int32_t, int32_t, int32_t);
    } SeqEntry;
    typedef struct {
        int32_t id;
        int32_t pad_04;
        uint8_t a;
        uint8_t b;
        int32_t c;
        int32_t d;
    } QEntry;
    typedef struct {
        int32_t pad_00;
        int32_t ids[3];
        int32_t state[3];
        int32_t x1c[3];
        struct { uint8_t a; uint8_t b; } pair[3];
        int32_t x30[3];
        uint8_t pad_3c[0x28];
        int16_t count;
        int16_t pad_66;
        QEntry q[1];
    } Base;
    extern int16_t *D_8012C440[];
    extern SeqEntry *D_80113230[];
    extern void iCASUpdateAnimData(uint8_t *, int32_t, int32_t);
    extern int8_t *CASGetAnimSequence(int32_t, int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    int32_t found;
    uint8_t *obj;
    uint8_t *ha;
    Base *base;
    int16_t *entry;
    SeqEntry *seq;
    int32_t i;
    int32_t j;
    int32_t sel;
    uint8_t done;
    int8_t *anim;

    obj = (uint8_t *)gGobjArray[req[0]];
    ha = EGSDisplayGetHA(*(uint8_t **)(obj + 8), req[1]);
    *(uint32_t *)(ha + 0x20) &= ~flags;
    found = -1;
    entry = D_8012C440[req[1]];
    base = (Base *)(*(int32_t *)(*(uint8_t **)(obj + 0x10) + 0x10) + 8);
    if (entry[1] != -1) {
        seq = D_80113230[entry[1]];
    } else {
        seq = 0;
    }
    if (entry != 0) {
        if (flags == 0x80000000) {
            iCASUpdateAnimData(obj, req[1], -1);
        }
        if (seq != 0) {
            i = 0;
            sel = -1;
            done = 0;
            for (; seq[i].key != -1; i++) {
                if ((flags & 0xFFFF0000) == 0x04000000 && (flags & 0xFF) == seq[i].key) {
                    done = 1;
                    if (seq[i + 1].key != -1) {
                        sel = i + 1;
                    } else {
                        int8_t *a = CASGetAnimSequence(req[4], ((uint8_t *)req)[9], req[3]);
                        if ((*(int32_t *)(ha + 0x28) == 0x8000 && a[9] == -1) ||
                            (*(int32_t *)(ha + 0x28) == 0x4000 && a[10] == -1) ||
                            a[11] == -1) {
                            sel = 0;
                        }
                    }
                    if (sel != -1) {
                        *(uint32_t *)(ha + 0x20) = ((*(uint32_t *)(ha + 0x20) & ~0xFF) | 0x04000000) | seq[sel].key;
                    }
                } else if ((flags & 0xFFFF0000) == 0x80000000 && seq[i].key == -1) {
                    done = 1;
                }
                if (done) {
                    seq[i].fn(*(int16_t *)(obj + 2), *(int16_t *)req[4], i);
                    break;
                }
            }
        }
    }
    for (j = 0; j < 3; j++) {
        int32_t v = base->ids[j];
        if (v != 0xFF && v == req[1]) {
            found = j;
            break;
        }
    }
    if (found != -1 && base->state[found] == 1 && flags == 0x80000000) {
        base->state[found] = 2;
        base->x1c[found] = *(int16_t *)req[4];
        base->pair[found].a = ((uint8_t *)req)[8];
        base->pair[found].b = ((uint8_t *)req)[9];
        base->x30[found] = req[3];
        CASRequestAction(*(int16_t *)(obj + 2), 0x5B);
    }
    if (flags == 0x80000000) {
        anim = CASGetAnimSequence(req[4], ((uint8_t *)req)[9], req[3]);
        if (((uint8_t *)anim)[15] != 0) {
            CASRequestAction(*(int16_t *)(obj + 2), ((uint8_t *)anim)[15]);
        }
        if (*(int16_t *)(anim + 0x10) != -1 || ((uint8_t *)anim)[0x12] != 0) {
            uint8_t *e = (uint8_t *)base + base->count * 20;
            *(int32_t *)(e + 0x68) = req[0];
            e[0x70] = ((uint8_t *)req)[8];
            e[0x71] = ((uint8_t *)req)[9];
            *(int32_t *)(e + 0x74) = req[3];
            *(int32_t *)(e + 0x78) = req[4];
            base->count++;
            CASRequestAction(*(int16_t *)(obj + 2), 0x5B);
        }
    }
}

short *CASGetAnimSequence(short *object, int action, int variant)
{
    struct sequence { short action; short variant; char pad[16]; };
    extern struct sequence *gCASAnimSeqList[];
    short id = object[1];
    short count;
    int i;
    if (id == -1)
        return 0;
    count = ((unsigned char *)object)[9];
    for (i = 0; i < count; i++) {
        struct sequence *sequence = &gCASAnimSeqList[id][i];
        if (sequence->action < 0 || sequence->action == 0)
            return (short *)sequence;
        if (sequence->action == action) {
            if (sequence->variant == 0 || sequence->variant == variant)
                return (short *)sequence;
        }
    }
    return 0;
}

/* iCASIsAnimValid: January SYPHON.MAP name. Retail keeps the map order and sizes CASGetAnimSequence (148 bytes),
 * iCASIsAnimValid (172) and iCASIsActionValid. Rejects a request while the current sequence entry is kind 2, or when
 * both mask bytes of the requested anim sequence intersect the gobj CAS action bits. Same shape as SF3 iCASIsAnimValid. */
int32_t iCASIsAnimValid(uint8_t *gobj, uint8_t *act, uint8_t *req, int32_t mode)
{
    extern uint8_t *CASGetAnimSequence_u(uint8_t *act, uint8_t anim, int32_t mode) __asm__("CASGetAnimSequence");
    int32_t *list = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);
    uint8_t *seq;

    if (list[0] != -1 && list[list[0] + 4] == 2)
        return 0;
    seq = CASGetAnimSequence_u(act, req[1], mode);
    if (seq != 0) {
        if (*(int32_t *)(*(uint8_t **)(gobj + 16) + 8) & seq[4]) {
            if (*(int32_t *)(*(uint8_t **)(gobj + 16) + 8) & seq[5])
                return 0;
        }
    }
    return 1;
}

int iCASIsActionValid(uint8_t *cas, uint8_t *action, unsigned char *index)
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

    uint8_t *cur = *(uint8_t **)(*(uint8_t **)(cas + 16) + 16);
    int *list = (int *)(cur + 8);

    if (list[0] != -1 && list[list[0] + 4] == 2)
        return 1;
    if (*(int *)(action + 12) && !BIT_ARRAY_TEST(action + 12, *index))
        return 0;
    if ((unsigned char)BFCompEQ(*(const uint32_t **)(cas + 16), (const uint32_t *)(action + 16), 43) && !(unsigned char)BFCompNZ(*(const uint32_t **)(cas + 16), (const uint32_t *)(action + 24), 43))
        return 1;
    return 0;
}

void sf_func_80042484(uint8_t *gobj, uint8_t *cas, uint8_t *anim, int32_t arg3) {
    extern uint8_t *CASGetAnimSequence(uint8_t *, int32_t, int32_t);
    extern void BFClear(uint8_t *, uint8_t *, int32_t);
    extern uint8_t *gCASAnimDataList[];
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
#define BFC(ptr, idx) ({ \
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
        bits_[word_] &= ~mask_; \
    })
    int32_t *q;
    uint8_t *seq;
    uint8_t *e;
    uint8_t found;

    q = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x10) + 0x10) + 8);
    found = 0;
    if (q[0] != -1 && q[q[0] + 4] == 2) {
        seq = CASGetAnimSequence(cas, anim[1], arg3);
        if (seq != 0) {
            if (seq[6] != 0xFF && (e = gCASAnimDataList[seq[6]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 0x10), (uint32_t *)(e + 8), 0x2B);
                found = 1;
                BFClear(*(uint8_t **)(gobj + 0x10), e + 0x10, 0x2B);
            }
            if (seq[7] != 0xFF && (e = gCASAnimDataList[seq[7]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 0x10), (uint32_t *)(e + 8), 0x2B);
                found = 1;
                BFClear(*(uint8_t **)(gobj + 0x10), e + 0x10, 0x2B);
            }
            if (seq[8] != 0xFF && (e = gCASAnimDataList[seq[8]]) != 0) {
                BFSet(*(uint32_t **)(gobj + 0x10), (uint32_t *)(e + 8), 0x2B);
                found = 1;
                BFClear(*(uint8_t **)(gobj + 0x10), e + 0x10, 0x2B);
            }
        }
    }
    if (!found) {
        BFSet(*(uint32_t **)(gobj + 0x10), (uint32_t *)(cas + 0x20), 0x2B);
        BFClear(*(uint8_t **)(gobj + 0x10), cas + 0x28, 0x2B);
    }
    if (anim[0] == 1) {
        uint8_t *bits = *(uint8_t **)(gobj + 0x10);
        if (BFT(bits, 20) && !BFT(bits, 38)) {
            BFC(bits, 20);
        }
    }
}

void iCASUpdateAnimData(uint8_t *cas, int old, int new)
{
    extern uint8_t *gCASAnimDataList[];
    extern void BFClear(uint32_t *, const uint32_t *, int32_t);
    if (old != -1) {
        *(uint32_t *)(*(uint8_t **)(cas + 16) + 8) &= ~*(uint32_t *)(gCASAnimDataList[old] + 28);
        BFClear(*(uint32_t **)(cas + 16), (uint32_t *)(gCASAnimDataList[old] + 16), 43);
    }
    if (new != -1) {
        *(uint32_t *)(*(uint8_t **)(cas + 16) + 8) |= *(uint32_t *)(gCASAnimDataList[new] + 24);
        BFSet(*(uint32_t **)(cas + 16), (uint32_t *)(gCASAnimDataList[new] + 8), 43);
    }
}

/* iCASGetAnimSeqState: SYPHON.MAP name (ported from the SF3 main-a match) (332 bytes in both games). Picks the state of a CAS animation
 * sequence for a gobj: scans the sequence's entries (20 bytes each, gCASAnimSeqList[seq +2], count seq +9) whose
 * state bit (+2) is set in the gobj's state bits (+16), whose priority (+12) is not above the best so far, whose
 * owner (+0, >0) matches cas[1], and which are not the empty template; returns the best entry's state (0 if none). */
int32_t iCASGetAnimSeqState(uint8_t *gobj, uint8_t *seq, uint8_t *cas)
{
    auto inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
    
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    extern uint8_t *gCASAnimSeqList[];
    uint32_t best = 255;
    int32_t state = -1;
    int32_t i;
    uint8_t *e;
    int32_t n = seq[9];

    for (i = 0; i < n; i++) {
        e = gCASAnimSeqList[*(int16_t *)(seq + 2)] + i * 20;
        if (!iBitArrayTestBits(*(uint32_t **)(gobj + 16), *(int16_t *)(e + 2)))
            continue;
        if (e[12] > best)
            continue;
        if (*(int16_t *)e >= 0 && *(int16_t *)e != 0 && *(int16_t *)e != cas[1])
            continue;
        if (*(uint16_t *)(e + 6) == 0xFFFF && e[8] == 255 && e[13] == 0 && *(uint16_t *)(e + 14) == 0
            && *(int16_t *)(e + 16) == -1 && e[18] == 0)
            continue;
        best = e[12];
        state = *(int16_t *)(e + 2);
    }
    return state != -1 ? state : 0;
}

/* CASInit: SYPHON.MAP name (port of SF3's match). Allocates an object's CAS state (20 bytes) and CAS data (172 bytes,
 * numAnims animation slots, three blend channels at weight 255), clears the state bits and allocates the shared CAS
 * runtime buffer (mCASRtBuf) on first use. */
void CASInit(int id, SfAddress a1, SfAddress a2, int numAnims)
{
    typedef struct {
        uint8_t state;
        uint8_t numAnims;
        uint8_t pad2[2];
        SfAddress anims;
        int32_t current;
        int32_t weight[3];
        int32_t time[3];
        uint8_t pad36[72];
        int16_t flags108;
        uint8_t pad110[62];
    } CASData;
    typedef struct {
        uint8_t bits[12];
        uint8_t active;
        uint8_t visible;
        uint8_t pad14[2];
        CASData *data;
    } CASState;
    typedef struct {
        uint8_t count;
        uint8_t size;
        uint8_t pad[2];
        SfAddress buffer;
    } CASRtBuf;
    extern CASRtBuf mCASRtBuf_l[] __asm__("mCASRtBuf");
    extern void BFClear(void *bits, int first, int count);
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    uint8_t *gobj = gGobjArray_l[0][id];
    CASState *cas = (CASState *)EGSMemMalloc(20);
    CASData *data = (CASData *)EGSMemMalloc(172);
    SfAddress *buffer;
    int i;

    data->anims = EGSMemMalloc(numAnims * 4);
    data->state = 0;
    data->numAnims = numAnims;
    data->current = -1;
    data->flags108 = 0;
    for (i = 0; i < 3; i++) {
        data->weight[i] = 255;
        data->time[i] = 0;
    }
    cas->active = 1;
    cas->visible = 1;
    cas->data = data;
    *(CASState **)(gobj + 16) = cas;
    BFClear(cas, 0, 43);
    *(int32_t *)(*(uint8_t **)(gobj + 16) + 8) = 0;
    {
        extern SfAddress mCASRtBuf_buffer[] __asm__("mCASRtBuf+4");
        buffer = mCASRtBuf_buffer;
    }
    if (*buffer == 0) {
        mCASRtBuf_l[0].count = 0;
        mCASRtBuf_l[0].size = 20;
        *buffer = EGSMemMalloc(172);
    }
}

void CASReset(int id)
{
    extern void BFClear(int *, int, int);
    SfAddress gobj = gGobjArray[id];
    char *cas = *(char **)(gobj + 0x10);
    int *track = *(int **)(cas + 0x10);
    int i;
    track[2] = -1;
    *(short *)((char *)track + 0x6c) = 0;
    for (i = 0; i < 3; i++) {
        track[i + 3] = 255;
        track[i + 6] = 0;
    }
    cas[12] = 1;
    cas[13] = 2;
    BFClear(*(int **)(gobj + 0x10), 0, 43);
    *(int *)(*(char **)(gobj + 0x10) + 8) = 0;
}

/* SYPHON.MAP CASGetHipMotion: returns the hip-motion entry for a gobj's
 * current animation, lazily building the procedural fallback table when the
 * animation is the hip-motion source itself. */
uint8_t *CASGetHipMotion(int32_t index)
{
    extern uint8_t **sf_gobjs[] __asm__("gGobjArray");
    extern uint8_t D_8011F0EC;
    extern uint8_t D_8012C110[];
    extern int8_t sf_hip_rows[][4] __asm__("D_8012C110+4");
    uint8_t *gobj;
    uint8_t *ha;
    int32_t motion;
    uint8_t *hip;
    uint8_t *anim;
    uint8_t *display;
    int32_t i;
    int32_t angle;

    gobj = sf_gobjs[0][index];
    ha = (uint8_t *)EGSDisplayGetHAWithType(*(uint8_t **)(gobj + 8), 0x4000);
    if (ha == 0) {
        ha = (uint8_t *)EGSDisplayGetHAWithType(*(uint8_t **)(gobj + 8), 0);
        if (ha == 0) {
            return 0;
        }
    }
    motion = *(int32_t *)(ha + 0x14);
    hip = EGSDisplayHAGetHipMotionArray(ha);
    if (hip != 0) {
        display = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x10);
        if (*(int32_t *)(display + 0x28) & 0x02000000) {
            anim = *(uint8_t **)(display + 0x2C);
        } else {
            anim = *(uint8_t **)(*(uint8_t **)(display + 0x2C) + 0x188);
        }
        if (anim[0] == 0xEA) {
            anim += anim[1] + (anim[2] << 8);
        }
        if (*(uint8_t **)(ha + 0xC) == anim) {
            if (D_8011F0EC != 0) {
                for (i = 0; i < 14; i++) {
                    sf_hip_rows[i][0] = 0;
                    angle = ((i + 1) << 12) / 7;
                    sf_hip_rows[i][1] = 99 - rcos(angle) * 3 / 4096;
                    sf_hip_rows[i][2] = 24 - rcos(angle) / 1024;
                }
                D_8011F0EC = 0;
            }
            return D_8012C110 + motion * 4;
        }
        if (motion == 1 && *(int32_t *)(ha + 0x2C) == 0) {
            return hip + 4;
        }
        return hip + (motion * 4 - 4);
    }
    return 0;
}

uint32_t iCASRequest(uint8_t *queue, uint32_t request)
{
    uint32_t current = queue[0];
    uint32_t slot = (uint8_t)current;
    if (slot < queue[1]) {
        uint32_t next = current + 1;
        uint32_t base = *(uint32_t *)(queue + 4);
        queue[0] = (uint8_t)next;
        *(uint32_t *)(uintptr_t)(base + slot * 4) = request;
    }
    return 1;
}

void CASRequestAction(int id, int action)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern unsigned int mCASDelayTime;
    extern short mCASDelayGobjID;
    extern unsigned int mCASDelayStartTime;
    extern SfAddress mCASGobjList;
    uint8_t *gobj = (uint8_t *)(*gGobjArrayFar)[id];
    uint8_t *req = *(uint8_t **)(*(uint8_t **)(gobj + 16) + 16);
    if (!action)
        return;
    if (mCASDelayTime && mCASDelayGobjID == *(short *)(gobj + 2)) {
        if (mCASDelayTime < gSystemTick[0] - mCASDelayStartTime) {
            mCASDelayTime = 0;
            mCASDelayStartTime = 0;
        }
        return;
    }
    if ((unsigned char)iCASRequest(req, action)) {
        if (!EGSListFind(&mCASGobjList, 0, (SfAddress)gobj))
            EGSListAdd(&mCASGobjList, (SfAddress)gobj);
    }
}

/* Based on SF1 sub_80029048 (3def13d, demo_map_matches.c).
 * SF2 looks up animation event data by action and supports both players. */
void iCASApplyAction_80042DC8(void *rtArg, void *set, uint8_t *req, int32_t sub)
{
    typedef struct { uint8_t pad00[4]; uint8_t needFlags2; uint8_t blockFlags2; uint8_t actions[3]; int8_t frames[3]; uint8_t pad0C; uint8_t active; uint8_t mode; uint8_t nextAction; int16_t onStart; uint8_t startMsg; } SfCsSeq;
    typedef struct { int32_t id; int32_t action; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; void *set; } SfCsEvt;
    typedef struct { int32_t id; uint8_t pad04[4]; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; void *set; } SfCsDef;
    typedef struct { int32_t current; int32_t action[3]; int32_t state[3]; uint8_t pad1C[32]; SfCsEvt events[2]; int16_t numDeferred; uint8_t pad66[2]; SfCsDef deferred[1]; } SfCsSlots;
    typedef struct { uint8_t pad00[8]; SfCsSlots slots; } SfCsQueue;
    typedef struct { int16_t pad00, events; uint32_t doneEvent; } SfCsAction;
    typedef struct { uint8_t pad00[8]; uint32_t flags2; uint8_t active; uint8_t mode; uint8_t pad0A[2]; SfCsQueue *queue; } SfCsCas;
    typedef struct { uint8_t pad00[4]; int16_t anim; uint8_t pad06[22]; void *handler; uint32_t eventMask; void *handlerArg; uint8_t pad28[4]; int32_t frame; } SfCsHa;
    typedef struct { void *first; uint8_t pad04[4]; uint8_t flags; uint8_t pad09[3]; void *frame; } SfCsAnim;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfCsAnim *anim; uint8_t pad0C[4]; SfCsCas *cas; } SfCsRt;
    extern SfCsRt *sfCsPlayer __asm__("gPlayerInfo");
    extern SfCsRt *sfCsPlayer2 __asm__("sf_gPlayer2Info");
    extern SfCsAction *sfCsData[] __asm__("gCASAnimDataList");
    extern uint8_t *sfCsEventList[] __asm__("D_80113230");
    extern SfCsSeq *sfCsSequence(void *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    extern void sfCsRequest(int32_t, int32_t) __asm__("CASRequestAction");
    extern uint8_t sfCsPrepare(SfCsRt *, void *, uint8_t *, int32_t) __asm__("iCASIsAnimValid");
    extern void sfCsEvents(SfCsRt *, int32_t, int32_t) __asm__("iCASUpdateAnimData");
    extern SfCsHa *sfCsGetHa(SfCsAnim *, int32_t) __asm__("EGSDisplayGetHAWithType");
    extern void sfCsHaStop(SfCsAnim *, int32_t) __asm__("EGSDisplayHAStop");
    extern void sfCsHaStart(SfCsAnim *, int32_t, int32_t, int32_t, int32_t) __asm__("EGSDisplayHAStart3");
    extern void sfCsAnimate(SfCsAnim *) __asm__("EGSDisplayAnimateHMD");
    extern void sfCsHierarchy(void *) __asm__("EGSFrameUpdateHierarchy");
    extern void sfCsCallback(void) __asm__("sf_func_80041DE4");
#define rt ((SfCsRt *)rtArg)
    uint8_t r[2];
    int16_t idx;
    int16_t lower;
    SfCsAction *table;
    uint8_t keep;
    uint8_t started;
    SfCsQueue *queue;
    SfCsSlots *t;
    SfCsSeq *seq;
    SfCsHa *ha;
    int32_t layer;
    uint32_t mask;
    int16_t action;
    int32_t frame;
    int16_t upper;
    int32_t i;

    idx = 0;
    lower = 0xFF;
    queue = rt->cas->queue;
    frame = 0;
    r[0] = req[0];
    action = 0xFF;
    r[1] = req[1];
    upper = 0xFF;
    keep = 0;
    started = 0;
    seq = sfCsSequence(set, req[1], sub);
    t = &queue->slots;
    if (!seq) return;
    if (seq->active != 0) {
        rt->cas->active = seq->active;
        rt->cas->mode = seq->mode;
    }
    if (*(uint16_t *)seq->actions == 0xFFFF && seq->actions[2] == 0xFF) {
        if (seq->nextAction != 0) {
            sfCsRequest(rt->id, seq->nextAction);
        }
        if (seq->onStart != -1 || seq->startMsg != 0) {
            i = queue->slots.numDeferred;
            t->deferred[i].id = rt->id;
            t->deferred[i].req0 = r[0];
            t->deferred[i].mode = r[1];
            t->deferred[i].sub = sub;
            t->deferred[i].set = set;
            queue->slots.numDeferred++;
        }
    } else if (sfCsPrepare(rt, set, r, sub)
               && (rt->anim->first != 0 || rt == sfCsPlayer || rt == sfCsPlayer2)) {
        layer = 0;
        do {
            mask = 0;
            if (layer == 0) {
                idx = 0;
                action = seq->actions[2];
                frame = seq->frames[2];
            } else if (layer == 0x4000) {
                if (upper != 0xFF && upper != -666) {
                    action = upper;
                    keep = 1;
                } else {
                    action = seq->actions[1];
                    frame = seq->frames[1];
                }
                idx = 1;
            } else if (layer == 0x8000) {
                if (lower != 0xFF && lower != -666) {
                    action = lower;
                    keep = 1;
                } else {
                    action = seq->actions[0];
                    frame = seq->frames[0];
                }
                idx = 0;
            }
            table = sfCsData[action];
            if (((layer == 0 || layer == 0x8000) && (rt->cas->flags2 & seq->needFlags2))
                || (layer == 0x4000 && (rt->cas->flags2 & seq->blockFlags2))) {
                action = 0xFF;
            }
            if (action != 0xFF) {
                ha = sfCsGetHa(rt->anim, layer);
                if (ha == 0 || ha->anim != action || frame == -2 || lower != 0xFF || upper != 0xFF
                    || frame == -3) {
                    if (frame == -3) {
                        frame = 0;
                    }
                    if (ha != 0) {
                        if (keep) {
                            frame = ha->frame;
                        }
                        sfCsHaStop(rt->anim, ha->anim);
                    }
                    if (frame != -2) {
                        sfCsHaStart(rt->anim, action, frame, layer, 20);
                        started = 1;
                        if (layer == 0x8000 && lower == 0xFF) {
                            if (seq->actions[1] == 0xFF) {
                                ha = sfCsGetHa(rt->anim, 0x4000);
                                if (ha != 0) {
                                    upper = ha->anim;
                                }
                            } else {
                                upper = -666;
                            }
                        } else if (layer == 0x4000 && upper == 0xFF) {
                            if (seq->actions[0] == 0xFF) {
                                ha = sfCsGetHa(rt->anim, 0x8000);
                                if (ha != 0) {
                                    lower = ha->anim;
                                }
                            } else {
                                lower = -666;
                            }
                        }
                        if (table) {
                            sfCsEvents(rt, -1, action);
                            if (table->doneEvent != 0) {
                                if (t->current == -1) {
                                    int32_t j;

                                    for (j = 0; j < 3; j++) {
                                        if (t->state[j] == 0) {
                                            t->current = j;
                                            break;
                                        }
                                    }
                                }
                                t->state[t->current] = 1;
                                t->action[t->current] = action;
                                {
                                    register uint32_t flags __asm__("$3") = table->doneEvent;
                                    register uint32_t done __asm__("$2") = 0;
                                    if (flags)
                                        done = (uint32_t)((flags & 4) != 0) << 31;
                                    mask |= done;
                                }
                            }
                            if (table->events != -1) {
                                mask |= 0x04000000 | sfCsEventList[table->events][0];
                            }
                        }
                        mask |= 0x80000000;
                        if (!keep) {
                            t->events[idx].id = rt->id;
                            t->events[idx].action = action;
                            t->events[idx].set = set;
                            t->events[idx].req0 = r[0];
                            t->events[idx].mode = r[1];
                            t->events[idx].sub = sub;
                        }
                        ha = sfCsGetHa(rt->anim, layer);
                        ha->handler = sfCsCallback;
                        ha->eventMask = mask;
                        ha->handlerArg = &t->events[idx];
                    }
                }
            }
            if (keep || (layer == 0x8000 && lower == -666) || (layer == 0x4000 && upper == -666)) {
                layer = -1;
            } else if (layer == 0) {
                layer = 0x4000;
            } else if (layer == 0x4000 || lower != 0xFF) {
                layer = 0x8000;
            } else if (upper != lower) {
                layer = 0x4000;
            } else {
                layer = -1;
            }
        } while (layer != -1);
        if (started && (rt->anim->flags & 0x10)) {
            sfCsAnimate(rt->anim);
            sfCsHierarchy(rt->anim->frame);
            rt->anim->flags |= 4;
            rt->anim->flags &= ~0x10;
        }
    }
#undef rt
}

/* iCASProcessAnimDep: SYPHON.MAP name (port of SF3's match). For each of the three CAS dependency channels in state 2:
 * applies the action data, runs the action's CAS function (anim flag 1) and posts its message (anim flag 2), then resets
 * the channel. */
void iCASProcessAnimDep(uint8_t *gobj)
{
    typedef struct { int16_t arg; int16_t pad; int16_t callback; int16_t message; } CASAction;
    typedef struct { int32_t pad0; uint32_t flags; } CASAnimData;
    typedef struct {
        int32_t channel;
        int32_t data[3];
        int32_t state[3];
        int32_t action[3];
        uint8_t pair[3][2];
        uint8_t pad46[2];
        int32_t param[3];
    } CASDepState;
    extern CASAction *gCASActionDataList[];
    extern CASAnimData *gCASAnimDataList[];
    extern void (*gCASFuncList[])(int id, int arg);
    extern void iCASUpdateActionData(uint8_t *gobj, CASAction *action, uint8_t *pair, int param);
    CASDepState *dep = (CASDepState *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);
    int i;

    for (i = 0; i < 3; i++) {
        if (dep->state[i] == 2) {
            CASAction *action = gCASActionDataList[dep->action[i]];
            CASAnimData *data = gCASAnimDataList[dep->data[i]];
            int param = dep->param[i];
            dep->channel = i;
            iCASUpdateActionData(gobj, action, dep->pair[i], param);
            if (data != 0 && (data->flags & 1) && action->callback != -1)
                gCASFuncList[action->callback](*(int16_t *)(gobj + 2), action->arg);
            if (data != 0 && (data->flags & 2) && action->message != -1)
                SysPostMessage((uint8_t)action->message, 5, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
            dep->state[i] = 0;
            dep->data[i] = 255;
            dep->action[i] = 0;
            dep->pair[i][0] = 0;
            dep->pair[i][1] = 0;
            dep->param[i] = 0;
        }
    }
}

void iProcessActionReqList(uint8_t *gobj, uint8_t *requests)
{
    typedef struct {
        int16_t objectId, animation, callback, message;
    } Action;
    typedef struct {
        uint8_t pad[6], slots[3], pad09[7];
        int16_t callback;
        uint8_t message;
    } Sequence;
    typedef struct {
        int16_t objectId;
        uint8_t pad02[7], sequence, pad0a[2];
        int32_t state;
        Action *action;
    } Pending;
    typedef struct {
        int32_t slot, sequences[3], ready[3];
        uint8_t pad1c[72];
        int16_t count, pad66;
        Pending pending[1];
    } ActionState;
    typedef struct {
        uint8_t count, pad[3];
        int32_t *actions;
    } RequestList;
    extern Action *gCASActionDataList[];
    extern uint8_t casPendingFlags[];
    extern void (*gCASFuncList[])(int32_t, int32_t);
    extern Sequence *CASGetAnimSequence(Action *, uint8_t, int32_t);
    extern int32_t iCASGetAnimSeqState(uint8_t *, Action *, uint8_t *);
    extern uint8_t iCASIsActionValid(uint8_t *, Action *, uint8_t *);
    extern void iCASApplyAction_80042DC8(uint8_t *, Action *, uint8_t *, int32_t);
    extern void iCASUpdateActionData(uint8_t *, Action *, uint8_t *, int32_t);
    typedef void (*Callback)(int32_t, int32_t);
    struct {
        RequestList *volatile list;
        int32_t pad04;
        volatile uint8_t processed, pad09[7];
        volatile uint8_t callback, pad11[7];
        volatile uint8_t message, pad19[7];
    } scratch;
    register uint8_t *object __asm__("$23") = gobj;
    register ActionState *state __asm__("$22");
    register int32_t actionId __asm__("$21");
    register int32_t animState __asm__("$20");
    register uint8_t *animation __asm__("$19");
    register int32_t i __asm__("$18");
    register Action *action __asm__("$17");
    register int32_t invalid __asm__("$8");
    register RequestList *list __asm__("$8");
    register int32_t flag __asm__("$8");
    register const uint8_t *cas __asm__("$2");
    register Callback *callbacks __asm__("$8");
    int32_t request;

    scratch.list = (RequestList *)requests;
    cas = *(uint8_t **)(*(uint8_t **)(object + 16) + 16);
    __asm__ ("" : "=r"(cas) : "0"(cas));
    state = (ActionState *)(cas + 8);
    do {
        list = scratch.list;
        scratch.processed = 0;
        __asm__ ("" : "=r"(list) : "0"(list));
        request = 0;
        if (request < list->count) {
            list = scratch.list;
            __asm__ ("" : "=r"(list) : "0"(list));
            do {
                register int32_t *slotBase __asm__("$16");
                register uint8_t *animData __asm__("$3");
                register uint32_t actionOffset __asm__("$2");
                scratch.callback = 0;
                actionId = list->actions[request];
                *(uint8_t *)&scratch.message = 0;
                if (!actionId)
                    goto next_request;
                actionOffset = (uint32_t)actionId * sizeof(Action *);
                __asm__ ("" : "=r"(actionOffset) : "0"(actionOffset));
                animState = 0;
                __asm__ ("" : "=r"(animState) : "0"(animState) : "memory");
                animData = *(uint8_t **)(object + 16);
                __asm__ ("" : "=r"(animData) : "0"(animData));
                action = *(Action **)((uint8_t *)gCASActionDataList + actionOffset);
                __asm__ ("" : "=r"(action) : "0"(action) : "$8");
                invalid = -1;
                __asm__ ("" : "=r"(invalid) : "0"(invalid));
                casPendingFlags[actionId] = 0;
                animation = animData + 12;
                if (action->animation != invalid) {
                    animState = iCASGetAnimSeqState(object, action, animation);
                    invalid = -1;
                    __asm__ ("" : "=r"(invalid) : "0"(invalid));
                }
                state->slot = invalid;
                for (i = 0, slotBase = &state->slot; i < 3; ++i, ++slotBase) {
                    int32_t candidate;
                    if (*(volatile int32_t *)(slotBase + 1) == 255)
                        continue;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[0];
                    if (*(volatile int32_t *)(slotBase + 1) == candidate)
                        goto found_slot;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[1];
                    if (*(volatile int32_t *)(slotBase + 1) == candidate)
                        goto found_slot;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[2];
                    if (*(volatile int32_t *)(slotBase + 1) != candidate)
                        continue;
found_slot:
                    state->slot = i;
                    break;
                }
                if (iCASIsActionValid(object, action, animation)) {
                    register int32_t slot __asm__("$2");
                    iCASApplyAction_80042DC8(object, action, animation, animState);
                    iCASUpdateActionData(object, action, animation, animState);
                    slot = state->slot;
                    invalid = -1;
                    __asm__ ("" : "=r"(invalid), "=r"(slot) : "0"(invalid), "1"(slot));
                    if (slot == invalid || state->ready[slot] != 1) {
                        flag = 1;
                        __asm__ ("" : "=r"(flag) : "0"(flag));
                        scratch.callback = flag;
                        scratch.message = flag;
                    }
                    if (scratch.callback) {
                        register int32_t index __asm__("$2");
                        invalid = -1;
                        __asm__ ("" : "=r"(invalid) : "0"(invalid));
                        index = action->callback;
                        if (index != invalid) {
                            index *= sizeof(Callback);
                            __asm__ ("" : "=r"(index) : "0"(index));
                            callbacks = gCASFuncList;
                            __asm__ ("" : "=r"(callbacks) : "0"(callbacks));
                            index = (uint32_t)index + (uintptr_t)callbacks;
                            (*(Callback *)(uintptr_t)index)(*(int16_t *)(object + 2), action->objectId);
                        }
                    }
                    if (scratch.message) {
                        invalid = -1;
                        __asm__ ("" : "=r"(invalid) : "0"(invalid));
                        if (action->message != invalid) {
                            int32_t id = *(int16_t *)(object + 2);
                            SysPostMessage(action->message, 2, id, id, 0, 0, 0, 0);
                        }
                    }
                    flag = 1;
                    __asm__ ("" : "=r"(flag) : "0"(flag));
                    scratch.processed = flag;
                    list = scratch.list;
                    __asm__ ("" : "=r"(list) : "0"(list));
                    list->actions[request] = 0;
                } else {
                    uint8_t *link = *(uint8_t **)(object + 28);
                    if (link) {
                        int32_t *active = *(int32_t **)(link + 8);
                        if (active && active[12] == actionId)
                            active[12] = 0;
                    }
                }
                if (state->count != 0) {
                    i = 0;
                    if (i < state->count) {
                        register int32_t offset __asm__("$19") = 104;
                        __asm__ ("" : "=r"(offset) : "0"(offset));
                        do {
                            register Pending *pending __asm__("$16") = (Pending *)((uint8_t *)state + offset);
                            register Sequence *sequence __asm__("$17");
                            register int32_t callback __asm__("$3");
                            register int32_t count __asm__("$2");
                            __asm__ ("" : "=r"(pending) : "0"(pending));
                            sequence = CASGetAnimSequence(pending->action, pending->sequence, pending->state);
                            callback = sequence->callback;
                            __asm__ ("" : "=r"(callback) : "0"(callback) : "$8");
                            invalid = -1;
                            __asm__ ("" : "=r"(invalid) : "0"(invalid));
                            if (callback != invalid) {
                                register int32_t owner __asm__("$4");
                                register int32_t actionOwner __asm__("$5");
                                register uint32_t index __asm__("$2");
                                register Action *pendingAction __asm__("$2");
                                callbacks = gCASFuncList;
                                __asm__ ("" : "=r"(callbacks) : "0"(callbacks));
                                pendingAction = *(Action *volatile *)&pending->action;
                                owner = pending->objectId;
                                __asm__ ("" : "=r"(pendingAction), "=r"(owner) : "0"(pendingAction), "1"(owner));
                                actionOwner = pendingAction->objectId;
                                __asm__ ("" : "=r"(owner), "=r"(actionOwner) : "0"(owner), "1"(actionOwner));
                                index = (uint32_t)callback * sizeof(Callback);
                                __asm__ ("" : "=r"(index) : "0"(index));
                                index += (uintptr_t)callbacks;
                                (*(Callback *)(uintptr_t)index)(owner, actionOwner);
                            }
                            if (sequence->message != 0) {
                                int32_t id = *(int16_t *)(object + 2);
                                SysPostMessage(sequence->message, 5, id, id, 0, 0, 0, 0);
                            }
                            count = state->count;
                            __asm__ ("" : "=r"(count) : "0"(count));
                            ++i;
                            offset += sizeof(Pending);
                            if (i >= count)
                                break;
                        } while (1);
                    }
                    state->count = 0;
                }
next_request:
                list = scratch.list;
                __asm__ ("" : "=r"(list) : "0"(list));
                ++request;
            } while (request < list->count);
        }
    } while (scratch.processed);
    list = scratch.list;
    __asm__ ("" : "=r"(list) : "0"(list));
    list->count = 0;
}

void iCASCopyRequestList(uint8_t *req)
{
    extern struct { uint8_t count; int *list; } mCASRtBuf;
    extern uint8_t mActFlagList[];
    int i;
    mCASRtBuf.count = req[0];
    for (i = 0; i < req[0]; i++) {
        if (!mActFlagList[(*(int **)(req + 4))[i]]) {
            mActFlagList[(*(int **)(req + 4))[i]] = 1;
            mCASRtBuf.list[i] = (*(int **)(req + 4))[i];
        } else {
            mCASRtBuf.list[i] = 0;
        }
        (*(int **)(req + 4))[i] = 0;
    }
    req[0] = 0;
}

void CASProcess(void)
{
    typedef struct CASNode {
        uint8_t *gobj;
        struct CASNode *prev;
        struct CASNode *next;
    } CASNode;
    extern CASNode *mCASGobjList;
    extern uint8_t gPlayerInfo[];
    extern uint8_t mCASRtBuf[];
    extern void EGSListRemove_l(CASNode **list, CASNode *node) __asm__("EGSListRemove");
    extern void iCASProcessAnimDep(uint8_t *gobj, int32_t req);
    extern void iCASCopyRequestList(int32_t req);
    extern void iProcessActionReqList(uint8_t *gobj, uint8_t *buf);
    CASNode *node = mCASGobjList;
    uint8_t *gobj;
    int32_t req;

    while (node != 0) {
        CASNode *next;
        gobj = node->gobj;
        req = *(int32_t *)(*(uint8_t **)(gobj + 16) + 16);
        next = node->next;
        EGSListRemove_l(&mCASGobjList, node);
        node = next;
        if (gobj == *(uint8_t **)gPlayerInfo || gobj == *(uint8_t **)(gPlayerInfo + 1372) ||
            (**(int32_t **)(gobj + 28) & 0x80)) {
            iCASProcessAnimDep(gobj, req);
            iCASCopyRequestList(req);
            iProcessActionReqList(gobj, mCASRtBuf);
        }
    }
}
