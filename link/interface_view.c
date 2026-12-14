/* MAIN, MENU, INIT and TITLE share fields in interface_tables.c's gInterface. */
#define FIELD(name, offset, bytes) \
    _Static_assert(offset + bytes <= sizeof(gInterface), #name); \
    __asm__(".globl " #name "\n.set " #name ", gInterface + " #offset "\n.size " #name ", " #bytes)

FIELD(D_80114708, 4, 4);
FIELD(sf2_radar_scales, 8, 4);
FIELD(scopeWindows, 12, 8);
FIELD(titleCheckCdWindow, 16, 4);
FIELD(D_80114918, 532, 8);
FIELD(MenuGlobal_80114920, 540, 4);
FIELD(sf_mp_interface_80114a74, 880, 4);

/* The paired coordinate arrays used by iInterfaceAnimateMP end at the next owner. */
FIELD(sf_mp_boxes_80114a78, 884, 128);
FIELD(sf_mp_frame_80114af8, 1012, 144);
FIELD(sf_mp_dividers_80114b88, 1156, 32);
FIELD(sf_mp_ticks_80114ba8, 1188, 192);
_Static_assert(1188 + 192 == sizeof(gInterface), "multiplayer tick extent");
