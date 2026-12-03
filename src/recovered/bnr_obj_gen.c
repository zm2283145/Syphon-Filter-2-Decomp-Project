#include "sf/recovered.h"

/* OBJ_GEN.BNR: position-independent DLF.RFF object-behaviour module (generator
 * objects), loaded to a heap buffer at run time.  AUTHORED name: the module's
 * entry routine has no SYPHON.MAP symbol.  Built with maspsx_adapter
 * --pic-local-jumps (local J becomes BGEZ $0, as in the retail module). */

void OBJ_GEN_Dispatch(uint8_t *message)
{
    extern uint8_t mGenSndData[];
    extern void ObjectSoundBlockLoopStart(uint8_t *data, int32_t a, int32_t b, uint8_t *gobj);
    extern void ObjectSoundBlockLoopStop(uint8_t *data, uint8_t *gobj);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *gobj, int32_t a, int32_t b, int32_t c);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    extern void GENObjInit(uint8_t *gobj, int32_t kind);
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 8)];
    int32_t type = *(uint16_t *)message;
    int32_t index = *(int16_t *)(gobj + 2);
    int32_t kind = gameObjectsInfo[index * 76 + 42];
    if (type == 5) {
        if (!(gobj[0] & 0x40)) {
            gobj[0] |= 0x40;
            ObjectSoundBlockLoopStart(mGenSndData, 0, -1, gobj);
            if (!(gobj[0] & 2)) {
                CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
            }
            if (!(gobj[0] & 1)) {
                CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 1, kind == 42);
            }
        }
    } else if (type == 4) {
        if (gobj[0] & 0x40) {
            gobj[0] &= ~0x40;
            ObjectSoundBlockLoopStop(mGenSndData, gobj);
            if (!(gobj[0] & 2)) {
                CobjRemoveBulletCollisionBoxGobj(gobj);
            }
            if (!(gobj[0] & 1)) {
                CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
            }
        }
    } else if (type == 24) {
        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) > 0 && kind == 42) {
            SysPostMessage(24, 4, index, *(uint32_t *)(message + 4), 0, 0, 0, 0);
        }
    } else if (type == 2) {
        GENObjInit(gobj, kind);
    }
}