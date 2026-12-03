#include "sf/recovered.h"

/* iAddTargetCursor: SYPHON.MAP name. Builds the target-cursor primitives for cursor type 1-4 (line sets via iCreateLines,
 * 28-byte line/poly prims at +5192 / +4968) unless a cursor already exists (+3272); records the type at +5316.
 * Ported from the SF3 match; SF2 interface offsets are 4 lower. BuildLineG / BuildPoly3F / AddPoly are local names for
 * the MAP's EGSDisplayBuildLineG / EGSDisplayBuildPoly3F / EGSDisplayAddPoly (same symbols, prim-typed prototypes). */
int iAddTargetCursor(uint8_t *iface, int type)
{
    typedef struct {
        int32_t tag;
        uint8_t pad4[2];
        int16_t active;
        uint8_t pad8[7];
        uint8_t code;
        uint8_t pad16[12];
    } Prim28;
    extern void iCreateLines(uint8_t *lines, int count, int color, int flag, void *ot);
    extern void BuildLineG(Prim28 *p, int a, int b, int c, int d) __asm__("EGSDisplayBuildLineG");
    extern void BuildPoly3F(Prim28 *p, int a, int b, int c, int d) __asm__("EGSDisplayBuildPoly3F");
    extern void AddPoly(void *ot, Prim28 *p) __asm__("EGSDisplayAddPoly");
    void *ot = **(void ***)(*(uint8_t **)(iface + 32) + 224);
    uint8_t *tc;
    Prim28 *q;
    int i;

    *(int32_t *)(iface + 84) = -1;
    tc = iface + 3272;
    if (*(int32_t *)tc == 0) {
    switch (type) {
    case 0:
        break;
    case 1:
        iCreateLines(tc, 12, 0, 0, ot);
        iCreateLines(tc + 288, 8, 0x1EC01E, 0, ot);
        iCreateLines(tc + 480, 8, 0x19A019, 0, ot);
        iCreateLines(tc + 672, 8, 0x148014, 0, ot);
        *(int16_t *)(tc + 6) = 1;
        break;
    case 2:
        iCreateLines(tc, 12, 0, 0, ot);
        iCreateLines(tc + 288, 6, 0x1EC01E, 0, ot);
        iCreateLines(tc + 432, 6, 0x19A019, 0, ot);
        iCreateLines(tc + 576, 6, 0x148014, 0, ot);
        *(int16_t *)(tc + 6) = 1;
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            BuildLineG((Prim28 *)(iface + 5192) + i, 0, 0x04000400, 0x04000400, 0);
            AddPoly(ot, (Prim28 *)(iface + 5192) + i);
            q = (Prim28 *)(iface + 5192) + i;
            if (i == 0)
                q->active = 1;
        }
        iCreateLines(tc, 12, 0, 1, ot);
        for (i = 0; i < 3; i++)
            *(int16_t *)(tc + i * 96 + 6) = 1;
        break;
    case 4:
        for (i = 0; i < 8; i++) {
            q = (Prim28 *)(iface + 4968) + i;
            BuildPoly3F(q, 17920, 0x04000400, 0x04000400, 0x04000400);
            q->code |= 2;
            q->active = 1;
            if (q->tag == 0)
                AddPoly(ot, q);
        }
        iCreateLines(tc, 36, 0x40FF40, 1, ot);
        for (i = 0; i < 36; i++)
            *(int16_t *)(tc + i * 24 + 6) = 0;
        break;
    }
    *(int32_t *)(iface + 5316) = type;
    return 1;
    }
    return 0;
}
