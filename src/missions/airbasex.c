#include "sf/recovered.h"

/* AIRBASEX mission overlay routine (agent ovl-b). Function/global names are SYPHON.MAP names;
 * AirbasexLeafDirection/AirbasexLeafEmitterMask/AirbasexLeafActive are authored (no map symbol).
 * testBit is an authored nested inline reconstruction of an inlined bit-field test. */
void AirBaseLeafObjDispatch(void *message)
{
    struct LeafMessage {
        uint16_t type;
        uint8_t unknown_02[6];
        int32_t object;
    } *msg = message;
    struct LeafObject {
        uint8_t flags;
        uint8_t unknown_01;
        int16_t id;
    } *leaf;
    struct LeafEmitter {
        uint8_t unknown_00[12];
        uint32_t emitter;
        uint32_t bits;
    } *source;
    struct LeafGroup {
        uint8_t unknown_00[0x24];
        int16_t value_24;
        uint8_t unknown_26[6];
        uint8_t value_2c;
        uint8_t unknown_2d;
        int8_t value_2e;
    } *group;
    extern uint32_t gPlayerInfo;
    extern const SfOffset4 AirbasexLeafDirection;
    extern const SfOffset4 AirbasexLeafEmitterMask;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern uint8_t AirbasexLeafActive;
    extern int32_t rand(void);
    extern void ParticleInitEmitterMask(uint32_t emitter, SfOffset4 *mask);
    extern void ParticleInitLifeColorFade(int32_t life, int32_t color);
    extern void ParticleInitDirection(SfOffset4 *direction, int32_t spread, int32_t zero);
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            int32_t shift = bit & 31;
            return bits[word] & (1 << shift);
        }
    }
    SfOffset4 direction;
    SfOffset4 mask;
    int32_t angle;

    leaf = (struct LeafObject *)gGobjArray[msg->object];
    if (msg->type == 9) {
        if (!(leaf->flags & 0x40))
            return;
        source = (struct LeafEmitter *)gPlayerInfo;
        if (!testBit((uint32_t *)source->bits, 1)) {
            direction = AirbasexLeafDirection;
            mask = AirbasexLeafEmitterMask;
            particleInitFlag = 0x8110;
            ParticleInitEmitterMask(source->emitter, &mask);
            angle = (rand() & 0x3f) + 256;
            ParticleInitAngle(angle, (rand() & 0x3f) | 0x100, 31);
            ParticleInitLifeColorFade(40, (((rand() & 0x1f) + 40) << 8) | 0x14000a);
            ParticleInitDirection(&direction, ((rand() & 3) << 14) | 0x3fff, 0);
            particleInitRadius = 16;
            group = ParticleStart(1, 7, 2);
            if (group != 0) {
                group->value_2c = 5;
                group->value_2e = -20;
                group->value_24 = -5259;
            }
        }
        SysPostMessage(9, 4, leaf->id, leaf->id, 0, 0, 0, 0);
    } else if (msg->type == 16) {
        leaf->flags |= 0x40;
        SysPostMessage(9, 4, leaf->id, leaf->id, 0, 0, 0, 0);
        AirbasexLeafActive = 1;
    } else if (msg->type == 17) {
        leaf->flags &= ~0x40;
        AirbasexLeafActive = 0;
    } else if (msg->type == 2) {
        leaf->flags &= ~0x40;
    }
}

/* SF2 mission overlay init/finish routines (agent ovl-b), round 6. Function,
 * callee and global names are January 2000 prototype SYPHON.MAP names (module
 * order and sizes agree with the retail overlays). gLevelFlag_8011F6D8,
 * mDiscoState_1008, mLabs1Value_262 and iHwaySetup_384 have no map counterpart and are
 * AUTHORED names. Struct field use is an authored observation. */
void AirbasexInit(void)
{
    extern uint8_t gLevelFlag_8011F6D8;
    gLevelFlag_8011F6D8 = 1;
}
