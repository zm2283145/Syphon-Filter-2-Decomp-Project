#include "sf/recovered.h"

/* iFaceListAddCollisionBox (SF2 retail MAIN 0x8009B180, 3640 bytes; SYPHON.MAP name, prototype 0x80099450). Fresh C from the retail disassembly; no SF1/SF3 matched counterpart (SF3 has the same-size routine unmatched). */

/* iFaceListAddCollisionBox: Adds a collision box for a game object to the object's face list (at most 14 boxes, table at object->[32]->[264] + 3040): takes the model box (Y flipped, min/max Y swapped through the inlined iCollisionSwap) or, for human states 1/2, iFaceListCalculateHumanBox; builds the gobj matrix with the Y row/column negated, its transposed axes, and the eighteen EGSMathFIXMul axis*extent products; then either (simple == 0) the eight corners from corner + i*dx + j*dy + k*dz and the six face normals straight from the axes, or (simple != 0) eight hand-placed corners and AnimFaceCalculateUnitNormal on each face; finally each face gets its gobj index (bits 4..13), bit 14 = set, the mark byte (255 when mirror and ny >= 2896), Y-flipped vertices/normal, and AddFaceToFaceList. KEYS: --expand-div (div-by-zero break of the inlined swap); separate x/y/z vertex-loop counters; corner and box sums written vector-wise; '*= -1' flips (lh); inline merge setter for the gobj index and an inline set/clear helper for bit 14 (address evaluated once). */
typedef struct SfFlSVec { int16_t x, y, z, pad; } SfFlSVec; typedef struct SfFlVec { int32_t x, y, z, pad; } SfFlVec; typedef struct SfFlFace { int32_t w0; uint8_t *mark; SfFlSVec *normalp; int16_t nx, ny, nz; uint16_t flags; int32_t count; SfFlSVec *v[4]; } SfFlFace; typedef struct SfFlBoxFace { uint8_t pad00[8]; SfFlFace face; } SfFlBoxFace; typedef struct SfFlTable { int32_t count; SfFlBoxFace faces[14][3][2]; SfFlSVec verts[14][2][2][2]; } SfFlTable; typedef struct SfFlMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfFlMatrix; static inline void SfFlBitAssign(uint16_t *flags, int32_t index, uint8_t on) { if (on) { uint32_t *bits = (uint32_t *)flags; int32_t bit = index; int32_t word; uint32_t mask; uint32_t tag = (uint32_t)bits & 3; if (tag) { bit += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = bit >> 5; mask = 1 << (bit & 0x1f); bits[word] |= mask; } else { uint32_t *bits = (uint32_t *)flags; int32_t bit = index; int32_t word; uint32_t mask; uint32_t tag = (uint32_t)bits & 3; if (tag) { bit += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = bit >> 5; mask = 1 << (bit & 0x1f); bits[word] &= ~mask; } } static inline void SfFlSetGobjIndex(SfFlFace *face, int32_t index) { face->flags = (face->flags & 0xc00f) | ((index & 1023) << 4); } void iFaceListAddCollisionBox(uint8_t *gobj, uint8_t *object, uint8_t set, uint8_t mirror, uint8_t simple)
{
    /* FORCED: single-use pointer local 'p' in the simple-branch pad loop (the plain 'table->verts[..][x][y][z].pad = 0' strength-reduces the z index and a shared pointer variable shifts the address registers) */
    extern void iFaceListCalculateHumanBox(uint8_t *gobj, SfCollisionBox *box);
    extern void AnimFaceCalculateUnitNormal(SfFlFace *face);
    SfCollisionBox box;
    SfFlMatrix mat;
    SfFlVec ax[3];
    SfFlVec lo[3];
    SfFlVec hi[3];
    SfFlVec origin;
    SfFlVec corner;
    SfFlVec d[3];
    SfFlVec *axes[3];
    SfFlTable *table;
    SfFlMatrix *m;
    SfFlBoxFace *f;
    SfFlSVec *v;
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t x;
    int32_t y;
    int32_t z;

    table = (SfFlTable *)(*(uint8_t **)(*(uint8_t **)(object + 32) + 264) + 3040);
    if (table->count >= 14) {
        return;
    }
    if (gobj[38] != 1 && gobj[38] != 2) {
        box = **(SfCollisionBox **)(*(uint8_t **)(gobj + 8) + 16);
        iCollisionSwap(&box.min[1], &box.max[1], 4);
        box.min[1] = -box.min[1];
        box.max[1] = -box.max[1];
    } else {
        iFaceListCalculateHumanBox(gobj, &box);
    }
    m = *(SfFlMatrix **)(*(uint8_t **)(gobj + 8) + 12);
    mat.m[0][0] = m->m[0][0];
    mat.m[0][1] = -m->m[0][1];
    mat.m[0][2] = m->m[0][2];
    mat.m[1][0] = -m->m[1][0];
    mat.m[1][1] = m->m[1][1];
    mat.m[1][2] = -m->m[1][2];
    mat.m[2][0] = m->m[2][0];
    mat.m[2][1] = -m->m[2][1];
    mat.m[2][2] = m->m[2][2];
    mat.t[0] = m->t[0];
    mat.t[1] = -m->t[1];
    mat.t[2] = m->t[2];
    ax[0].x = mat.m[0][0];
    ax[0].y = mat.m[1][0];
    ax[0].z = mat.m[2][0];
    ax[1].x = mat.m[0][1];
    ax[1].y = mat.m[1][1];
    ax[1].z = mat.m[2][1];
    ax[2].x = mat.m[0][2];
    ax[2].y = mat.m[1][2];
    ax[2].z = mat.m[2][2];
    lo[0].x = EGSMathFIXMul(ax[0].x, box.min[0]);
    lo[0].y = EGSMathFIXMul(ax[0].y, box.min[0]);
    lo[0].z = EGSMathFIXMul(ax[0].z, box.min[0]);
    lo[1].x = EGSMathFIXMul(ax[1].x, box.min[1]);
    lo[1].y = EGSMathFIXMul(ax[1].y, box.min[1]);
    lo[1].z = EGSMathFIXMul(ax[1].z, box.min[1]);
    lo[2].x = EGSMathFIXMul(ax[2].x, box.min[2]);
    lo[2].y = EGSMathFIXMul(ax[2].y, box.min[2]);
    lo[2].z = EGSMathFIXMul(ax[2].z, box.min[2]);
    hi[0].x = EGSMathFIXMul(ax[0].x, box.max[0]);
    hi[0].y = EGSMathFIXMul(ax[0].y, box.max[0]);
    hi[0].z = EGSMathFIXMul(ax[0].z, box.max[0]);
    hi[1].x = EGSMathFIXMul(ax[1].x, box.max[1]);
    hi[1].y = EGSMathFIXMul(ax[1].y, box.max[1]);
    hi[1].z = EGSMathFIXMul(ax[1].z, box.max[1]);
    hi[2].x = EGSMathFIXMul(ax[2].x, box.max[2]);
    hi[2].y = EGSMathFIXMul(ax[2].y, box.max[2]);
    hi[2].z = EGSMathFIXMul(ax[2].z, box.max[2]);
    origin.x = mat.t[0];
    origin.y = mat.t[1];
    origin.z = mat.t[2];
    if (!simple) {
        corner.x = origin.x + lo[0].x;
        corner.y = origin.y + lo[0].y;
        corner.z = origin.z + lo[0].z;
        corner.x += lo[1].x;
        corner.y += lo[1].y;
        corner.z += lo[1].z;
        corner.x += lo[2].x;
        corner.y += lo[2].y;
        corner.z += lo[2].z;
        d[0].x = hi[0].x - lo[0].x;
        d[0].y = hi[0].y - lo[0].y;
        d[0].z = hi[0].z - lo[0].z;
        d[1].x = hi[1].x - lo[1].x;
        d[1].y = hi[1].y - lo[1].y;
        d[1].z = hi[1].z - lo[1].z;
        d[2].x = hi[2].x - lo[2].x;
        d[2].y = hi[2].y - lo[2].y;
        d[2].z = hi[2].z - lo[2].z;
        for (x = 0; x < 2; x++) {
            for (y = 0; y < 2; y++) {
                for (z = 0; z < 2; z++) {
                    v = &table->verts[table->count][x][y][z];
                    v->x = corner.x;
                    v->y = corner.y;
                    v->z = corner.z;
                    if (x == 1) {
                        v->x += d[0].x;
                        v->y += d[0].y;
                        v->z += d[0].z;
                    }
                    if (y == 1) {
                        v->x += d[1].x;
                        v->y += d[1].y;
                        v->z += d[1].z;
                    }
                    if (z == 1) {
                        v->x += d[2].x;
                        v->y += d[2].y;
                        v->z += d[2].z;
                    }
                    v->pad = 0;
                }
            }
        }
        axes[0] = &ax[0];
        axes[1] = &ax[1];
        axes[2] = &ax[2];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                f = &table->faces[table->count][i][j];
                if (j == 0) {
                    f->face.nx = -axes[i]->x;
                    f->face.ny = -axes[i]->y;
                    f->face.nz = -axes[i]->z;
                } else {
                    f->face.nx = axes[i]->x;
                    f->face.ny = axes[i]->y;
                    f->face.nz = axes[i]->z;
                }
            }
        }
    } else {
        {
            SfFlSVec *w = &table->verts[table->count][0][0][0];

            w->x = origin.x + lo[0].x;
            w->y = origin.y + lo[0].y;
            w->z = origin.z + lo[0].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][0][1];

            w->x = origin.x + hi[2].x;
            w->y = origin.y + hi[2].y;
            w->z = origin.z + hi[2].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][1][0];

            w->x = origin.x + lo[0].x;
            w->y = origin.y + lo[0].y;
            w->z = origin.z + lo[0].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][1][1];

            w->x = origin.x + hi[2].x;
            w->y = origin.y + hi[2].y;
            w->z = origin.z + hi[2].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][0][0];

            w->x = origin.x + lo[2].x;
            w->y = origin.y + lo[2].y;
            w->z = origin.z + lo[2].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][0][1];

            w->x = origin.x + hi[0].x;
            w->y = origin.y + hi[0].y;
            w->z = origin.z + hi[0].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][1][0];

            w->x = origin.x + lo[2].x;
            w->y = origin.y + lo[2].y;
            w->z = origin.z + lo[2].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][1][1];

            w->x = origin.x + hi[0].x;
            w->y = origin.y + hi[0].y;
            w->z = origin.z + hi[0].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        for (x = 0; x < 2; x++) {
            for (y = 0; y < 2; y++) {
                for (z = 0; z < 2; z++) {
                    /* FORCED: single-use pointer local (see the note at the top of the body). */
                    SfFlSVec *p = &table->verts[table->count][x][y][z];

                    p->pad = 0;
                }
            }
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                AnimFaceCalculateUnitNormal(&table->faces[table->count][i][j].face);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            SfFlBoxFace *bf = &table->faces[table->count][i][j];

            bf->face.flags = 0;
            SfFlSetGobjIndex(&bf->face, *(int16_t *)(gobj + 2) + 1);
            bf->face.w0 = 0;
            SfFlBitAssign(&bf->face.flags, 14, set);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            SfFlFace *face;

            face = &table->faces[table->count][i][j].face;
            if (mirror && face->ny >= 2896) {
                *face->mark = 255;
            } else {
                *face->mark = 0;
            }
            for (k = 0; k < face->count; k++) {
                face->v[k]->y *= -1;
            }
            face->ny *= -1;
            AddFaceToFaceList(object, (uint32_t *)&table->faces[table->count][i][j]);
        }
    }
    table->count++;
}
