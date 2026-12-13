#include "sf/recovered.h"

void GobjCollideLoop(uint8_t *input)
{
#define I16(p, n) (*(int16_t *)((uint8_t *)(p) + (n)))
#define U16(p, n) (*(uint16_t *)((uint8_t *)(p) + (n)))
#define I32(p, n) (*(int32_t *)((uint8_t *)(p) + (n)))
#define U32(p, n) (*(uint32_t *)((uint8_t *)(p) + (n)))
#define PTR(p, n) (*(uint8_t **)((uint8_t *)(p) + (n)))
#define TEST(state, n)                                                                                       \
    ({                                                                                                       \
        uint32_t *words = (uint32_t *)(state);                                                               \
        int bit = (n);                                                                                       \
        uint32_t tag = (uintptr_t)words & 3;                                                                 \
        int word;                                                                                            \
        uint32_t bits;                                                                                       \
        register uint32_t mask __asm__("$3");                                                                \
        if (tag) {                                                                                           \
            bit += tag << 3;                                                                                 \
            words = (uint32_t *)((uintptr_t)words & ~3u);                                                    \
        }                                                                                                    \
        word = bit >> 5;                                                                                     \
        bit &= 31;                                                                                           \
        bits = words[word];                                                                                  \
        __asm__ volatile("" : : "r"(bits));                                                                  \
        one = 1;                                                                                             \
        mask = one << bit;                                                                                   \
        (bits & mask) != 0;                                                                                  \
    })
#define POINT(out, frame)                                                                                    \
    do {                                                                                                     \
        uint8_t *point_frame = (frame);                                                                      \
        int32_t y, z;                                                                                        \
        (out).x = I32(point_frame, 20);                                                                      \
        y = I32(point_frame, 24);                                                                            \
        (out).y = y;                                                                                         \
        z = I32(point_frame, 28);                                                                            \
        (out).y = -y;                                                                                        \
        (out).z = z;                                                                                         \
    } while (0)
    typedef struct {
        int32_t x, y, z;
        uint32_t spare;
    } ContactPoint;
    typedef union {
        ContactPoint halves[2];
        int32_t bounds[8];
    } ContactBox;
    typedef struct {
        int16_t rotation[10];
        int32_t x, y, z;
    } ContactFrame;
    extern void GsSetProjection(int32_t);
    extern void EGSDisplaySetAlternateViewpoint(ContactFrame *);
    extern void InitBxv(uint8_t *);
    extern void UpdateContact(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);
    extern int32_t ParticleFireGetRadius(int32_t);
    extern uint8_t CollisionHumanSphere2Cylinder(uint8_t *, int32_t, int32_t, uint8_t *);
    extern uint8_t CollisionHumanSphere2Box(uint8_t *, int32_t, int32_t, uint8_t *);
    extern uint8_t *contactList, *specialModel;
    extern uint16_t specialContact;
    extern ContactFrame contactFrame;
    extern int32_t contactMode;
    extern void *contactScratch, *contactModeBase;
    extern uint8_t contactScratchBase[];
    extern int32_t contactRayX, contactRayY, contactRayZ;
    extern int32_t contactDirX, contactDirY, contactDirZ;
    extern uint8_t *contactObjectInfo;
    extern uint8_t contactClassParams[];
    extern unsigned int D_8011F1DC[2];
    extern ContactBox contactReplacementBounds;
    struct {
        ContactPoint origin, position;
        ContactBox saved, replacement;
        uint8_t *owner_model;
    } scratch;
    register uint8_t *object __asm__("$23") = input;
    register uint8_t *node __asm__("$22");
    register uint32_t kind;
    register uint32_t grow;
    uint8_t *model;
    uint8_t *other;
    uint8_t *radius;
    register ContactBox *box;
    register uint32_t flags;
    register uint8_t *physics __asm__("$3");
    register uint8_t *owner __asm__("$9");
    register uint32_t one __asm__("$9");
    register uint8_t *info;
    register uint32_t replace __asm__("$8");
    uint32_t saved_replace;
    uint32_t mode;
    int32_t hit, active;
    uint32_t status;

    __asm__("" : "=r"(object) : "0"(object));
    physics = PTR(object, 12);
    node = contactList;
    owner = PTR(object, 8);
    status = U32(physics, 340);
    scratch.owner_model = owner;
    U32(physics, 340) = status & 0xdfffffffU;
    I32(PTR(PTR(object, 32), 264), 3040) = 0;
    GsSetProjection(50);
    POINT(scratch.origin, PTR(PTR(object, 8), 12));
    physics = PTR(object, 12);
    owner = scratch.owner_model;
    __asm__("" : "=r"(owner), "=r"(physics) : "0"(owner), "1"(physics));
    scratch.origin.x = I16(physics, 264);
    scratch.origin.y = I16(physics, 266);
    scratch.origin.z = I16(physics, 268);
    contactFrame = *(ContactFrame *)PTR(owner, 12);
    contactFrame.y = -17 - scratch.origin.y;
    EGSDisplaySetAlternateViewpoint(&contactFrame);
    {
        register uint8_t *base __asm__("$2") = contactScratchBase;
        int32_t *address = &contactMode;
        __asm__("" : "=r"(address) : "0"(address));
        contactScratch = base;
        *address = 3;
        contactModeBase = (void *)((uintptr_t)address - 8u);
    }
    {
        int32_t dx, dy, dz;
        dx = contactFrame.rotation[2];
        contactRayX = contactFrame.x;
        dy = contactFrame.rotation[5];
        contactRayY = contactFrame.y;
        contactRayZ = contactFrame.z;
        dz = contactFrame.rotation[8];
        __asm__ volatile("" : : "r"(dx));
        contactRayY = -contactRayY;
        contactDirX = dx;
        contactDirY = dy;
        contactDirZ = dz;
        contactDirY = -dy;
    }

    while (node) {
        uint8_t local_flags;
        int32_t *from, *to;
        model = PTR(node, 0);
        owner = scratch.owner_model;
        local_flags = model[11];
        box = (ContactBox *)PTR(model, 16);
        flags = local_flags;
        radius = (uint8_t *)box + 48;
        if (model == owner)
            goto next;
        __asm__("" : "=r"(box) : "0"(box));
        if (!(flags & 6))
            goto next;
        if ((U32(box, 40) & 0x01000000) && (local_flags & 0x40))
            goto next;
        if (I32(radius, 68) == -1)
            InitBxv(PTR(model, 16));
        owner = scratch.owner_model;
        POINT(scratch.origin, PTR(owner, 12));
        {
            uint8_t *frame = PTR(model, 12);
            int32_t y, z;
            from = &scratch.origin.x;
            to = &scratch.position.x;
            scratch.position.x = I32(frame, 20);
            y = I32(frame, 24);
            scratch.position.y = y;
            z = I32(frame, 28);
            scratch.position.y = -y;
            scratch.position.z = z;
        }
        if (GetFuzzyDistancePoint2Point(from, to) > I16(radius, 10) + 344)
            goto next;
        other = (uint8_t *)(uintptr_t)gGobjArray[U16(model, 20) & 1023];
        {
            uintptr_t index;
            uintptr_t table;
            uintptr_t sum;
            index = (uintptr_t)(I16(other, 2) * 76);
            table = (uintptr_t)contactObjectInfo;
            sum = index + table;
            info = (uint8_t *)sum;
        }
        kind = info[42];
        if (flags & 2) {
            mode = other[38];
            {
                register uint32_t swap __asm__("$3") = mode - 1 < 2;
                uint32_t expand = mode == 13;
                __asm__("" : "=r"(swap), "=r"(expand) : "0"(swap), "1"(expand));
                grow = expand;
                replace = swap;
                __asm__("" : "=r"(grow) : "0"(grow));
            }
            if ((uint8_t)grow) {
                box->bounds[4] += 16;
                box->bounds[6] += 16;
                box->bounds[0] -= 16;
                box->bounds[2] -= 16;
            } else if ((uint8_t)replace) {
                uint8_t *form = PTR(contactClassParams, (U16(info, 36) & 63) * 36);
                scratch.replacement.halves[0] = contactReplacementBounds.halves[0];
                scratch.replacement.halves[1] = contactReplacementBounds.halves[1];
                scratch.saved = *box;
                *box = scratch.replacement;
                if (form) {
                    if (TEST(U32(other, 16), 8))
                        box->bounds[6] = I16(PTR(form, 32), 18) + 16;
                }
            }
            active = 0;
            if (TEST(D_8011F1DC, other[38]) || kind == 117)
                active = 1;
            {
                register uint32_t restore __asm__("$17") = (uint8_t)replace;
                __asm__("" : "=r"(restore) : "0"(restore));
                UpdateContact(other, object, flags & 4, active, restore);
                saved_replace = restore;
            }
            if ((uint8_t)grow) {
                box->bounds[4] -= 16;
                box->bounds[6] -= 16;
                box->bounds[0] += 16;
                box->bounds[2] += 16;
            } else if (saved_replace) {
                *box = scratch.saved;
            }
            if ((uint8_t)grow) {
                if (model == specialModel) {
                    register int set __asm__("$9") = 1;
                    specialContact = set;
                } else {
                    register uint8_t set __asm__("$9") = 1;
                    model[22] = set;
                }
            }
        }
        if ((flags & 4) && (!(flags & 2) || kind == 43)) {
            if (kind - 26 < 2 || kind - 28 < 2) {
                int32_t radius = ParticleFireGetRadius(I16(other, 2));
                hit = CollisionHumanSphere2Cylinder(object, 24, radius, other);
            } else {
                hit = CollisionHumanSphere2Box(object, 24, 0, other);
            }
            if ((uint8_t)hit)
                SysPostMessage(24, 1, I16(object, 2), I16(other, 2), 0, 0, 0, 0);
        }
        if (other[38] == 12 && CollisionHumanSphere2Box(object, 48, 64, other))
            U32(PTR(object, 12), 340) |= 0x20000000U;
    next:
        node = PTR(node, 8);
    }
#undef TEST
#undef POINT
#undef PTR
#undef U32
#undef I32
#undef U16
#undef I16
}
