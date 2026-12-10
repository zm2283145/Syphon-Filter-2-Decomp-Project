#include "sf/recovered.h"

/* Sweep round 38: MAIN routines written fresh from the SF2 disassembly.
 * Each is compiled with gcc-2.7.2-psx and checked against its SF2 retail
 * address and SHA-256; the manifest records any assembler flags. Types and
 * externs sit inside each body so the routines share one translation unit. */

/* ===== iEGSLensFlareCalculatePositionsAndRegisterInDisplay (SF2 0x800BEB28) ===== */
/* Places the lens-flare polygons for each of the four flare elements in the three
 * display buffers: projects the light source to the screen, scales its brightness,
 * then adds or removes each element's polygons depending on whether the source is
 * on screen. SF3 has only the caller (EGSLensFlareUpdateCamera). Fresh C from the
 * SF2 disassembly; data tables and callees bound by address. */
void iEGSLensFlareCalculatePositionsAndRegisterInDisplay(uint8_t *camera, uint8_t *list)
{
    struct vec { int x; int y; int z; int pad; };
    struct ent { short v[16]; };
    struct flare { int count; struct ent pts[4]; };
    struct poly { int tag; int a; int b; uint32_t col; int xy0; int c; int xy1; int d; int xy2; int f; int xy3; int g; };
    extern int mOffsetFractions[4];
    extern int mBrightnesses[4];
    extern struct flare mEGSLensFlareParams[4];
    extern int lensFlareLimitX[4];
    extern int lensFlareLimitY[4];
    extern void PushMatrix(void);
    extern void PopMatrix(void);
    extern void EGSDisplaySetupTransformWorldToScreen(uint8_t *);
    extern void EGSDisplayTransformWorldToScreen(struct vec *, struct vec *);
    extern void SetGeomScreen(int);
    extern int abs(int);
    struct vec in;
    struct vec out;
    struct poly *polys;
    uint8_t *node;
    uint8_t *obj;
    int *src;
    uint8_t *base;
    int h;
    int k;
    int j;
    int m;
    int dist;
    int n;
    int off;
    struct ent *e0;
    int b;
    int col;
    uint8_t vis;

    base = *(uint8_t **)(camera + 0x1d4) + 4;
    h = *(uint16_t *)(camera + 4);
    PushMatrix();
    EGSDisplaySetupTransformWorldToScreen(camera);
    for (k = 0; k < 4; k++) {
        off = mOffsetFractions[k] * h / 4096;
        n = mEGSLensFlareParams[k].count;
        e0 = mEGSLensFlareParams[k].pts;
        dist = h + off;
        if (list != 0) {
            SetGeomScreen(abs(dist));
        }
        for (j = 0, node = list; j < 3; j++) {
            polys = *(struct poly **)(base + j * 0x310 + (k << 2));
            if (node != 0) {
                obj = *(uint8_t **)node;
                src = *(int **)obj;
                in.x = src[5];
                in.y = src[6];
                in.z = src[7];
                in.y = -in.y;
                EGSDisplayTransformWorldToScreen(&in, &out);
                if (dist < 0) {
                    out.x = -out.x;
                    out.y = -out.y;
                    out.z = -out.z;
                }
                b = *(uint16_t *)(obj + 6) * mBrightnesses[k] / 4096;
                b = b * 255 / 4096;
                col = (b << 16) + (b << 8) + b;
                vis = 0;
                if (abs(out.x) < lensFlareLimitX[k]) {
                    if (abs(out.y) < lensFlareLimitY[k]) {
                        vis = b != 0;
                    }
                }
                for (m = 0; m < n; m++) {
                    if (vis) {
                        polys[m].xy0 = ((-out.y + e0[m].v[1]) << 16) + (out.x + e0[m].v[0]);
                        polys[m].xy1 = ((-out.y + e0[m].v[5]) << 16) + (out.x + e0[m].v[4]);
                        polys[m].xy2 = ((-out.y + e0[m].v[9]) << 16) + (out.x + e0[m].v[8]);
                        polys[m].xy3 = ((-out.y + e0[m].v[13]) << 16) + (out.x + e0[m].v[12]);
                        polys[m].col = (polys[m].col & 0xff000000) | col;
                        if (polys[m].tag == 0) {
                            EGSDisplayAddPoly(camera, (uint8_t *)&polys[m]);
                        }
                    } else if (polys[m].tag != 0) {
                        EGSDisplayDeletePoly((SfAddress)camera, (uint8_t *)&polys[m]);
                    }
                }
                node = *(uint8_t **)(node + 8);
            } else {
                for (m = 0; m < 4; m++) {
                    if (polys[m].tag != 0) {
                        EGSDisplayDeletePoly((SfAddress)camera, (uint8_t *)&polys[m]);
                    }
                }
            }
        }
    }
    PopMatrix();
}