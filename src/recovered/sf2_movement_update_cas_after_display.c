#include "sf/recovered.h"

/* Keep the inline helper on the declaration line for the single-function extractor.
 * Only the post-freeze test needs the mask base live across pointer alignment. */
static inline int32_t hasBit(void *ptr, int32_t idx, int early) { uint32_t *bits = (uint32_t *)ptr; int32_t index = idx; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask, one; if (early) { one = 1; __asm__ ("" : : "r"(one)); } if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = (early ? one : 1u) << (index & 0x1f); return (bits[word] & mask) != 0; } void iMovementGobjUpdateCASAfterDisplay(uint8_t *obj, uint8_t *move)
{
    typedef struct {
        int v[4];
    } Vec;
    extern uint8_t *D_8012A574, *D_8012AAD0;
    extern uint8_t D_8011F658;
    extern int16_t particleTaserState;
    extern void PlayerResetWeaponMode(void);
    extern int PlayerCleanupBeforeNastiness(char *);
    extern void LevelGameOverMsg(void);
    extern void CASRequestAction(int, int);
    extern int32_t FriendlyGobjEdgeProcess(uint8_t *, int32_t, uint8_t);
    extern int32_t iMovementGobjShouldExitCrawl(uint8_t *, uint8_t *);
    extern char *ParticleFire(int, int *, int, int, int, int, int);
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define STATE P(obj, 16)
#define FLAGS W(P(obj, 12), 340)
#define ACTION(a) CASRequestAction(H(obj, 2), a)
#define BIT(n) hasBit(STATE, n, 0)
    Vec pos;
    uint8_t *cas;
    uint8_t player;
    if (obj[38] != 1 && obj[38] != 2)
        return;
    cas = P(move, 344);
    player = obj == D_8012A574 ? 1 : obj == D_8012AAD0;
    if ((FLAGS & 512) && (player || H(P(obj, 24), 8) <= 0)) {
        ACTION(21);
        FLAGS &= ~512;
    } else if ((FLAGS & 256) && (player || H(P(obj, 24), 8) <= 0)) {
        ACTION(20);
        if (!player)
            return;
        PlayerCleanupBeforeNastiness((char *)obj);
        LevelGameOverMsg();
    } else if (player && ((FLAGS & 128) || BIT(23) || BIT(12) || STATE[12] == 4) && !(FLAGS & 2) &&
               (!BIT(16) || W(move, 36) <= -94662) && W(move, 36) <= 42072 && STATE[12] != 8 && !BIT(36) &&
               W(P(P(obj, 32), 220), 8) != 6 &&
               ((cas && (W(cas, 64) & 8) && BIT(1)) ||
                ((uint8_t)FriendlyGobjEdgeProcess(obj, 5, 0) && (FLAGS & 0x6000) == 0x6000)) &&
               (uint8_t)FriendlyGobjEdgeProcess(obj, 5, 1)) {
        ACTION(29);
    } else {
        if (W(P(obj, 12), 36) < -13087 && ((FLAGS & 128) || BIT(23) || (FLAGS & 0x20000)) && !BIT(12) &&
            STATE[12] != 8) {
            if (player) {
                if (!D_8011F658) {
                    int limit = H(P(obj, 12), 266) - 192;
                    if (W(P(obj, 32), 204) == 18 && particleTaserState)
                        EGSDisplayQueueInterrupt((SfAddress)PlayerResetWeaponMode, 1, 0);
                    if (H(P(obj, 12), 262) >= limit && !(uint8_t)imovementGobjIsFrozen(obj, move) &&
                        !hasBit(STATE, 1, 1) && !(FLAGS & 0x20000) && !BIT(34) && !BIT(36) &&
                        STATE[12] != 5)
                        ACTION(107);
                    else {
                        ACTION(51);
                        if ((uint8_t)iMovementGobjShouldExitCrawl(obj, move))
                            ACTION(124);
                    }
                }
            } else
                ACTION(51);
        }
        if ((BIT(15) || BIT(34)) && STATE[12] != 12) {
            if (FLAGS & 1024)
                ACTION(34);
            else if (FLAGS & 0x40000) {
                if (!BIT(34))
                    ACTION(63);
                else {
                    ACTION(34);
                    if (H(P(obj, 24), 8) != -1) {
                        pos = *(Vec *)P(obj, 12);
                        pos.v[1] -= 96;
                        ParticleFire(-1, pos.v, 1024, 0x505a64, 0, 0, 10);
                        ParticleFire(-1, pos.v, 512, 0x20303c, 0, 0, 6);
                    }
                }
            }
        }
    }
    if (player && STATE[12] == 2 && (BIT(2) || BIT(3)) && W(P(P(obj, 32), 220), 8) != 6 &&
        (uint8_t)FriendlyGobjEdgeProcess(obj, 2, 1))
        ACTION(94);
#undef BIT
#undef ACTION
#undef FLAGS
#undef STATE
#undef H
#undef W
#undef P
}
