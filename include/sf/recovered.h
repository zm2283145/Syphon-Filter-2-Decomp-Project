#ifndef SF2_RECOVERED_H
#define SF2_RECOVERED_H

#include <stdint.h>

/* Bounded views of observed PS1 memory. Original type names are unknown. */
typedef uint32_t SfAddress;
typedef struct SfOffset4 { uint32_t word[4]; } SfOffset4;
typedef struct SfAnim {
    uint8_t unknown_00[0x0c];
    SfAddress frame;
    SfAddress bounds;
} SfAnim;
typedef struct SfBounds { uint32_t word[8]; } SfBounds;
typedef struct SfFrame {
    uint8_t unknown_00[0x14];
    uint32_t x_14, y_18, z_1c;
    SfAddress node;
} SfFrame;
typedef struct SfFrameNode {
    uint8_t unknown_00[0x14];
    uint32_t x_14, y_18, z_1c;
    SfAddress parent;
    SfAddress next_sibling;
    SfAddress first_child;
    uint8_t dirty_2c, unknown_2d[3];
} SfFrameNode;
typedef struct SfHog { SfAddress header; } SfHog;
typedef struct SfHogHeader {
    uint8_t unknown_00[4];
    uint32_t block_count;
} SfHogHeader;
typedef struct SfCollisionBoxOwner12 {
    uint32_t opaque_00[2];
    uint32_t pointer_08;
} SfCollisionBoxOwner12;
typedef struct SfCollisionBoxFlags12 {
    uint8_t opaque_00[11];
    uint8_t flags_0b;
} SfCollisionBoxFlags12;
typedef union SfMultiRecord44 {
    uint32_t word[11];
    struct { uint32_t opaque_00; int16_t x,y; uint32_t opaque_08[8],link; } field;
} SfMultiRecord44;
typedef struct SfSpriteMulti {
    int16_t x,y;
    int32_t count;
    uint32_t sprites;
} SfSpriteMulti;
#ifdef SF_PS1_MATCHING
typedef int32_t SfMultiDelta;
#define SF_MULTI_ACCESS(pointer) (pointer)
#define SF_MULTI_SPRITE(pointer) (pointer)
#else
typedef uint32_t SfMultiDelta;
#define SF_MULTI_ACCESS(pointer) ((volatile SfSpriteMulti *)(pointer))
#define SF_MULTI_SPRITE(pointer) ((volatile SfMultiRecord44 *)(pointer))
#endif

/* The PS1 matching path keeps the same 32-bit accesses as the SF1 source. */
#ifdef SF_PS1_MATCHING
#define SF_COBJ_FLAGS(owner) ((SfCollisionBoxFlags12 *)(uintptr_t)((owner)->pointer_08))
#else
void *sf_address_to_pointer(SfAddress address);
#define SF_COBJ_FLAGS(owner) ((SfCollisionBoxFlags12 *)sf_address_to_pointer((owner)->pointer_08))
#endif

typedef signed long long SfLinearWide;
#define SF_LINEAR_PRODUCT(a,b) ((uint32_t)((SfLinearWide)(a)*(SfLinearWide)(b)))
#define SF_LINEAR_READ(p,i) ((p)[i])
#define SF_LINEAR_WRITE(p,i,v) ((p)[i]=(v))

int32_t CobjAddCollisionBoxGobj(SfCollisionBoxOwner12 *owner, uint32_t unused_1,
                                 uint32_t unused_2, uint8_t enable_bit_1,
                                 uint8_t enable_bit_2);
int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner);
int32_t EGSAnimGetBox(const SfAnim *animation, uint32_t reserved, SfBounds *output);
uint32_t EGSHogGetBlockCount(const SfHog *hog);
int32_t EGSMathINT_Solve2LinearEquationsIn2Unknowns(const int32_t *input, uint32_t *output);
uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output);
uint32_t TextComputeChecksum(const uint8_t *text);
void SpriteSetMultiXY(SfSpriteMulti *multi, int32_t x, int32_t y);
int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent);

#endif
