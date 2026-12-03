#include "sf/recovered.h"

int32_t iEGSFrameUpdateHierarchyAbove(SfFrame *frame)
{
    struct m32 { int w[8]; };
    extern void CompMatrixLV(SfFrame *, SfFrameNode *, SfFrame *);
    SfFrameNode *node;
    SfFrame *parent;
    SfFrame *child;
    int32_t result;

    if (frame == 0) {
        return 24;
    }
    node = (SfFrameNode *)frame->node;
    if (node == 0) {
        return 43;
    }
    parent = (SfFrame *)node->parent;
    if (parent != 0) {
        result = iEGSFrameUpdateHierarchyAbove(parent);
        if (result != 0) {
            return result;
        }
        if (((SfFrameNode *)frame->node)->dirty_2c == 1) {
            CompMatrixLV(parent, (SfFrameNode *)frame->node, frame);
        }
    } else if (node->dirty_2c == 1) {
        *(struct m32 *)frame = *(struct m32 *)node;
    }
    ((SfFrameNode *)frame->node)->dirty_2c = 0;
    child = (SfFrame *)((SfFrameNode *)frame->node)->first_child;
    while (child != 0) {
        if (child->node == 0) {
            return 43;
        }
        ((SfFrameNode *)child->node)->dirty_2c = 1;
        child = (SfFrame *)((SfFrameNode *)child->node)->next_sibling;
    }
    return 0;
}
