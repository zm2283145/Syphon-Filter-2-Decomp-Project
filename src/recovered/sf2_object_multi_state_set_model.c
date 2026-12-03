#include "sf/recovered.h"

void ObjectMultiStateSetModel(struct SfMultiStateObject {
                                  int16_t unknown_00;
                                  int16_t id;
                                  uint32_t flags_04;
                                  uint8_t *anim;
                                  uint8_t unknown_0c[27];
                                  uint8_t flags_27;
                              } *object, int32_t state)
{
    extern void EGSAnimHideDetailDef(uint8_t *anim);
    extern void EGSAnimShowDetailDef(uint8_t *anim);

    switch (state) {
    case 0:
        EGSAnimHideDetailDef(object->anim);
        break;
    case 1:
        if (object->anim[10] & 8)
            EGSAnimShowDetailDef(object->anim);
        break;
    case 2: {
        int32_t source = *(int32_t *)(gameObjectsInfo + object->id * 76 + 48);
        if (source != -1) {
            *(uint32_t *)(object->anim + 16) = *(uint32_t *)(*(uint8_t **)((uint8_t *)gGobjArray[source] + 8) + 16);
            EGSAnimHideDetailDef(object->anim);
            object->anim[10] &= ~8;
        }
        break;
    }
    case 3:
        object->flags_04 = (object->flags_04 & ~0xf00) | 0x300;
        object->flags_27 |= 2;
        break;
    }
    object->flags_04 = (object->flags_04 & ~0xf00) | ((state << 8) & 0xf00);
}

