#include "sf/recovered.h"

/* iPlayerUseCamera: SYPHON.MAP name (ported from the SF3 main-a match; 372 bytes in both games). Points the player's
 * camera at a used object: when the object names a camera object (class 30) the camtroller goes to fixed-position
 * mode at that object; then the look-at point is the object's position (from the object table when it has no live
 * gobj frame, else from its frame translation with Y negated), and unless the user is in mode 8 the player is turned
 * toward it through MovementGobjRequestTeleport. */
void iPlayerUseCamera(uint8_t *joy, int32_t id, int32_t a, int32_t camera)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfUseVec;
    extern void ObjectIDGetPosition(int16_t id, void *out);
    extern void JoystickSetCamtrollerModeFixedPosition(uint8_t *joy, int32_t mode, void *pos, int32_t a, int32_t b);
    extern void movementExecuteResetFunction_ByXZLookAtPoint(void *fn, uint8_t *joy, int32_t a, void *pos, int32_t b);
    extern void MovementGobjRequestTeleport(void);
    auto inline int16_t iObjectHasNoFrame(int32_t id);
    inline int16_t iObjectHasNoFrame(int32_t id)
    {
        uint8_t *g = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)id];
        int16_t none = 0;

        if (g == 0 || *(int32_t *)(g + 8) == 0)
            none = 1;
        return none;
    }
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    SfUseVec pos;

    if (camera != -1 && gameObjectsInfo[camera * 76 + 42] == 30) {
        ObjectIDGetPosition((int16_t)camera, &pos);
        JoystickSetCamtrollerModeFixedPosition(joy, 1, &pos, a, 1);
    }
    if (iObjectHasNoFrame(id)) {
        ObjectIDGetPosition((int16_t)id, &pos);
    } else {
        uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);

        pos.vx = *(int32_t *)(frame + 20);
        pos.vy = *(int32_t *)(frame + 24);
        pos.vz = *(int32_t *)(frame + 28);
        pos.vy = -pos.vy;
    }
    if (gobj[38] != 8)
        movementExecuteResetFunction_ByXZLookAtPoint((void *)MovementGobjRequestTeleport, joy, 0, &pos, 0);
}