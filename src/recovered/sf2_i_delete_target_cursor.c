#include "sf/recovered.h"

/* iDeleteTargetCursor: SYPHON.MAP name. When the target cursor is up (+5316) removes its 36 line polys (+3272), 4 corner
 * polys (+5192) and 8 marker polys (+4968) from the interface camera's display list and clears the cursor state. */
void iDeleteTargetCursor(uint8_t *iface)
{
    typedef struct { int32_t active; uint8_t rest[20]; } CursorPoly24;
    typedef struct { int32_t active; uint8_t rest[24]; } CursorPoly28;
    CursorPoly24 *lines = (CursorPoly24 *)(iface + 3272);
    CursorPoly28 *corners = (CursorPoly28 *)(iface + 5192);
    CursorPoly28 *marks = (CursorPoly28 *)(iface + 4968);
    SfAddress camera = **(SfAddress **)(*(uint8_t **)(iface + 32) + 224);
    int i;

    if (*(int32_t *)(iface + 5316) == 0)
        return;
    for (i = 0; i < 36; i++, lines++) {
        if (lines->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)lines);
    }
    for (i = 0; i < 4; i++, corners++) {
        if (corners->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)corners);
    }
    for (i = 0; i < 8; i++, marks++) {
        if (marks->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)marks);
    }
    *(int32_t *)(iface + 5316) = 0;
    *(int32_t *)(iface + 84) = -1;
}
