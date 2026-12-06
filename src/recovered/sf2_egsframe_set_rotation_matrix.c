#include "sf/recovered.h"

/* EGSFrameSetRotationMatrix: SYPHON.MAP name. Rotation-only counterpart of EGSFrameSetMatrix: sets a frame's local
 * rotation from a world rotation given relative to 'parent' (0 = world), with the same temporary Y-axis flip of the
 * input. For a hierarchy frame (+32) the rotation is re-expressed relative to the node's own parent with
 * TransposeMatrix (keeping the parent translation) and MulMatrix0, and the node is marked dirty (+44 = 1).
 * Returns 24 for a null frame, otherwise 0. */
int32_t EGSFrameSetRotationMatrix(SfFrame *frame, SfMatrixRotation32View *parent, SfMatrixRotation32View *m)
{
    typedef struct { SfMatrixRotation32View mat; SfMatrixRotation32View *parent; uint8_t pad[8]; uint8_t dirty; } Node;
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
            node->mat.rotation[0] = m->rotation[0];
            ((Node *)frame->node)->mat.rotation[1] = m->rotation[1];
            ((Node *)frame->node)->mat.rotation[2] = m->rotation[2];
            ((Node *)frame->node)->mat.rotation[3] = m->rotation[3];
            ((Node *)frame->node)->mat.rotation[4] = m->rotation[4];
            ((Node *)frame->node)->mat.rotation[5] = m->rotation[5];
            ((Node *)frame->node)->mat.rotation[6] = m->rotation[6];
            ((Node *)frame->node)->mat.rotation[7] = m->rotation[7];
            ((Node *)frame->node)->mat.rotation[8] = m->rotation[8];
        } else if (parent == 0 && node->parent != 0) {
            TransposeMatrix(node->parent, &inv);
            inv.translation[0] = ((Node *)frame->node)->parent->translation[0];
            inv.translation[1] = ((Node *)frame->node)->parent->translation[1];
            inv.translation[2] = ((Node *)frame->node)->parent->translation[2];
            MulMatrix0(&inv, m, (Node *)frame->node);
        } else if (parent != 0 && node->parent == 0) {
            MulMatrix0(parent, m, node);
        } else {
            MulMatrix0(parent, m, &tmp);
            TransposeMatrix(((Node *)frame->node)->parent, &inv);
            inv.translation[0] = ((Node *)frame->node)->parent->translation[0];
            inv.translation[1] = ((Node *)frame->node)->parent->translation[1];
            inv.translation[2] = ((Node *)frame->node)->parent->translation[2];
            MulMatrix0(&inv, &tmp, (Node *)frame->node);
        }
        ((Node *)frame->node)->dirty = 1;
    } else if (parent != 0) {
        MulMatrix0(parent, m, frame);
    } else {
        ((SfMatrixRotation32View *)frame)->rotation[0] = m->rotation[0];
        ((SfMatrixRotation32View *)frame)->rotation[1] = m->rotation[1];
        ((SfMatrixRotation32View *)frame)->rotation[2] = m->rotation[2];
        ((SfMatrixRotation32View *)frame)->rotation[3] = m->rotation[3];
        ((SfMatrixRotation32View *)frame)->rotation[4] = m->rotation[4];
        ((SfMatrixRotation32View *)frame)->rotation[5] = m->rotation[5];
        ((SfMatrixRotation32View *)frame)->rotation[6] = m->rotation[6];
        ((SfMatrixRotation32View *)frame)->rotation[7] = m->rotation[7];
        ((SfMatrixRotation32View *)frame)->rotation[8] = m->rotation[8];
    }
    ret = 0;
    m->rotation[1] = -m->rotation[1];
    m->rotation[3] = -m->rotation[3];
    m->rotation[5] = -m->rotation[5];
    m->rotation[7] = -m->rotation[7];
    m->translation[1] = -m->translation[1];
    return ret;
}