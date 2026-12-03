#include "sf/recovered.h"

/* FriendlyGobjEdgeProcess: name from the SF2 prototype SYPHON.MAP (prototype 0x800BBD30, retail
   0x800BDD58, 960 bytes; the prototype range also holds the helper iFriendlyGobjEdgeObjectIsMoving,
   authored name, retail 0x800BDCCC). For player 1 or 2 it runs
   iFriendlyGobjEdgeProcess (on the scratchpad stack unless GetSp() says the stack is already there),
   then, when the edge mode is enabled for the object, picks the matching edge record (switch, jump
   table 0x8010B57C) and optionally copies it into the object's grab-edge state (mode 6 also copies it
   into the camera data). Returns 1 when an edge was found. Work-area layout partial. */

int32_t FriendlyGobjEdgeProcess(uint8_t *gobj, int32_t mode, uint8_t copy)
{
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *mFriendlyPlayer2[] __asm__("gPlayerInfo+0x55C");
    extern int32_t GetSp(void);
    extern void iFriendlyGobjEdgeProcess(uint8_t *gobj, int32_t mode);
    extern uint8_t iFriendlyGobjEdgeObjectIsMoving(SfFepEdge *edge);
    SfFepEdge *edge = 0;
    int32_t kind = 0;
    uint8_t *work = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 264) + 12532;
    SfFepState *state;
    SfFepGrab *grab;

    if (gobj != gPlayerInfo[0] && gobj != mFriendlyPlayer2[0]) {
        goto fail;
    }
    if (mode == 14) {
        kind = 1;
        mode = 5;
    } else if (mode == 13) {
        kind = 2;
        mode = 5;
    } else if (mode == 5) {
        kind = 3;
    }
    if (GetSp() > 0) {
        iFriendlyGobjEdgeProcess(gobj, mode);
    } else {
        SF_SCRATCHPAD_ASM_CALL2(iFriendlyGobjEdgeProcess, gobj, mode);
    }
    state = *(SfFepState **)(gobj + 12);
    if (!(state->edge_modes & (1 << mode))) {
        goto fail;
    }
    if (!gobj) {
        goto fail;
    }
    if (!state) {
        goto fail;
    }
    if (!state->grab) {
        goto fail;
    }
    grab = (SfFepGrab *)state->grab;
    switch (mode) {
    case 2:
        if (work[176]) {
            edge = (SfFepEdge *)(work + 180);
        }
        break;
    case 3:
        if (work[472]) {
            edge = (SfFepEdge *)(work + 476);
        }
        break;
    case 4:
        if (work[768]) {
            edge = (SfFepEdge *)(work + 772);
        }
        break;
    case 5:
        if ((kind == 1 && ((*(SfFepState **)(gobj + 12))->edge_modes & 0x4000))
            || (kind == 2 && ((*(SfFepState **)(gobj + 12))->edge_modes & 0x2000))
            || kind == 3) {
            if (work[1064]) {
                edge = (SfFepEdge *)(work + 1068);
            }
        }
        break;
    case 21:
        if (work[1360]) {
            edge = (SfFepEdge *)(work + 1364);
        }
        break;
    case 6:
        if (work[1656]) {
            edge = (SfFepEdge *)(work + 1660);
        }
        break;
    }
    if (!edge) {
        goto fail;
    }
    if ((mode == 4 || mode == 21) && iFriendlyGobjEdgeObjectIsMoving(edge)) {
        goto fail;
    }
    if (!edge) {
        goto fail;
    }
    if (copy) {
        grab->data.p0 = edge->p0;
        grab->data.p1 = edge->p1;
        grab->data.p2 = edge->p2;
        grab->data.a = edge->a;
        grab->data.d[0] = edge->b[0] - edge->a.v[0];
        grab->data.d[1] = edge->b[1] - edge->a.v[1];
        grab->data.d[2] = edge->b[2] - edge->a.v[2];
        grab->data.kind_e8 = edge->kind_68;
        if (mode == 6) {
            *(SfFepGrabData *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 616) = grab->data;
        }
    }
    return 1;
fail:
    return 0;
}