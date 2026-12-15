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

int EGSFrameCreate(int **frame)
{
    struct matrix32 { int w[8]; };
    extern struct matrix32 gEGSIdentityMatrix;
    int *created = (int *)EGSMemMalloc(36);
    *frame = created;
    if (created == 0)
        return 3;
    *(struct matrix32 *)created = gEGSIdentityMatrix;
    (*frame)[8] = 0;
    return 0;
}

int EGSFrameCreateWithNode(int *frame, int node)
{
    extern int EGSFrameCreate(int *, int);
    extern int EGSFrameCreateNode(int, int);
    int result;
    if ((result = EGSFrameCreate(frame, node)) != 0)
        return result;
    if ((result = EGSFrameCreateNode(frame[0], node)) != 0)
        return result;
    return 0;
}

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

int EGSFrameAddNode(uint8_t *frame, uint8_t *parent)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern int EGSFrameCreateNode_l(uint8_t *frame, uint8_t *parent) __asm__("EGSFrameCreateNode");
    extern void EGSFrameUpdateNode_l(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    extern void EGSFrameRemoveNode_l(uint8_t *frame) __asm__("EGSFrameRemoveNode");
    extern void EGSFrameSetMatrix_l(uint8_t *frame, int mode, Mat *m) __asm__("EGSFrameSetMatrix");
    Mat mat;
    int err;

    if (frame == 0 && parent == 0) {
        return 24;
    }
    if (parent != 0 && *(uint8_t **)(parent + 32) == 0 && frame != 0
        && (err = EGSFrameCreateNode_l(parent, 0)) != 0) {
        return err;
    }
    if (frame == 0) {
        return 0;
    }
    if (*(uint8_t **)(frame + 32) == 0) {
        if (parent != 0 && (err = EGSFrameCreateNode_l(frame, parent)) != 0) {
            return err;
        }
    } else {
    EGSFrameUpdateNode_l(frame);
    if (*(uint8_t **)(*(uint8_t **)(frame + 32) + 32) != 0) {
        EGSFrameRemoveNode_l(frame);
    }
    *(uint8_t **)(*(uint8_t **)(frame + 32) + 32) = parent;
    if (parent != 0) {
        *(uint8_t **)(*(uint8_t **)(frame + 32) + 36) = *(uint8_t **)(*(uint8_t **)(parent + 32) + 40);
        *(uint8_t **)(*(uint8_t **)(parent + 32) + 40) = frame;
    }
    mat.m[0][0] = ((Mat *)frame)->m[0][0];
    mat.m[0][1] = -((Mat *)frame)->m[0][1];
    mat.m[0][2] = ((Mat *)frame)->m[0][2];
    mat.m[1][0] = -((Mat *)frame)->m[1][0];
    mat.m[1][1] = ((Mat *)frame)->m[1][1];
    mat.m[1][2] = -((Mat *)frame)->m[1][2];
    mat.m[2][0] = ((Mat *)frame)->m[2][0];
    mat.m[2][1] = -((Mat *)frame)->m[2][1];
    mat.m[2][2] = ((Mat *)frame)->m[2][2];
    mat.t[0] = ((Mat *)frame)->t[0];
    mat.t[1] = -((Mat *)frame)->t[1];
    mat.t[2] = ((Mat *)frame)->t[2];
    EGSFrameSetMatrix_l(frame, 0, &mat);
    }
    return 0;
}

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

int32_t EGSFrameUpdateNode(SfFrame *frame)
{
    return iEGSFrameUpdateHierarchyAbove(frame);
}

int32_t EGSFrameGetRotationMatrix(const SfFrame *frame, const SfFrame *relative,
                                   SfMatrixRotation32View *output)
{
    extern SfMatrixRotation32View gEGSIdentityMatrix;
    extern int32_t MulMatrix0();
    if (relative == frame) {
        output->rotation[0] = gEGSIdentityMatrix.rotation[0];
        output->rotation[1] = gEGSIdentityMatrix.rotation[1];
        output->rotation[2] = gEGSIdentityMatrix.rotation[2];
        output->rotation[3] = gEGSIdentityMatrix.rotation[3];
        output->rotation[4] = gEGSIdentityMatrix.rotation[4];
        output->rotation[5] = gEGSIdentityMatrix.rotation[5];
        output->rotation[6] = gEGSIdentityMatrix.rotation[6];
        output->rotation[7] = gEGSIdentityMatrix.rotation[7];
        output->rotation[8] = gEGSIdentityMatrix.rotation[8];
    } else if (relative == 0) {
        output->rotation[0] = ((SfMatrixRotation32View *)frame)->rotation[0];
        output->rotation[1] = ((SfMatrixRotation32View *)frame)->rotation[1];
        output->rotation[2] = ((SfMatrixRotation32View *)frame)->rotation[2];
        output->rotation[3] = ((SfMatrixRotation32View *)frame)->rotation[3];
        output->rotation[4] = ((SfMatrixRotation32View *)frame)->rotation[4];
        output->rotation[5] = ((SfMatrixRotation32View *)frame)->rotation[5];
        output->rotation[6] = ((SfMatrixRotation32View *)frame)->rotation[6];
        output->rotation[7] = ((SfMatrixRotation32View *)frame)->rotation[7];
        output->rotation[8] = ((SfMatrixRotation32View *)frame)->rotation[8];
    } else if (frame == 0) {
        TransposeMatrix((const uint8_t *)relative, (uint8_t *)output);
        output->translation[0] = ((SfMatrixRotation32View *)relative)->translation[0];
        output->translation[1] = ((SfMatrixRotation32View *)relative)->translation[1];
        output->translation[2] = ((SfMatrixRotation32View *)relative)->translation[2];
    } else {
        SfMatrixRotation32View inverse;
        TransposeMatrix((const uint8_t *)relative, (uint8_t *)&inverse);
        inverse.translation[0] = ((SfMatrixRotation32View *)relative)->translation[0];
        inverse.translation[1] = ((SfMatrixRotation32View *)relative)->translation[1];
        inverse.translation[2] = ((SfMatrixRotation32View *)relative)->translation[2];
        MulMatrix0(&inverse, frame, output);
    }
    output->translation[0] = 0;
    output->translation[1] = 0;
    output->translation[2] = 0;
    output->rotation[1] = (uint16_t)(0u - output->rotation[1]);
    output->rotation[3] = (uint16_t)(0u - output->rotation[3]);
    output->rotation[5] = (uint16_t)(0u - output->rotation[5]);
    output->rotation[7] = (uint16_t)(0u - output->rotation[7]);
    output->translation[1] = 0u - output->translation[1];
    return 0;
}

int32_t EGSFrameGetMatrix(const SfFrame *frame, const SfFrame *relative,
                          SfMatrixTranslation32View *output)
{
    extern SfMatrixTranslation32View gEGSIdentityMatrix;
    extern void CompMatrixLV(SfMatrixTranslation32View *, const SfFrame *, SfMatrixTranslation32View *);
    SfMatrixTranslation32View inverse;

    if (relative == frame) {
        *output = gEGSIdentityMatrix;
    } else if (relative == 0) {
        *output = *(const SfMatrixTranslation32View *)frame;
    } else if (frame == 0) {
        EGSMath_MatrixInvert((const SfMatrixTranslation32View *)relative, output);
    } else {
        EGSMath_MatrixInvert((const SfMatrixTranslation32View *)relative, &inverse);
        CompMatrixLV(&inverse, frame, output);
    }
    ((int16_t *)output)[1] = -((int16_t *)output)[1];
    ((int16_t *)output)[3] = -((int16_t *)output)[3];
    ((int16_t *)output)[5] = -((int16_t *)output)[5];
    ((int16_t *)output)[7] = -((int16_t *)output)[7];
    ((int32_t *)output)[6] = -((int32_t *)output)[6];
    return 0;
}

/* EGSFrameRotateYXZ: SYPHON.MAP name (ported from the SF3 main-a match). Applies a YXZ angle rotation (RotMatrixYXZ of the angles, built as an
 * SVECTOR inside an inline helper) to the frame's rotation matrix relative to 'reference' (MulMatrix0), sets it
 * back if it could be read, then re-orthonormalizes the frame. Returns the get/set result.
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. The compound literal zero-fills its
 * temporary with memset. */
typedef struct { int16_t vx, vy, vz, pad; } SfRotYXZAngles; typedef struct { int16_t rotation[9]; int16_t pad; int32_t translation[3]; } SfRotYXZMatrix; extern void *RotMatrixYXZ(SfRotYXZAngles *r, SfRotYXZMatrix *m); extern void *MulMatrix0(void *a, void *b, void *c); extern int32_t EGSFrameSetRotationMatrix(void *frame, void *reference, SfRotYXZMatrix *m); extern int32_t EGSFrameRotationMatrixOrthonormalize(void *frame); static inline void sfRotYXZFromAngles(int32_t *a, SfRotYXZMatrix *m) { SfRotYXZAngles rot; rot = (SfRotYXZAngles){ a[0], a[1], a[2] }; RotMatrixYXZ(&rot, m); } int32_t EGSFrameRotateYXZ(SfFrame *frame, SfFrame *reference, const void *rotation)
{
    SfRotYXZMatrix current;
    SfRotYXZMatrix rot;
    int32_t result;

    result = EGSFrameGetRotationMatrix(frame, reference, (SfMatrixRotation32View *)&current);
    sfRotYXZFromAngles((int32_t *)rotation, &rot);
    MulMatrix0(&rot, &current, &current);
    if (result == 0)
        result = EGSFrameSetRotationMatrix(frame, reference, &current);
    EGSFrameRotationMatrixOrthonormalize(frame);
    return result;
}

int32_t EGSFrameRotateLocalYXZ(SfFrame *frame, const void *rotation)
{
    return EGSFrameRotateYXZ(frame, frame, rotation);
}

int32_t EGSFrameSetRotationParentYXZ(void *frame, void *value)
{
#define FRAME_NODE(f) (*(uint8_t **)((uint8_t *)(f) + 32))
#define NODE_PARENT(n) (*(void **)((n) + 32))
    extern int32_t EGSFrameSetRotationYXZ(void *frame, void *parent, void *value);
    extern int32_t EGSFrameSetRotationMatrix(void *frame, void *parent, void *value);
    extern int32_t EGSFrameSetPosition_l(void *frame, void *parent, void *value) __asm__("EGSFrameSetPosition");
    if (FRAME_NODE(frame) != 0)
        return EGSFrameSetRotationYXZ(frame, NODE_PARENT(FRAME_NODE(frame)), value);
    else
        return EGSFrameSetRotationYXZ(frame, 0, value);
}

int EGSFrameSetRotationYXZ(void *frame, int flags, void *rotation_arg)
{
    typedef struct { int16_t m[3][3]; int32_t t[3]; } MATRIX;
    typedef struct { int16_t vx, vy, vz, pad; } SVECTOR;
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    extern int EGSFrameGetRotationMatrix_l(void *frame, int flags, MATRIX *m) __asm__("EGSFrameGetRotationMatrix");
    extern int EGSFrameSetRotationMatrix(void *frame, int flags, MATRIX *m);
    extern void EGSFrameRotationMatrixOrthonormalize(void *frame);
    extern void *memset(void *dst, int c, unsigned int n);
    extern MATRIX *RotMatrixYXZ(SVECTOR *r, MATRIX *m);
    extern MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
    VECTOR *rotation = rotation_arg;
    MATRIX m;
    SVECTOR angles;
    SVECTOR r;

    memset(&r, 0, sizeof(r));
    r.vx = rotation->vx;
    r.vy = rotation->vy;
    r.vz = rotation->vz;
    angles = r;
    {
        MATRIX *pm = &m;

        RotMatrixYXZ(&angles, pm);
        return EGSFrameSetRotationMatrix(frame, flags, pm);
    }
}

int32_t EGSFrameSetRotationMatrixParent(void *frame, void *value)
{
#define FRAME_NODE(f) (*(uint8_t **)((uint8_t *)(f) + 32))
#define NODE_PARENT(n) (*(void **)((n) + 32))
    extern int32_t EGSFrameSetRotationYXZ(void *frame, void *parent, void *value);
    extern int32_t EGSFrameSetRotationMatrix(void *frame, void *parent, void *value);
    extern int32_t EGSFrameSetPosition_l(void *frame, void *parent, void *value) __asm__("EGSFrameSetPosition");
    if (FRAME_NODE(frame) != 0)
        return EGSFrameSetRotationMatrix(frame, NODE_PARENT(FRAME_NODE(frame)), value);
    else
        return EGSFrameSetRotationMatrix(frame, 0, value);
}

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

int32_t EGSFrameSetMatrixParent(SfFrame *frame, void * value)
{
    if (frame->node != 0)
        return EGSFrameSetMatrix(frame, (void *)(uintptr_t)(((SfFrameNode *)(uintptr_t)frame->node)->parent), value);
    else
        return EGSFrameSetMatrix(frame, 0, value);
}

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

int EGSFrameRotationMatrixOrthonormalize(char *frame)
{
    extern void MatrixNormal_0(char *, char *);
    if (frame == 0)
        return 24;
    if (*(char **)(frame + 0x20)) {
        MatrixNormal_0(*(char **)(frame + 0x20), *(char **)(frame + 0x20));
        *(*(char **)(frame + 0x20) + 0x2c) = 1;
    } else {
        MatrixNormal_0(frame, frame);
    }
    return 0;
}

int32_t EGSFrameGetOrientation(const SfFrame *frame, const SfFrame *relative,
                                SfVector3Words12 *orientation)
{
    SfMatrixRotation32View matrix;
    int32_t result = EGSFrameGetRotationMatrix(frame, relative, &matrix);

    orientation->word[0] = (uint32_t)(int32_t)(int16_t)matrix.rotation[2];
    orientation->word[1] = (uint32_t)(int32_t)(int16_t)matrix.rotation[5];
    orientation->word[2] = (uint32_t)(int32_t)(int16_t)matrix.rotation[8];
    return result;
}

int32_t EGSFrameGetPosition(const SfFrame *frame, const SfFrame *relative,
                            uint32_t *output)
{
    if (relative == frame) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
    } else if (relative == 0) {
        output[0] = frame->x_14;
        output[1] = frame->y_18;
        output[2] = frame->z_1c;
    } else if (frame == 0) {
        SfMatrixTranslation32View inverse;

        EGSMath_MatrixInvert((const SfMatrixTranslation32View *)relative, &inverse);
        output[0] = inverse.translation.word[0];
        output[1] = inverse.translation.word[1];
        output[2] = inverse.translation.word[2];
    } else {
        SfMatrixTranslation32View inverse;

        output[0] = frame->x_14;
        output[1] = frame->y_18;
        output[2] = frame->z_1c;
        EGSMath_MatrixInvert((const SfMatrixTranslation32View *)relative, &inverse);
        ApplyMatrixLV((const uint8_t *)&inverse, output, output);
        output[0] += inverse.translation.word[0];
        output[1] += inverse.translation.word[1];
        output[2] += inverse.translation.word[2];
    }
    output[1] = 0u - output[1];
    return 0;
}

int32_t EGSFrameSetPosition(SfFrame *frame, const SfFrame *relative,
                            const uint32_t *position)
{
    int32_t result;

    if (frame->node != 0) {
        SfVector3Words12 local;

        result = EGSFrameTransformPoint(position, relative,
            (const SfFrame *)(uintptr_t)
                ((const SfFrameNode *)(uintptr_t)frame->node)->parent,
            local.word);
        local.word[1] = 0u - local.word[1];
        ((SfMatrixTranslation32View *)(uintptr_t)frame->node)->translation.word[0] = local.word[0];
        ((SfMatrixTranslation32View *)(uintptr_t)frame->node)->translation.word[1] = local.word[1];
        ((SfMatrixTranslation32View *)(uintptr_t)frame->node)->translation.word[2] = local.word[2];
        ((uint8_t *)(uintptr_t)frame->node)[0x2c] = 1;
    } else {
        SfVector3Words12 local;

        result = EGSFrameTransformPoint(position, relative, 0, local.word);
        local.word[1] = 0u - local.word[1];
        ((SfMatrixTranslation32View *)frame)->translation.word[0] = local.word[0];
        ((SfMatrixTranslation32View *)frame)->translation.word[1] = local.word[1];
        ((SfMatrixTranslation32View *)frame)->translation.word[2] = local.word[2];
    }
    return result;
}

int32_t EGSFrameSetPositionParent(void *frame, void *value)
{
#define FRAME_NODE(f) (*(uint8_t **)((uint8_t *)(f) + 32))
#define NODE_PARENT(n) (*(void **)((n) + 32))
    extern int32_t EGSFrameSetRotationYXZ(void *frame, void *parent, void *value);
    extern int32_t EGSFrameSetRotationMatrix(void *frame, void *parent, void *value);
    extern int32_t EGSFrameSetPosition_l(void *frame, void *parent, void *value) __asm__("EGSFrameSetPosition");
    if (FRAME_NODE(frame) != 0)
        return EGSFrameSetPosition_l(frame, NODE_PARENT(FRAME_NODE(frame)), value);
    else
        return EGSFrameSetPosition_l(frame, 0, value);
}

int32_t EGSFrameGetLocalZ(const SfFrame *frame, const SfFrame *relative,
                           SfVector3Words12 *output)
{
    SfMatrixRotation32View matrix;

    EGSFrameGetRotationMatrix(frame, relative, &matrix);
    output->word[0] = (int16_t)matrix.rotation[2];
    output->word[1] = (int16_t)matrix.rotation[5];
    output->word[2] = (int16_t)matrix.rotation[8];
    return 0;
}

int32_t EGSFrameGetLocalAxes(const SfFrame *frame, const SfFrame *relative,
                              SfVector3Words12 *x, SfVector3Words12 *y,
                              SfVector3Words12 *z)
{
    SfMatrixRotation32View matrix;

    EGSFrameGetRotationMatrix(frame, relative, &matrix);
    x->word[0] = (int16_t)matrix.rotation[0];
    x->word[1] = (int16_t)matrix.rotation[3];
    x->word[2] = (int16_t)matrix.rotation[6];
    y->word[0] = (int16_t)matrix.rotation[1];
    y->word[1] = (int16_t)matrix.rotation[4];
    y->word[2] = (int16_t)matrix.rotation[7];
    z->word[0] = (int16_t)matrix.rotation[2];
    z->word[1] = (int16_t)matrix.rotation[5];
    z->word[2] = (int16_t)matrix.rotation[8];
    return 0;
}

void EGSFrameSetLocalAxes(int frame, int relative, int *x, int *y, int *z)
{
    extern void EGSFrameSetRotationMatrix(int, int, short *);
    short m[16];
    m[0] = x[0];
    m[3] = x[1];
    m[6] = x[2];
    m[1] = y[0];
    m[4] = y[1];
    m[7] = y[2];
    m[2] = z[0];
    m[5] = z[1];
    m[8] = z[2];
    EGSFrameSetRotationMatrix(frame, relative, m);
}

/* EGSFrameSetOrientation: SYPHON.MAP name (ported from the SF3 main-a match). Builds a rotation matrix whose third column is the unit direction, first
 * column the horizontal perpendicular (z, 0, -x) (or +Z when vertical) and second their cross product, applies an
 * optional roll about Z (RotMatrixYXZ through a by-value SVECTOR helper) and sets it as the frame's rotation
 * (EGSFrameSetRotationMatrix). Returns 1 for a null frame/direction or a zero vector.
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. The compound literal zero-fills its
 * temporary with memset. */
typedef struct { int32_t vx, vy, vz, pad; } SfOrientVec; typedef struct { int16_t vx, vy, vz, pad; } SfOrientAngles; typedef struct { int16_t rotation[9]; int16_t pad; int32_t translation[3]; } SfOrientMatrix; extern void *RotMatrixYXZ(SfOrientAngles *r, SfOrientMatrix *m); extern void OuterProduct12(void *a, void *b, void *c); extern void *MulMatrix0(void *a, void *b, void *c); extern int32_t EGSFrameSetRotationMatrix(void *frame, void *parent, SfOrientMatrix *m); static inline void sfOrientRotYXZ(SfOrientVec *a, SfOrientMatrix *m) { SfOrientAngles rot; rot = (SfOrientAngles){ a->vx, a->vy, a->vz }; RotMatrixYXZ(&rot, m); } int32_t EGSFrameSetOrientation(void *frame, void *relative, SfOrientVec *direction, int32_t roll)
{
    SfOrientVec up;
    SfOrientVec side;
    SfOrientVec dir;
    SfOrientMatrix m;
    SfOrientMatrix rotation;
    SfOrientVec angles;

    if (frame == 0 || direction == 0
        || (direction->vx == 0 && direction->vy == 0 && direction->vz == 0) == 1)
        return 1;
    GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)&dir);
    up.vx = dir.vz;
    up.vy = 0;
    up.vz = -dir.vx;
    if ((up.vx == 0 && up.vy == 0 && up.vz == 0) == 1)
        up.vz = 4096;
    GTEMath_VectorNormal((uint32_t *)&up, (uint32_t *)&up);
    OuterProduct12(&dir, &up, &side);
    m.rotation[0] = up.vx;
    m.rotation[3] = up.vy;
    m.rotation[6] = up.vz;
    m.rotation[1] = side.vx;
    m.rotation[4] = side.vy;
    m.rotation[7] = side.vz;
    m.rotation[2] = dir.vx;
    m.rotation[5] = dir.vy;
    m.rotation[8] = dir.vz;
    if (roll != 0) {
        angles.vx = 0;
        angles.vy = 0;
        angles.vz = roll;
        sfOrientRotYXZ(&angles, &rotation);
        MulMatrix0(&m, &rotation, &m);
    }
    return EGSFrameSetRotationMatrix(frame, relative, &m);
}

int EGSFrameLookAtPoint(int frame, int relative, int *point, int up)
{
    extern int EGSFrameSetOrientation(int, int, int *, int);
    int position[4];
    int direction[4];
    int result = EGSFrameGetPosition((void *)frame, (void *)relative, (void *)position);
    direction[0] = point[0] - position[0];
    direction[1] = point[1] - position[1];
    direction[2] = point[2] - position[2];
    if (result == 0)
        result = EGSFrameSetOrientation(frame, relative, direction, up);
    return result;
}

int32_t EGSFrameTransformPoint(const uint32_t *vector, const SfFrame *frame,
                               const SfFrame *relative, uint32_t *output)
{
    SfMatrixTranslation32View matrix;
    int32_t result = EGSFrameGetMatrix(frame, relative, &matrix);

    ApplyMatrixLV((const uint8_t *)&matrix, vector, output);
    output[0] += matrix.translation.word[0];
    output[1] += matrix.translation.word[1];
    output[2] += matrix.translation.word[2];
    return result;
}

int32_t EGSFrameTransformVector(const uint32_t *vector, const SfFrame *frame,
                                const SfFrame *relative, uint32_t *output)
{
    SfMatrixRotation32View matrix;
    int32_t result = EGSFrameGetRotationMatrix(frame, relative, &matrix);

    ApplyMatrixLV((const uint8_t *)&matrix, vector, output);
    return result;
}
