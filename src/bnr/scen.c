#include "sf/recovered.h"

/* AUTHORED name: OBJ_SCEN.BNR +0x0000 (no SYPHON.MAP symbol). SCEN message dispatcher: scripted-scene sub-commands under message 0xF plus camera and object setup. The two break 0 instructions are the retail traps at OBJ_SCEN.BNR +0x104 and +0x160, emitted as written; they are not scheduling barriers. */
void OBJ_SCEN_0000(uint8_t *msg)
{
    typedef struct { int32_t x, y, z, w; } ScenVec;
    extern uint8_t **D_8012209C;
    extern uint8_t *D_80131728;
    extern uint8_t *D_801361C4;
    extern void sf_func_80026660(int32_t cond, const char *text, const char *file, int32_t line);
    extern void sf_func_800265F4(void *arg);
    extern void sf_func_8009834C(uint8_t *dst, uint8_t *src, int32_t size);
    extern void sf_func_800DB0A0(void *dst, int32_t value, int32_t size);
    extern void sf_func_8016F1CC(int32_t id, int32_t mode);
    extern void sf_func_80177820(uint8_t *obj, int32_t mode);
    extern void OBJ_SCEN_05C0(void);
    extern void OBJ_SCEN_0390(uint8_t *obj);
    extern int32_t OBJ_SCEN_D_11D0;
    extern int16_t OBJ_SCEN_D_11E0;
    extern int16_t OBJ_SCEN_D_11E2;
    extern char OBJ_SCEN_D_10E4[];
    extern char OBJ_SCEN_D_1138[];
    extern char OBJ_SCEN_D_1148[];
    extern ScenVec OBJ_SCEN_D_117C;
    extern uint8_t OBJ_SCEN_D_118C[];
    extern uint8_t OBJ_SCEN_D_1208[];
    extern ScenVec OBJ_SCEN_D_1218;
    uint8_t *obj;
    int32_t type;
    ScenVec a;
    ScenVec b;

    obj = D_8012209C[*(int32_t *)(msg + 8)];
    type = *(uint16_t *)msg;
    if (type == 15) {
        uint32_t word = *(uint32_t *)(msg + 4);
        uint32_t sub = (word >> 12) & 0xFF;
        int32_t value = word & 0x3FF;
        if (sub == 1) {
            OBJ_SCEN_D_11D0 = value;
        } else if (sub == 2) {
            OBJ_SCEN_D_11E2 = 1;
            if (value != 0x29A)
                OBJ_SCEN_D_11E0 = value;
            else
                OBJ_SCEN_D_11E0 = 0x7D00;
        }
    }
    if (type == 9) {
        OBJ_SCEN_05C0();
    } else if (type == 24) {
        if (D_8012209C[*(int32_t *)(msg + 4)] == 0) {
            sf_func_80026660(0, OBJ_SCEN_D_10E4, OBJ_SCEN_D_1138, 0x66);
            __asm__ volatile("break 0");
        }
        if (D_8012209C[*(int32_t *)(msg + 4)] != D_80131728
            && D_8012209C[*(int32_t *)(msg + 4)] != D_801361C4) {
            sf_func_80026660(0, OBJ_SCEN_D_1148, OBJ_SCEN_D_1138, 0x66);
            __asm__ volatile("break 0");
        }
        sf_func_8009834C(D_8012209C[*(int32_t *)(msg + 4)], obj, 0x60);
    } else if (type == 2) {
        obj[0x26] = 0;
        sf_func_8016F1CC(*(int16_t *)(obj + 2), 0);
        *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
        sf_func_80177820(obj, 1);
        OBJ_SCEN_0390(obj);
        sf_func_800DB0A0(&b, 0, 0x10);
        b.x = OBJ_SCEN_D_11D0 << 12;
        b.y = 0;
        b.z = 0;
        a = b;
        b = OBJ_SCEN_D_117C;
        (*(uint8_t **)(obj + 8))[0xB] |= 0x40;
        (*(uint8_t **)(obj + 8))[0xB] |= 4;
        *(uint8_t **)(obj + 0xC) = OBJ_SCEN_D_1208;
        OBJ_SCEN_D_1218 = a;
        *(ScenVec *)(*(uint8_t **)(obj + 0xC) + 0x50) = a;
        *(ScenVec *)(*(uint8_t **)(obj + 0xC) + 0x20) = a;
        *(ScenVec *)(*(uint8_t **)(obj + 0xC) + 0x60) = a;
        *(ScenVec *)(*(uint8_t **)(obj + 0xC) + 0x30) = b;
        *(ScenVec *)(*(uint8_t **)(obj + 0xC) + 0x70) = b;
    } else if (type == 11) {
        sf_func_800265F4(OBJ_SCEN_D_118C);
    }
}

/* OBJ_SCEN +0x390 mirrors RegisterScenery in MAIN, but uses module-local
 * scenery state and distinct external addresses in the retail BNR. */
void OBJ_SCEN_0390(uint8_t *gobj)
{
    extern SfSceneryObjectInfo *D_80122098;
    extern int32_t OBJ_SCEN_D_11FC;
    extern uint8_t OBJ_SCEN_D_11D8;
    extern int16_t OBJ_SCEN_D_11DC;
    extern uint16_t OBJ_SCEN_D_11DE;
    extern int16_t OBJ_SCEN_D_11E2;
    extern uint16_t OBJ_SCEN_D_11DA;
    extern int32_t OBJ_SCEN_D_11D4;
    extern uint8_t *OBJ_SCEN_D_13D8[];
    extern SfAddress OBJ_SCEN_D_13A0[];
    extern uint8_t *OBJ_SCEN_D_11EC[];
    extern uint16_t D_801228C0;
    extern void scenCallee_8002D9A4(void);
    extern void scenCallee_80013640(SfAddress, uint32_t, uint32_t);
    int32_t id = *(int16_t *)(gobj + 2);
    uint8_t *model = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 16);
    int32_t kind = D_80122098[id].kind_28;
    int32_t i;

    if (id < OBJ_SCEN_D_11FC) {
        OBJ_SCEN_D_11D8 = 1;
    }
    OBJ_SCEN_D_11FC = *(int16_t *)(gobj + 2);
    if (OBJ_SCEN_D_11D8) {
        OBJ_SCEN_D_11DC = 0;
        OBJ_SCEN_D_11DE = 0;
        OBJ_SCEN_D_11E2 = 0;
        OBJ_SCEN_D_11DA = 0;
        OBJ_SCEN_D_11D4 = 0;
        OBJ_SCEN_D_11D8 = 0;
    }
    for (i = 0; i < OBJ_SCEN_D_11DA; i++) {
        if (OBJ_SCEN_D_13D8[i] == model) {
            return;
        }
    }
    if (i == 0) {
        D_801228C0 = *(uint16_t *)(gobj + 2);
        scenCallee_80013640((SfAddress)(uintptr_t)scenCallee_8002D9A4, 4, ((SfSceneryGobjId *)gobj)->id_02);
    }
    if (kind != 0 && kind < 4) {
        OBJ_SCEN_D_11EC[kind] = model;
        *(uint32_t *)(model + 40) |= 0x80000;
    } else {
        OBJ_SCEN_D_13D8[OBJ_SCEN_D_11DA++] = model;
        OBJ_SCEN_D_13A0[OBJ_SCEN_D_11DE++] = *(SfAddress *)(gobj + 8);
    }
    gobj[39] |= 2;
    *(uint32_t *)(model + 40) |= 0x40000;
}

/* OBJ_SCEN.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_scen_* section symbols. */

/* AUTHORED name: OBJ_SCEN.BNR +0x0560 (no SYPHON.MAP symbol). Sets module flag +0x11D8 and stores a camera-chain value minus 0xB6 at +0x1398 (module statics via the $s7 module base, --module-base-symbols); bal caller +0x644. */
void OBJ_SCEN_0560(void)
{
    extern uint8_t *D_80131728;
    extern uint8_t OBJ_SCEN_D_11D8;
    extern int32_t OBJ_SCEN_D_1398;
    int32_t v = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(D_80131728 + 8) + 0xC) + 0x14);
    OBJ_SCEN_D_11D8 = 1;
    OBJ_SCEN_D_1398 = v - 0xB6;
}

/* AUTHORED name: OBJ_SCEN.BNR +0x05A0 (no SYPHON.MAP symbol). Stores 1 and count-1 into module statics +0x11E2/+0x11E0 ($s7 base). No in-module reference (no bal, s7 pointer or data word); closed CFG between the jr ra of +0x560 and its own jr ra. */
void OBJ_SCEN_05A0(int32_t count)
{
    extern int16_t OBJ_SCEN_D_11E0;
    extern int16_t OBJ_SCEN_D_11E2;
    OBJ_SCEN_D_11E2 = 1;
    OBJ_SCEN_D_11E0 = count - 1;
}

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
