#include "sf/recovered.h"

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

/* AUTHORED name: OBJ_SCEN.BNR +0x0000 (no SYPHON.MAP symbol). SCEN message dispatcher: scripted-scene sub-commands under message 0xF plus camera and object setup. The two break 0 instructions are the retail traps at OBJ_SCEN.BNR +0x104 and +0x160, emitted as written; they are not scheduling barriers. */
#include "sf/recovered.h"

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
