#include "sf/recovered.h"

/* iPickupFromCrate: SYPHON.MAP name (SF2 prototype 0x800A9CB8, same size 248); SF2 port of the SF3 main-b routine
 * iPickupObjectCrateOpened. Plays the object's song and, for a model with a detail definition whose anim has flag 8,
 * removes the damage decals and shows the detail definition. gameObjectsInfo_far / gameObjectsModelInfo_far are lui
 * views of gameObjectsInfo / gameObjectsModelInfo (names used by the other sources). */

void iPickupFromCrate(uint8_t *gobj)
{
    typedef struct SfPickupObjectInfo {
        int32_t model_00;
        uint8_t pad_04[38];
        uint8_t song_2a;
        uint8_t pad_2b[31];
        int16_t sound_4a;
        uint8_t pad_4c[0];
    } SfPickupObjectInfo;

    typedef struct SfPickupModelInfo {
        int32_t data_00;
        uint8_t *detail_04;
        uint8_t pad_08[12];
    } SfPickupModelInfo;

    extern SfPickupObjectInfo *gameObjectsInfo_far;

    extern SfPickupModelInfo *gameObjectsModelInfo_far;

    extern void ObjectPlaySong(int32_t song, int32_t sound, int32_t a, int32_t b, int32_t c, uint8_t *gobj, int32_t d);

    extern void EGSDisplayRemoveDamage(uint8_t *gobj);

    extern void EGSAnimShowDetailDef(uint8_t *anim);
    ObjectPlaySong(gameObjectsInfo_far[*(int16_t *)(gobj + 2)].song_2a, gameObjectsInfo_far[*(int16_t *)(gobj + 2)].sound_4a, 0, 0, 0, gobj, 0);
    if (*gameObjectsModelInfo_far[gameObjectsInfo_far[*(int16_t *)(gobj + 2)].model_00].detail_04 != 0
        && ((*(uint8_t **)(gobj + 8))[10] & 8)) {
        EGSDisplayRemoveDamage(gobj);
        EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
}
