#include "sf/recovered.h"

int EGSFrameCreateNode(uint8_t *frame, uint8_t *parent)
{
    struct matrix { int m[8]; };
    struct node { struct matrix m; int a; int b; int c; unsigned char flag; };
    extern struct matrix gEGSIdentityMatrix;
    extern void EGSFrameAddNode(uint8_t *, uint8_t *);
    struct node *n;
    if (!frame)
        return 24;
    if (*(struct node **)(frame + 32))
        return 1;
    n = (struct node *)EGSMemMalloc(48);
    *(struct node **)(frame + 32) = n;
    if (!n)
        return 3;
    n->m = gEGSIdentityMatrix;
    (*(struct node **)(frame + 32))->a = 0;
    (*(struct node **)(frame + 32))->b = 0;
    (*(struct node **)(frame + 32))->c = 0;
    (*(struct node **)(frame + 32))->flag = 0;
    EGSFrameAddNode(frame, parent);
    return 0;
}
