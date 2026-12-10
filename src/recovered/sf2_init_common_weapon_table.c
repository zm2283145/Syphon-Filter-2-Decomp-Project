#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x26B0 (1932 bytes): iCmnFileWeaponTable. Name from the SF1 SYPHON.MAP init.text
 * order, which SF3 keeps (it follows iCmnFileItemStringTable). Reads the common weapon table from the common
 * data file. Fresh C from the SF3 disassembly. */
#include <stddef.h>

void iCmnFileWeaponTable(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct {
        char *name;
        int32_t x04;
        uint16_t count;
        uint16_t sprite;
        uint8_t b0c, b0d, b0e;
        unsigned int f0f_0 : 3;
        unsigned int f0f_3 : 3;
        unsigned int f10_0 : 3;
        unsigned int f10_3 : 3;
        unsigned int f10_6 : 1;
        unsigned int f10_7 : 1;
        unsigned int f10_8 : 6;
        uint8_t b12, b13;
        int16_t s14, s16;
        unsigned int f18_0 : 6;
        unsigned int f18_6 : 10;
        unsigned int f18_16 : 10;
        unsigned int f18_26 : 5;
        uint8_t b1c, b1d, b1e, b1f;
        int32_t x20;
    } WeaponInfo;
    extern WeaponInfo gWeaponInfo[];
    extern char *spriteInterfaceTable_80168954[];
    extern void iLevelDatGetShort();
    extern void iLevelDatGetLong();
    extern void WeaponSetPreviousNextIDs(int id, int prev, int next);
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, j, n;
    uint16_t id;
    uint16_t sprite;
    uint8_t c;
    int32_t v;
    uint8_t d;
    uint8_t e;
    char *skip;
    uint16_t cnt;

    n = f->count > 34 ? 34 : f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &id);
        iLevelDatGetShort(f, &sprite);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0c);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0d);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0e);
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f0f_0 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_6 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_8 = c;
        iLevelDatGetByte(f, &gWeaponInfo[id].b12);
        iLevelDatGetByte(f, &gWeaponInfo[id].b13);
        iLevelDatGetShort(f, &gWeaponInfo[id].s14);
        gWeaponInfo[id].s14 *= 32;
        iLevelDatGetShort(f, &gWeaponInfo[id].s16);
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_0 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_6 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_16 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_26 = v;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_0 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_3 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f0f_3 = c;
        iLevelDatGetByte(f, &gWeaponInfo[id].b1c);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1d);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1e);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1f);
        iLevelDatGetByte(f, &c);
        iLevelDatGetByte(f, &d);
        iLevelDatGetByte(f, &e);
        gWeaponInfo[id].x20 = c | ((e << 16) + (d << 8));
        iLevelDatGetByte(f, &c);
        iLevelDatGetByte(f, &d);
        WeaponSetPreviousNextIDs(i, c, d);
        iLevelDatGetString(f, &gWeaponInfo[id].name);
        gWeaponInfo[id].x04 = 0;
        iLevelDatGetByte(f, &c);
        cnt = c;
        if (sprite != 0xFFFF) {
            for (j = 0; j < cnt; j++)
                iLevelDatGetString(f, &spriteInterfaceTable_80168954[sprite + j]);
            gWeaponInfo[id].count = cnt;
            gWeaponInfo[id].sprite = sprite;
        } else {
            iLevelDatGetString(f, &skip);
        }
    }
}
