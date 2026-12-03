#include "sf/recovered.h"

/* ObjectHierarchialPartsProcessing: SYPHON.MAP name (port of SF3's match). For every game object whose parent id (or
 * link id for kind-4 objects) is the given parent and that passes test(part, kind), calls fn(part, arg) and, for
 * non-kind-4 parts, also fn on the linked object. */
void ObjectHierarchialPartsProcessing(uint8_t *parent, void *arg, uint8_t (*test)(uint8_t *, int), void (*fn)(uint8_t *, void *))
{
    typedef struct {
        uint8_t pad0[42];
        uint8_t kind;
        uint8_t pad43[5];
        int32_t parent;
        uint8_t pad52[20];
        int16_t link;
        int16_t pad74;
    } ObjectInfo76;
    extern int32_t gLevelGameObjCount;
    int i;
    int id;
    uint8_t *part;

    for (i = 0; i < gLevelGameObjCount; i++) {
        part = (uint8_t *)gGobjArray[i];
        if (part == 0)
            continue;
        if (part[38] != 4)
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].parent;
        else
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].link;
        if (id != *(int16_t *)(parent + 2))
            continue;
        if (!test(part, ((ObjectInfo76 *)gameObjectsInfo)[i].kind))
            continue;
        fn(part, arg);
        if (part[38] != 4) {
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].link;
            if (id != -1)
                fn((uint8_t *)gGobjArray[id], arg);
        }
    }
}

