#include "sf/recovered.h"

/* The wrapper supplies the current direction and removes inactive faces afterwards. */
void iCollisionWall_SeparatedOutToFitOnStack(uint8_t **faces, int32_t *count, uint8_t *obj, int32_t *direction)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern uint8_t *D_8012A574, *D_8012AAD0;
    extern const Vec iCollisionZeroVector;
    extern void OuterProduct0(void *, void *, void *);
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define H(p,n) (*(int16_t *)((p)+(n)))
#define STATE PTR(obj,16)
#define FLAGS (*(uint32_t *)(PTR(obj,12)+340))
    /* Include the byte offset of the flag array in the aligned word index. */
#define TEST(n) ({ \
    uint32_t *words = (uint32_t *)STATE; \
    int bit = (n); \
    uint32_t tag = (uintptr_t)words & 3; \
    int word; \
    uint32_t mask; \
    if (tag) { \
        bit += tag << 3; \
        words = (uint32_t *)((uintptr_t)words & ~3u); \
    } \
    word = bit >> 5; \
    mask = 1u << (bit & 31); \
    (words[word] & mask) != 0; \
})
#define DOT_XZ(a,b) { \
    register int vx __asm__("$3") = (a).x; \
    register int nx __asm__("$2") = (b).x; \
    register int x __asm__("$4") = vx * nx; \
    register int z __asm__("$2") = (a).z * (b).z; \
    dot[0] = x + z; \
}
#define NORMALIZE(v) GTEMath_VectorNormal((uint32_t *)&v,(uint32_t *)&v)
#define SIGN(x) ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))
    Vec move, fallback, best, normal;
    int32_t dot[2];
    Vec cross, other;
    uint8_t *info = PTR(PTR(obj,12),344);
    uint8_t *player;
    uint8_t narrow, left, right;
    int limit;
    uint8_t check, alternate, previous, blocked;
    int lowest, i;

    if (obj != D_8012A574 && obj != D_8012AAD0)
        return;
    player = PTR(PTR(obj,32),220);
    narrow = TEST(36);
    left = 0;
    right = 0;
    limit = -3956;
    lowest = 0;
    if (narrow)
        limit = -4033;
    best = iCollisionZeroVector;
    {
        uint8_t *state = STATE;
        register uint32_t tag __asm__("$2") = (uintptr_t)state & 3;
        /* Keep the alignment calculation before the mode load on PsyQ. */
        __asm__ ("" : "=r"(tag) : "0"(tag) : "memory");
        check = 0;
        if (state[12] == 1) {
            uint32_t *words = (uint32_t *)state;
            int bit = 3;
            int word;
            uint32_t mask;
            if (tag) {
                bit += tag << 3;
                words = (uint32_t *)((uintptr_t)words & ~3u);
            }
            word = bit >> 5;
            mask = 1u << (bit & 31);
            if (words[word] & mask)
                check = 1;
        }
    }
    blocked = 0;
    alternate = STATE[12] == 2;
    previous = (FLAGS >> 27) & 1;
    FLAGS &= ~0x02000000;
    FLAGS &= ~0x04000000;
    if ((uint32_t)(STATE[12]-1) >= 2 || TEST(12) || TEST(32) || (W(player,24) & 8))
        return;
    fallback.x = H(player,716);
    fallback.y = H(player,718);
    fallback.z = H(player,720);
    move.x = H(player,708);
    move.y = H(player,710);
    move.z = H(player,712);
    if (!move.x && !move.y && !move.z)
        move = fallback;
    for (i = 0; i < *count; ++i) {
        uint8_t *face = faces[i];
        int y = W(face,72);
        if ((y < 0 ? -y : y) >= 2896)
            continue;
        normal = *(Vec *)(face + 68);
        if (normal.y) {
            normal.y = 0;
            NORMALIZE(normal);
        }
        normal.y = 0;
        NORMALIZE(normal);
        DOT_XZ(move, normal);
        dot[0] /= 4096;
        if (dot[0] < 0) {
            OuterProduct0(&move, &normal, &cross);
            if (cross.y < 0)
                left = 1;
            else if (cross.y > 0)
                right = 1;
            if ((W(face,164) & 4) && !alternate)
                blocked = 1;
            if (dot[0] < lowest) {
                lowest = dot[0];
                best = normal;
            }
            if (dot[0] < 0 && previous && (W(face,164) & 2)) {
                blocked = 1;
                FLAGS |= 0x02000000;
            }
        }
    }
    if (left && right)
        FLAGS |= 0x02000000;
    else if (lowest < limit) {
        if (check && !W(player,472)) {
            DOT_XZ(fallback, best);
            dot[0] /= 4096;
            if (dot[0] < limit)
                FLAGS |= 0x02000000;
        } else
            FLAGS |= 0x02000000;
    }
    if (!(FLAGS & 0x02000000)) {
        OuterProduct0(&move, &best, &cross);
        OuterProduct0(direction, &best, &other);
        if (cross.y && other.y && lowest >= limit) {
            int sign = SIGN(cross.y);
            int otherSign = SIGN(other.y);
            if (sign != otherSign)
                FLAGS |= 0x02000000;
        }
    }
    if (!(FLAGS & 0x02000000)) {
        if (lowest < 0) {
            H(player,700) = best.x;
            H(player,702) = best.y;
            H(player,704) = best.z;
            FLAGS |= 0x04000000;
        }
    } else if (narrow)
        FLAGS &= ~0x02000000;
    else {
        H(player,700) = 0;
        H(player,702) = 0;
        H(player,704) = 0;
        if (W(info,56) != 6 && W(info,56) != 9 && W(info,56) != 10 && blocked) {
            W(info,56) = 6;
            player[529] = 1;
        }
    }
    if (!blocked)
        FLAGS &= ~0x02000000;
#undef PTR
#undef W
#undef H
#undef STATE
#undef FLAGS
#undef TEST
#undef DOT_XZ
#undef NORMALIZE
#undef SIGN
}
