#include "sf/recovered.h"

/* Transform the two face lists in model groups. A vertex marked 0x8000
 * already has an output entry for this group. Indices in the temporary
 * table are measured in four-byte words from the first input vertex. */
void iFacelistTransformEmdGameObjectFaces(uint8_t *obj)
{
    typedef struct {
        int16_t x, y, z, flags;
    } Vertex;
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        int16_t m[9], pad;
        int32_t t[3];
    } Matrix;
    typedef struct {
        uint8_t pad[11];
        uint8_t flags;
        Matrix *matrix;
        int32_t unknown;
        int16_t id;
    } Model;
    typedef struct Face {
        int32_t prev;
        struct Face *next;
        Model *model;
        int32_t texture;
        Vertex *normal;
        int16_t local[4];
        int32_t count;
        Vertex *vertices[1];
    } Face;
    extern void PushMatrix(void), PopMatrix(void);
    extern void SetRotMatrix(Matrix *), SetTransMatrix(Matrix *);
    extern void RotTransSV(Vertex *, Vertex *, int32_t *);
    extern void ApplyRotMatrix(Vertex *, Vec *);
#define BIT_ARRAY_SET(ptr, idx)                                                                         \
    ({                                                                                                  \
        uint32_t *bits_ = (uint32_t *)(ptr);                                                            \
        int32_t index_ = (idx);                                                                         \
        int32_t word_;                                                                                  \
        uint32_t mask_;                                                                                 \
        uint32_t tag_ = (uint32_t)bits_ & 3;                                                            \
        if (tag_) {                                                                                     \
            index_ += tag_ << 3;                                                                        \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u);                                                \
        }                                                                                               \
        word_ = index_ >> 5;                                                                            \
        mask_ = 1 << (index_ & 0x1f);                                                                   \
        bits_[word_] |= mask_;                                                                          \
    })
    struct {
        Matrix m;
        int16_t indices[256];
    } work;
    int32_t flag[2];
    Vec rotated;
    uint8_t *base = *(uint8_t **)(obj + 8);
    Vertex *output = (Vertex *)(*(uint8_t **)(*(uint8_t **)(obj + 32) + 264) + 0x28fc);
    int32_t total;
    uint32_t pass;
    total = 0;
    PushMatrix();
    for (pass = 0; pass < 2; pass++) {
        uint8_t *list = pass ? **(uint8_t ***)(*(uint8_t **)(obj + 32) + 224) + 424 : base;
        Face **head = (Face **)(list + 40);
        Face *f = *head;
        Face *prev = 0;
        while (f) {
            Model *model = f->model;
            if (model) {
                Matrix *src = model->matrix;
                Vertex *start = f->vertices[0];
                int32_t first, used;
                int32_t k;
                Matrix *mat = &work.m;
                /* The two passes through the sign conversion are both
                 * present in retail, including the overwritten stores. */
                work.m.m[0] = src->m[0];
                work.m.m[1] = -src->m[1];
                work.m.m[2] = src->m[2];
                work.m.m[3] = -src->m[3];
                work.m.m[4] = src->m[4];
                work.m.m[5] = -src->m[5];
                work.m.m[6] = src->m[6];
                work.m.m[7] = -src->m[7];
                work.m.m[8] = src->m[8];
                work.m.t[0] = src->t[0];
                work.m.t[1] = -src->t[1];
                work.m.t[2] = src->t[2];
                work.m.m[1] = -work.m.m[1];
                work.m.m[3] = -work.m.m[3];
                work.m.m[5] = -work.m.m[5];
                work.m.m[7] = -work.m.m[7];
                work.m.t[1] = -work.m.t[1];
                SetRotMatrix(mat);
                SetTransMatrix(mat);
                first = total;
                used = 0;
                while (f->model == model) {
                    Model **slot = &f->model;
                    register int32_t count __asm__("$23") = f->count;
                    Vertex *normal = f->normal;
                    Face *next = f->next;
                    Vertex **p;
                    Vertex **vertices = f->vertices;
                    /* Keep the face payload address live across the GTE calls. */
                    __asm__("" : "=r"(slot) : "0"(slot));
                    if (count > 0) {
                        p = vertices;
                        do {
                            if (total >= 255)
                                goto done;
                            if (!((*p)->flags & 0x8000)) {
                                register Vertex *dest __asm__("$5") = output + total;
                                RotTransSV(*p, dest, flag);
                                work.indices[used] = (int32_t *)*p - (int32_t *)start;
                                used++;
                                output[total].flags = (*p)->flags;
                                (*p)->flags |= 0x8000;
                                *p = output + total++;
                            } else {
                                int32_t k;
                                for (k = 0; k < used; k++)
                                    if ((Vertex *)((int32_t *)start + work.indices[k]) == *p)
                                        break;
                                *p = output + (first + k);
                            }
                            __asm__("" : "=r"(count) : "0"(count));
                        } while ((int32_t)++p < (int32_t)(count * 4) + (int32_t)vertices);
                    }
                    ApplyRotMatrix(normal, &rotated);
                    normal->x = rotated.x;
                    normal->y = rotated.y;
                    __asm__ volatile("" : : : "memory");
                    normal->z = *(uint16_t *)&rotated.z;
                    normal->flags = 0;
                    (*(int16_t *)((uint8_t *)slot + 18)) =
                        ((*(int16_t *)((uint8_t *)slot + 18)) & 0xc00f) |
                        ((((model->id & 1023) + 1) & 1023) << 4);
                    {
                        register int16_t *tag __asm__("$3") = (int16_t *)((uint8_t *)slot + 18);
                        if (model->flags & 4)
                            BIT_ARRAY_SET(tag, 14);
                    }
                    if (prev) {
                        prev->next = next;
                        f->next = *head;
                        *head = f;
                    } else
                        prev = f;
                    f = next;
                }
                /* Clear the temporary markers on the original vertices. */
                for (k = 0; k < used; k++) {
                    register int32_t offset __asm__("$3") = work.indices[k] * 4;
                    ((Vertex *)((uintptr_t)start + offset))->flags &= 0x7fff;
                }
            } else {
                prev = f;
                f = f->next;
            }
        }
    }
done:
    PopMatrix();
#undef BIT_ARRAY_SET
}
