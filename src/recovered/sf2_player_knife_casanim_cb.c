#include "sf/recovered.h"

/* PlayerKnifeCASAnimCB: SYPHON.MAP name (SF2 0x8003DA04, 80 bytes; SF3 324). CAS callback for the knife/taser
 * animations: on event 117/119 with no parameter, turns the player toward its current target (offset between the two
 * gobj positions at +12) unless the info word +516 is set; on event 117 with parameter other than 2 plays song 7;
 * otherwise runs PlayerKnifeTaserCAS for the gobj and event. */
void PlayerKnifeCASAnimCB(int16_t id, int32_t event, int32_t param)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfKnifeVec;
    extern void SysPlaySong(int32_t a, int32_t song, int32_t c, int32_t d);
    extern void PlayerKnifeTaserCAS(int16_t id, int32_t event);
    if ((event == 117 || event == 119) && param == 0) {
        uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
        uint8_t *info = *(uint8_t **)(gobj + 32);
        int32_t target = *(int32_t *)(info + 20);

        if (target != -1 && *(int32_t *)(info + 516) == 0) {
            SfKnifeVec a;
            SfKnifeVec b;
            SfKnifeVec d;
            uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[target];

            a = **(SfKnifeVec **)(gobj + 12);
            b = **(SfKnifeVec **)(other + 12);
            d.vx = b.vx - a.vx;
            d.vy = b.vy - a.vy;
            d.vz = b.vz - a.vz;
            MovementGobjRegisterCharacterFacing(gobj, (const SfOffset4 *)&d);
        }
    } else if (event == 117 && param != 2) {
        SysPlaySong(1, 7, 0, 0);
    } else {
        PlayerKnifeTaserCAS(id, event);
    }
}