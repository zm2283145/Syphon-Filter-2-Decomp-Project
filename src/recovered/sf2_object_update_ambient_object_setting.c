#include "sf/recovered.h"

void ObjectUpdateAmbientObjectSetting(int index, int type)
{
#define OBJECT_INFO(index) ({ int16_t _i = (index); &gameObjectsInfo_l[_i]; })
    typedef struct {
        uint8_t pad0[36];
        uint8_t flags;
        uint8_t pad1[5];
        uint8_t type;
        uint8_t pad2[31];
        short setting;
        uint8_t pad3[0];
    } GameObjectInfo;
    extern GameObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern int gLevelGameObjCount;
    int i;
    int setting = gameObjectsInfo_l[index].setting;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (type == gameObjectsInfo_l[i].type) {
            GameObjectInfo *obj = OBJECT_INFO(i);

            if (setting == gameObjectsInfo_l[i].setting) {
                obj->flags |= 0x20;
            } else {
                obj->flags &= ~0x20;
            }
        }
    }
}
