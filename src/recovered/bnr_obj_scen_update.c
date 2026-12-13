#include "sf/recovered.h"

/* OBJ_SCEN +0x5C0. Adapted from MAIN UpdateScenery. The module uses
 * its own table offsets, distinct external targets and diagnostic calls.
 * The break at +0x77C is the retail null-model assertion. */
void OBJ_SCEN_05C0(void)
{
    typedef struct { int32_t x, y, z, w; } SfUsV4;
    extern uint8_t *D_80131728;
    extern uint8_t **D_8012209C;
    extern int32_t OBJ_SCEN_D_11D4;
    extern int32_t OBJ_SCEN_D_1398;
    extern int32_t OBJ_SCEN_D_11E8;
    extern uint16_t OBJ_SCEN_D_11DC;
    extern uint16_t OBJ_SCEN_D_11DA;
    extern uint16_t OBJ_SCEN_D_11E2;
    extern uint16_t OBJ_SCEN_D_11E0;
    extern uint8_t OBJ_SCEN_D_11E4;
    extern int32_t OBJ_SCEN_D_1200;
    extern uint8_t OBJ_SCEN_D_1204;
    extern int32_t OBJ_SCEN_D_11D0;
    extern uint8_t *OBJ_SCEN_D_11EC[];
    extern uint8_t *OBJ_SCEN_D_13D8[];
    extern uint8_t *OBJ_SCEN_D_1408[];
    extern uint8_t *OBJ_SCEN_D_13A0[];
    extern uint8_t *D_80122DD4;
    extern void OBJ_SCEN_0560(void);
    extern void scenCallee_80012CE4(void *cam, uint8_t *anim);
    extern void scenCallee_80012DBC(void *cam, uint8_t *anim);
    extern void scenCallee_800A4D48(uint8_t *gobj, int a, int b, int c);
    extern void scenCallee_800A4E68(uint8_t *gobj);
    extern uint8_t D_80123FF8[];
    extern void scenCallee_8002BB74(uint8_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    extern void scenCallee_80017BE8(uint32_t, uint32_t);
    extern int scenCallee_800DB100(void);
    extern void scenCallee_80026660(int32_t, const char *, const char *, int32_t);
    extern void scenCallee_800265F4(void *);
    extern char OBJ_SCEN_D_119C[], OBJ_SCEN_D_1138[], OBJ_SCEN_D_11A0[], OBJ_SCEN_D_11B8[];
    register uintptr_t moduleBase __asm__("$23");
    uint8_t warnB = 0;
    uint8_t *player = D_80131728;
    uint8_t warnA = 0;
    SfUsV4 cpos;
    SfUsV4 pos;
    uint8_t *cam;
    uint8_t *anim;
    uint8_t *model;
    register uint8_t *gobj __asm__("$16");
    int32_t dist;
    int32_t first, last, n, z, px;
    int32_t i;
    int32_t offset, base;
    uint16_t mode;

    auto inline uint8_t *objectFor(int32_t index)
    {
        return index < 0 ? (uint8_t *)0xBAD1BAD1 : D_8012209C[index];
    }

    if (player == 0)
        return;
    pos = **(SfUsV4 **)(player + 0xC);
    px = pos.x;
    if (OBJ_SCEN_D_1204) {
        OBJ_SCEN_D_1204 = 0;
        OBJ_SCEN_0560();
    }
    cam = *(uint8_t **)D_80123FF8;
    offset = OBJ_SCEN_D_11D4;
    base = OBJ_SCEN_D_1398;
    dist = base - (*(int32_t *)(cam + 0x14) - offset);
    first = (dist - OBJ_SCEN_D_11E8 + 5500) / 11364;
    last = (dist + OBJ_SCEN_D_11E8 + 5500) / 11364;
    cpos.x = *(int32_t *)(cam + 0x14);
    cpos.y = *(int32_t *)(cam + 0x18);
    cpos.z = *(int32_t *)(cam + 0x1C);
    cpos.y = -cpos.y;
    if (OBJ_SCEN_D_11DC <= last) for (i = OBJ_SCEN_D_11DC; i <= last; i++) {
        model = OBJ_SCEN_D_13D8[scenCallee_800DB100() % OBJ_SCEN_D_11DA];
        mode = OBJ_SCEN_D_11E2;
        if (mode != 0) {
            /* The loader supplies s7. Read the fixed register without
             * emitting any instructions, then relocate the model offset. */
            __asm__ ("" : "=r"(moduleBase));
            model = OBJ_SCEN_D_11EC[mode];
            model = (uint8_t *)((uintptr_t)model + moduleBase);
            if (!model) {
                scenCallee_80026660(0, OBJ_SCEN_D_119C, OBJ_SCEN_D_1138, 276);
                __asm__ volatile ("break 0");
            }
            mode = OBJ_SCEN_D_11E2;
            if (mode == 2) {
                if (OBJ_SCEN_D_11E0-- == 0)
                    OBJ_SCEN_D_11E2++;
            } else {
                OBJ_SCEN_D_11E2 = (mode + 1) % 4;
            }
        }
        OBJ_SCEN_D_1408[OBJ_SCEN_D_11DC++ & 7] = model;
    }
    i = first;
    z = base + offset - i * 11364;
    for (n = 0; i <= last; i++, n++, z -= 11236) {
        anim = OBJ_SCEN_D_13A0[n];
        *(uint8_t **)(anim + 0x10) = OBJ_SCEN_D_1408[i & 7];
        *(int32_t *)(*(uint8_t **)(anim + 0xC) + 0x14) = z;
        if ((*(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) & 0x80000) && z >= px && z - 11364 <= px) {
            if (*(uint8_t **)(anim + 0x10) == OBJ_SCEN_D_11EC[3])
                warnA = 1;
            else
                warnB = 1;
        }
        if (*(int32_t *)anim == 0) {
            gobj = objectFor(*(uint16_t *)(anim + 0x14) & 0x3FF);
            scenCallee_80012CE4(D_80123FF8, anim);
            scenCallee_800A4D48(gobj, 1, 0, 0);
        }
    }
    if (warnA) {
        if (OBJ_SCEN_D_11E4) {
            scenCallee_8002BB74(1, 2, 0xFFFF, 0xFFFF, 0x270000, 0, 0, 0);
            OBJ_SCEN_D_11E4 = 0;
        }
    } else if (warnB) {
        if (!OBJ_SCEN_D_11E4) {
            scenCallee_8002BB74(1, 2, 0xFFFF, 0xFFFF, 0x230000, 0, 0, 0);
            OBJ_SCEN_D_11E4 = 1;
        }
    }
    if (n < OBJ_SCEN_D_1200) for (i = n; i < OBJ_SCEN_D_1200; i++) {
        scenCallee_80012DBC(D_80123FF8, OBJ_SCEN_D_13A0[i]);
        gobj = objectFor(*(uint16_t *)(OBJ_SCEN_D_13A0[i] + 0x14) & 0x3FF);
        /* Keep the selected object in s0 through the lookup. */
        __asm__ ("" : "=r"(gobj) : "0"(gobj));
        scenCallee_800A4E68(gobj);
    }
    OBJ_SCEN_D_1200 = n;
    OBJ_SCEN_D_11D4 += OBJ_SCEN_D_11D0;
    if (pos.y < -147 || (pos.z < 0 ? -pos.z : pos.z) >= 0x120) {
        scenCallee_80017BE8(0x320, 0x1C0);
        scenCallee_800265F4(OBJ_SCEN_D_11A0);
    } else
        scenCallee_80017BE8(*(int16_t *)(D_80122DD4 + 0x4E), *(int16_t *)(D_80122DD4 + 0x50));
    {
        int32_t x = pos.x;
        if ((x < 0 ? -x : x) >= 0x7C00) {
            if (x > 0)
                x = 1;
            else
                x = x >> 31;
            pos.x = x * 0x7BFF;
            *(SfUsV4 *)(*(uint8_t **)(player + 0xC) + 0x40) = pos;
            scenCallee_800265F4(OBJ_SCEN_D_11B8);
        }
    }
}
