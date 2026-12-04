#include "sf/recovered.h"

/* CollisionGobjSetGrabInfo: SYPHON.MAP name. Installs a new grab-info record in the gobj's collision mode block
 * (+0x118). The record's type comes from the previous record when flag 0x100 is set (and that type is valid),
 * otherwise from the low byte of its flags; its id is taken from the gobj's current grab target. Records of type
 * 15 or above are rejected (the slot is cleared and 0 returned). When the type and id are unchanged the previous
 * record's position/orientation vectors and valid bit are carried over. Field names are authored. */
int32_t CollisionGobjSetGrabInfo(uint8_t *gobj, void *info_arg)
{
    typedef struct SfGrabVec { int32_t x, y, z, w; } SfGrabVec;
    typedef struct SfGrabInfo {
        uint32_t flags_00;
        uint8_t pad_04[20];
        int32_t word_18;
        int32_t word_1c;
        SfGrabVec vec_20;
        uint32_t valid_30 : 1;
        int8_t type_31;
        SfGrabVec vec_34;
        int32_t id_44;
        int32_t word_48;
        SfGrabVec vec_4c;
        SfGrabVec vec_5c;
    } SfGrabInfo;
    SfGrabInfo *info = info_arg;
    SfGrabInfo *old;
    int8_t type;
    int32_t id;
    int32_t target;
    int32_t result = 1;

    if (info) {
        old = *(SfGrabInfo **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 352) + 280);
        info->word_48 = 0;
        if (old) {
            type = old->type_31;
            id = old->id_44;
        } else {
            type = -1;
            id = 0;
        }
        if ((info->flags_00 & 0x100) && type >= 0) {
            info->type_31 = type;
        } else {
            info->type_31 = *(uint8_t *)&info->flags_00;
        }
        target = 0;
        if (*(uint8_t **)(*(uint8_t **)(gobj + 12) + 388)) {
            target = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 388) + 8) + 12);
        }
        info->id_44 = target;
        if ((uint8_t)info->type_31 < 15) {
            info->word_18 = 0;
            info->word_1c = 0;
            if (info->type_31 == type && info->id_44 == id) {
                info->valid_30 = old->valid_30;
                info->vec_20 = old->vec_20;
                info->vec_34 = old->vec_34;
                info->vec_4c = old->vec_4c;
                info->vec_5c = old->vec_5c;
            } else {
                info->valid_30 = 0;
            }
        } else {
            info = 0;
            result = 0;
        }
    }
    *(SfGrabInfo **)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 352) + 280) = info;
    return result;
}