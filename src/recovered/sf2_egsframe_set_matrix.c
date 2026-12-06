#include "sf/recovered.h"

/* EGSFrameSetMatrix: SYPHON.MAP name. Sets a frame's local matrix from a world matrix given relative to 'parent'
 * (0 = world). The matrix is temporarily converted to the engine's Y-down convention (rotation terms 1,3,5,7 and
 * translation Y negated) and restored before returning. For a hierarchy frame (+32) the matrix is re-expressed
 * relative to the node's own parent (node +32) with EGSMath_MatrixInvert/CompMatrixLV and the node marked dirty
 * (+44 = 1). Returns 24 for a null frame, otherwise 0. */
int32_t EGSFrameSetMatrix(SfFrame *frame, SfMatrixRotation32View *parent, SfMatrixRotation32View *m)
{
    typedef struct { SfMatrixRotation32View mat; SfMatrixRotation32View *parent; uint8_t pad[8]; uint8_t dirty; } Node;
    extern void CompMatrixLV(void *a, void *b, void *out);
    SfMatrixRotation32View inv;
    SfMatrixRotation32View tmp;
    Node *node;
    int32_t ret;

    if (frame == 0)
        return 24;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = -m->translation[1];
    node = (Node *)frame->node;
    if (node != 0) {
        if (parent == node->parent) {
            node->mat = *m;
        } else if (parent == 0 && node->parent != 0) {
            EGSMath_MatrixInvert(node->parent, &inv);
            CompMatrixLV(&inv, m, (Node *)frame->node);
        } else if (parent != 0 && node->parent == 0) {
            CompMatrixLV(parent, m, node);
        } else {
            CompMatrixLV(parent, m, &tmp);
            EGSMath_MatrixInvert(((Node *)frame->node)->parent, &inv);
            CompMatrixLV(&inv, &tmp, (Node *)frame->node);
        }
        ((Node *)frame->node)->dirty = 1;
    } else if (parent != 0) {
        CompMatrixLV(parent, m, frame);
    } else {
        *(SfMatrixRotation32View *)frame = *m;
    }
    ret = 0;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = -m->translation[1];
    return ret;
}