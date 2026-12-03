#include "sf/recovered.h"

/* TargetInitGobj: SYPHON.MAP name. Allocates and clears the 236-byte target record of a game object when none is given,
 * clears its 15 probability slots, points it at its mProbTable row and installs the probability callback list for the
 * mode (1/2: distance, crouch, LOS, motion, aiming; 3: no crouch; 0: none), then resets the target state and stamps
 * gExeTick. Ported from the SF3 match (the SF2 record is 236 bytes). Field names are authored. */
void TargetInitGobj(uint8_t *gobj, void *target, int mode)
{
    typedef int (*TargetProbFn)(void);
    typedef struct { uint8_t data[54]; } ProbRow;
    typedef struct {
        int32_t id : 16;
        uint32_t active : 1;
        uint32_t f17 : 1;
        uint32_t f18 : 1;
        uint32_t f19 : 1;
        uint32_t f20 : 1;
        uint32_t rest : 11;
        TargetProbFn probFn[6];
        ProbRow *prob;
        int16_t probValue[15];
        uint8_t pad62[2];
        int16_t target0;
        int16_t target1;
        int16_t target2;
        uint8_t pad70[2];
        int16_t count;
        uint8_t pad74[146];
        int32_t timer0;
        int32_t timer1;
        int32_t tick;
        int32_t timer2;
    } TargetInfo;
    extern ProbRow mProbTable[];
    extern int iTargetProbDistance(void);
    extern int iTargetProbCrouch(void);
    extern int iTargetProbLos(void);
    extern int iTargetProbMotion(void);
    extern int iTargetProbAiming(void);
    TargetInfo *t = target;
    int i;

    if (t == 0) {
        t = (TargetInfo *)EGSMemMalloc(236);
        memset(t, 0, 236);
    }
    *(TargetInfo **)(gobj + 20) = t;
    for (i = 14; i >= 0; i--)
        t->probValue[i] = 0;
    t->prob = &mProbTable[mode - 1];
    if (mode == 1)
        goto all;
    if (mode == 2) {
    all:
        t->probFn[0] = iTargetProbDistance;
        t->probFn[1] = iTargetProbCrouch;
        t->probFn[2] = iTargetProbLos;
        t->probFn[3] = iTargetProbMotion;
        t->probFn[4] = iTargetProbAiming;
        t->probFn[5] = 0;
    } else if (mode == 3) {
        t->probFn[0] = iTargetProbDistance;
        t->probFn[1] = iTargetProbLos;
        t->probFn[2] = iTargetProbMotion;
        t->probFn[3] = iTargetProbAiming;
        t->probFn[4] = 0;
    } else if (mode == 0) {
        t->probFn[0] = 0;
    }
    t->timer1 = 0x80000000;
    t->timer0 = 0;
    t->count = 0;
    t->timer2 = 0;
    t->target0 = -1;
    t->target2 = -1;
    t->target1 = -1;
    t->f19 = 0;
    t->f17 = 0;
    t->f20 = 0;
    t->id = -1;
    t->active = 1;
    t->tick = gExeTick;
}