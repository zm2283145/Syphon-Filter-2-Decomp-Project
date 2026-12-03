#include "sf/recovered.h"

int ObjectMatchTwoToRefID(int refID, int type, int *first, int *second, unsigned char reset)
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

    if (reset) {
        *first = -1;
    }
    *second = -1;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (type == gameObjectsInfo_l[i].type && gameObjectsInfo_l[i].refID == refID) {
            if (OBJECT_GOBJ_INACTIVE(i) || gGobjArray_l[i][38] != 4) {
                if (*first == -1) {
                    *first = i;
                } else if (*first != i) {
                    *second = i;
                    return 1;
                }
            }
        }
    }
    return 0;
}
