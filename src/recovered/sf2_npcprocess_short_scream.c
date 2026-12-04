#include "sf/recovered.h"

#include "sf/recovered.h"

/* NPCProcessShortScream: SYPHON.MAP name. Plays a random short scream XA clip for a burning or falling NPC (never for
 * the players): female voices use mXAFemaleFireScream, male ones the fire or death-fall table chosen by the pending
 * scream state, which is then cleared. */
void NPCProcessShortScream(int id)
{
    typedef struct { uint32_t lo : 23; uint32_t scream : 2; uint32_t hi : 7; } ScreamWord;
    extern int16_t mXAFemaleFireScream[5][2];
    extern int16_t mXAMaleFireScream[5][2];
    extern int16_t mXAMaleDeathFallScream[5][2];
    extern int8_t gCurrentDisc;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int rand(void);
    extern void SysPlayXA_l(int xa, uint8_t *gobj, int a, int b, int volume) __asm__("SysPlayXA");
    uint8_t *gobj;
    int idx;
    int scream;

    if (id == *(int16_t *)(gPlayerInfo[0] + 2)) {
        return;
    }
    if (gMultiPlayerFlag && id == *(int16_t *)(sf_gPlayer2Info + 2)) {
        return;
    }
    idx = (id + (rand() & 2)) % 5;
    gobj = (uint8_t *)gGobjArray[id];
    scream = ((ScreamWord *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36))->scream - 1;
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
    if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 30)) {
        SysPlayXA_l(mXAFemaleFireScream[idx][gCurrentDisc], gobj, 1, 0, 80);
    } else if (scream == 0) {
        SysPlayXA_l(mXAMaleFireScream[idx][gCurrentDisc], gobj, 1, 0, 80);
    } else if (scream == 2) {
        SysPlayXA_l(mXAMaleDeathFallScream[idx][gCurrentDisc], gobj, 1, 0, 80);
    }
    ((ScreamWord *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36))->scream = 0;
}
