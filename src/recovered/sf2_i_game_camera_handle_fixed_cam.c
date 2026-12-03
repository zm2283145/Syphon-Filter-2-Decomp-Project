#include "sf/recovered.h"

/* iGameCameraHandleFixedCam: SYPHON.MAP name (port of SF3's match; fixed-camera list at +5280 in SF2). Adds (when
 * active) or removes the fixed camera entry; on success, an inactive camera whose fixed-camera list holds an entry for
 * this id becomes active with that entry. Returns 1 on success. */
uint8_t iGameCameraHandleFixedCam(uint8_t *cam, uint8_t *active, int id, int arg, int32_t **entry)
{
    typedef struct FixedCamNode {
        int32_t *data;
        int32_t pad;
        struct FixedCamNode *next;
    } FixedCamNode;
    extern uint8_t iGameCameraAddFixedCam(uint8_t *cam, int id, int arg, int32_t *entry);
    extern uint8_t iGameCameraRemoveFixedCam(uint8_t *cam, int id, int arg, int32_t *entry);
    FixedCamNode *n;
    int32_t *data;

    if (*active && iGameCameraAddFixedCam(cam, id, arg, *entry))
        goto found;
    if (*active)
        return 0;
    if (!iGameCameraRemoveFixedCam(cam, id, arg, *entry))
        return 0;
found:
    if (!*active) {
        for (n = *(FixedCamNode **)(cam + 5280); n != 0; n = n->next) {
            data = n->data;
            if (*data == id)
                goto matched;
        }
    }
done:
    return 1;
matched:
    *active = 1;
    *entry = data;
    goto done;
}
