/* CollisionGobjAddFakeFace (SYPHON.MAP): appends a temporary collision face (built from a 4-vertex
 * face with its normal) to the player's fake-face pool (max 30) and links it into the sector list. */
#include "sf/recovered.h"

void CollisionGobjAddFakeFace(uint8_t *gobj, void *face_, uint8_t *link, uint8_t flags)
{
    typedef struct SfFakeFaceSrc {
        int32_t count;
        int32_t v[4][4];
        int32_t normal[3];
    } SfFakeFaceSrc;
    typedef struct SfFakeAnimFace {
        SfAddress link_00;
        uint8_t *tex_04;
        int16_t *normal_08;
        int16_t normal_0c[4];
        int32_t count_14;
        int16_t *verts_18[4];
    } SfFakeAnimFace;
    typedef struct SfFakeFace {
        struct SfFakeFace *prev_00;
        struct SfFakeFace *next_04;
        SfFakeAnimFace face_08;
    } SfFakeFace;
    typedef struct SfFakeBits {
        uint16_t low : 4;
        uint16_t id : 10;
        uint16_t high : 2;
    } SfFakeBits;
    typedef struct SfFakePool {
        int32_t count;
        SfFakeFace faces[30];
    } SfFakePool;
#define face ((SfFakeFaceSrc *)face_)
#define BIT_ARRAY_SET(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    })
    SfFakePool *pool = (SfFakePool *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 264) + 8056);
    SfFakeFace *fake;
    SfFakeAnimFace *af;
    int32_t i;

    if (pool->count < 30) {
        fake = &pool->faces[pool->count];
        af = &fake->face_08;
        af->count_14 = face->count;
        for (i = 0; i < face->count; i++) {
            af->verts_18[i][0] = face->v[i][0];
            af->verts_18[i][1] = face->v[i][1];
            af->verts_18[i][2] = face->v[i][2];
            af->verts_18[i][3] = 0;
        }
        af->normal_0c[0] = face->normal[0];
        af->normal_0c[1] = face->normal[1];
        af->normal_0c[2] = face->normal[2];
        af->normal_0c[3] = 0;
        af->normal_08 = af->normal_0c;
        *af->tex_04 = flags;
        BIT_ARRAY_SET(&fake->face_08.normal_0c[3], 15);
        if (link) {
            fake->face_08.normal_0c[3] = (fake->face_08.normal_0c[3] & 0xC00F) | (((*(int16_t *)(link + 2) + 1) & 0x3FF) * 16);
        } else {
            ((SfFakeBits *)&fake->face_08.normal_0c[3])->id = 0;
        }
        if (link) {
            fake->face_08.link_00 = *(SfAddress *)(link + 8);
        } else {
            fake->face_08.link_00 = 0;
        }
        fake->prev_00 = 0;
        fake->next_04 = *(SfFakeFace **)(*(uint8_t **)(gobj + 8) + 40);
        *(SfFakeFace **)(*(uint8_t **)(gobj + 8) + 40) = fake;
        if (fake->next_04) {
            fake->next_04->prev_00 = fake;
        }
        pool->count++;
    }
#undef face
#undef BIT_ARRAY_SET
}
