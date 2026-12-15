#include "sf/recovered.h"

/* SF2 mission overlay routines (claude-match-ovl round 8). Names follow the January 2000
 * prototype SYPHON.MAP order; "~" marks an order-aligned name whose size differs from the
 * prototype. Module statics are AUTHORED names <module>_<file offset>, like mLabs1Value_262. */

/* MISSION/LABS1.OVL +0x28 (0x8014B978, 468 bytes). Name by SYPHON.MAP order: LABS1DelouseSmokeAction~
 * (prototype 568 bytes; retail adds iLabs1FinishInit after it). Delousing smoke: once per tick
 * advances a sine phase that sets the smoke shade, size and speed, then recolours the group. */
void LABS1DelouseSmokeAction(uint8_t *gobj)
{
    extern int16_t mLabs1Value_262;
    extern uint32_t mLabs1Tick_258;
    extern int16_t mLabs1Speed_25C;
    extern int16_t mLabs1Size_25E;
    extern int16_t mLabs1Shade_260;
    extern uint32_t gExeTick;
    extern int32_t rsin(int32_t angle);
    extern uint8_t *ParticleFindGroup(int32_t id);
    int32_t wave;
    uint32_t tick;
    uint32_t last;
    uint8_t *group;
    struct Particle { int32_t pad0[3]; struct Particle *next; int32_t pad1[4]; uint32_t color; } *particle;
    int32_t direction[3];
    uint32_t color;
    if (mLabs1Value_262 < 0)
        return;
    last = mLabs1Tick_258;
    tick = gExeTick;
    if (last != tick) {
        mLabs1Tick_258 = tick;
        wave = rsin(mLabs1Value_262);
        if (wave < 0)
            wave = 0;
        mLabs1Shade_260 = (wave >> 6) + 0x80;
        mLabs1Size_25E = (wave >> 4) + 300;
        mLabs1Speed_25C = (wave >> 8) + 4;
        mLabs1Value_262 -= 0x18;
    }
    group = ParticleFindGroup(*(int16_t *)(gobj + 2));
    if (group == 0)
        return;
    particle = *(struct Particle **)group;
    group[0x2B] = ((mLabs1Size_25E << 6) + (mLabs1Size_25E << 5)) >> 12;
    direction[0] = *(int16_t *)(group + 0x18);
    direction[1] = *(int16_t *)(group + 0x1A);
    direction[2] = *(int16_t *)(group + 0x1C);
    GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
    direction[0] = mLabs1Speed_25C * direction[0] >> 12;
    direction[1] = mLabs1Speed_25C * direction[1] >> 12;
    direction[2] = mLabs1Speed_25C * direction[2] >> 12;
    while (particle != 0) {
        color = ((((0x200 - mLabs1Shade_260) >> 1) << 16) + ((mLabs1Shade_260 / 2) << 8) + (0x100 - mLabs1Shade_260)) & 0xFFFFFF;
        particle->color = (particle->color & 0xFF000000) | color;
        particle = particle->next;
    }
}

void iLabs1FinishInit(SF2MissionActor *actor, int32_t kind)
{
    if (kind == 79)
        ((uint8_t *)actor)[36] |= 0x40;
}

void Labs1Init(int32_t mode)
{
    extern int16_t mLabs1Value_262;
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern int32_t npcCluelessVisibilityOverride;
    extern void iLabs1FinishInit(SF2MissionActor *actor, int32_t kind);
    if (mode != 8) {
        mLabs1Value_262 = 2048;
        gLevelSpecificFinishGobjInitCallback = (SfAddress)iLabs1FinishInit;
        npcCluelessVisibilityOverride = 480;
    }
}
