#include "sf/recovered.h"

/* EGSFrameRemoveNode: SYPHON.MAP name. Unlinks a frame from its parent's child list (frame node at +32: parent +32,
 * next sibling +36, first child +40, dirty flag +44). Returns 0 on success or when there is nothing to unlink, 43 on a broken link. */
int EGSFrameRemoveNode(uint8_t *frame)
{
    struct node { int m[8]; uint8_t *parent; uint8_t *next; uint8_t *child; unsigned char dirty; };
#define NODE(f) (*(struct node **)((uint8_t *)(f) + 32))
    struct node *pnode;
    struct node *n;
    uint8_t *parent;
    uint8_t *child;
    uint8_t *prev;
    if (!frame)
        return 0;
    if (!NODE(frame))
        return 43;
    parent = NODE(frame)->parent;
    if (!parent)
        return 0;
    pnode = NODE(parent);
    if (!pnode)
        return 43;
    child = pnode->child;
    if (!child)
        return 43;
    if (frame == child) {
        pnode->child = NODE(frame)->next;
    } else {
        goto body;
    test:
        if (child == frame)
            goto done;
    body:
        prev = child;
        n = NODE(prev);
        if (!n)
            return 43;
        child = n->next;
        if (child)
            goto test;
    done:
        n = NODE(prev);
        if (!n)
            return 43;
        if (!n->next)
            return 43;
        n->next = NODE(frame)->next;
    }
    NODE(frame)->parent = 0;
    NODE(frame)->dirty = 1;
    return 0;
#undef NODE
}