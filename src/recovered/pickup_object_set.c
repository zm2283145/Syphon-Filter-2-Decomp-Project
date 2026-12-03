#include "sf/recovered.h"

/* PickupObjectSet: SYPHON.MAP name (retail 0x800AB7E8, 256 bytes, gcc-2.7.2-psx). Records a picked-up
   object (up to 10 per list) in player 1's pickup list (gPlayerInfo+0x424), player 2's (multiplayer)
   or the shared list addressed through the MAP's gPlayerCameraArray+0x3974; player 2's list is that
   address + 2744. gPlayer2Gobj/gPlayer1Pickups/gOtherPickups and the list fields are AUTHORED names. */

void PickupObjectSet(int32_t object, int16_t id, int32_t value_36, int32_t value_2c, int32_t value_18, uint8_t value_40)
{
    typedef struct SfPickupList {
        int32_t count;
        int16_t id_04[10];
        int16_t value_18[10];
        uint8_t value_2c[10];
        uint8_t value_36[10];
        uint8_t value_40[10];
    } SfPickupList;
    extern int32_t mScriptedCamInUse;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x55C");
    extern SfPickupList gPlayer1Pickups[] __asm__("gPlayerInfo+0x424");
    extern SfPickupList gOtherPickups[] __asm__("gPlayerCameraArray+0x3974");
    SfPickupList *list;
    int32_t n;

    if (mScriptedCamInUse == 0 && *(int16_t *)(*(uint8_t **)(((uint8_t **)gGobjArray)[object] + 24) + 8) > 0) {
        if (object != *(int16_t *)(gPlayerInfo + 2)) {
            if (gMultiPlayerFlag) {
                list = gOtherPickups;
                if (object == *(int16_t *)(gPlayer2Gobj[0] + 2))
                    list = (SfPickupList *)((uint8_t *)gOtherPickups + 2744);
            } else {
                list = gOtherPickups;
            }
        } else {
            list = gPlayer1Pickups;
        }
        n = list->count;
        if (n < 10) {
            list->id_04[n] = id;
            list->value_36[n] = value_36;
            list->value_2c[n] = value_2c;
            list->value_18[n] = value_18;
            list->value_40[n] = value_40;
            list->count++;
        }
    }
}



