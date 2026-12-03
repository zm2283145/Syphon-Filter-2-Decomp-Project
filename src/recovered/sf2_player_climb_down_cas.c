#include "sf/recovered.h"

/* PlayerClimbDownCAS: SYPHON.MAP name. Sets CAS flags 0x30 on the object's CAS state, releases the grab mode and
 * requests CAS action 33 (retail drops the prototype's display-queue callback). Ported from the SF3 match. */
void PlayerClimbDownCAS(int16_t id)
{
    extern void CollisionGobjReleaseModeGrabCAS_l(int id) __asm__("CollisionGobjReleaseModeGrabCAS");
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    uint8_t *cas = *(uint8_t **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 12) + 344);

    *(uint32_t *)(cas + 64) |= 0x30;
    CollisionGobjReleaseModeGrabCAS_l(id);
    CASRequestAction_l(id, 33);
}