#include "sf/recovered.h"

uint8_t *ObjectMatchToRefID(short refID, short type)
{
#define OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = gGobjArray_l[_i]; \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
    typedef struct {
        uint8_t pad0[42];
        uint8_t type;
        uint8_t pad1[5];
        int32_t refID;
        uint8_t pad2[24];
    } GameObjectInfo;
    extern GameObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern int gLevelGameObjCount;
    int i;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!OBJECT_GOBJ_INACTIVE(i) && type == gameObjectsInfo_l[i].type && gameObjectsInfo_l[i].refID == refID) {
            uint8_t *gobj = gGobjArray_l[i];

            if (gobj != 0 && gobj[38] != 4) {
                return gobj;
            }
        }
    }
    return gGobjArray_l[refID];
}
