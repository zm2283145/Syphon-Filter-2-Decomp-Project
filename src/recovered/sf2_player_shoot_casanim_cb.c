#include "sf/recovered.h"

/* PlayerShootCASAnimCB: SYPHON.MAP name (ported from the SF3 main-a match; same 492 bytes;
 * the bit test is a nested inline helper). CAS animation callback for a player shot: only for player 1 or 2; the shot delay is
 * 5, 20 or 10 ticks by the gobj state bits 1/2/3 (+3 with bit 20), then queues iWeaponShootCB once per request
 * (2-bit request state at +12 of the weapon record: 1 -> 2, 0 -> 3). */
void PlayerShootCASAnimCB(int16_t id)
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
    typedef struct { uint32_t pad[3]; uint32_t req : 2; uint32_t rest : 30; } ShotState;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern void iWeaponShootCB(void);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    ShotState *st = (ShotState *)(*(uint8_t **)(gobj + 32) + 4);
    uint32_t *bits;
    int32_t delay;

    if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info)
        return;
    delay = 20;
    bits = *(uint32_t **)(gobj + 16);
    if (iBitArrayTestBits(bits, 1))
        delay = 5;
    else if (iBitArrayTestBits(bits, 2))
        ;
    else if (iBitArrayTestBits(bits, 3))
        delay = 10;
    if (iBitArrayTestBits(*(uint32_t **)(gobj + 16), 20))
        delay += 3;
    if (st->req == 1) {
        EGSDisplayQueueInterrupt((SfAddress)iWeaponShootCB, delay, (uint32_t)gobj);
        st->req = 2;
    } else if (st->req == 0) {
        EGSDisplayQueueInterrupt((SfAddress)iWeaponShootCB, delay, (uint32_t)gobj);
        st->req = 3;
    }
}