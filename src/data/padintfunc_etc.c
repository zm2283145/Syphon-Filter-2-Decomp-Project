/* MAIN .data 0x8011E344-0x8011E410 (204 bytes), 21 object(s).
 * SF3 counterpart span 0x80121018-0x801210E4 (same size and pointer layout); object extents follow the SF3 split.
 * Names come from the prototype SYPHON.MAP where it has the object; D_/jtbl_<address> are placeholders.
 * Element types are storage widths; the original declarations are not reconstructed. */

extern char L_80106BD4[];
extern char L_80106C1C[];
extern char L_80106CF4[];
extern char L_80106DA0[];
extern char L_80106E64[];

unsigned int padIntFunc[12] = {
    (unsigned int)L_80106BD4, (unsigned int)L_80106C1C, (unsigned int)L_80106CF4, (unsigned int)L_80106DA0, (unsigned int)L_80106E64, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x1F801040, 0x1F801070, 0x00000000,
};
unsigned int _spu_RXX[6] = {
    0x1F801C00, 0x1F8010C0, 0x1F8010C4, 0x1F8010C8, 0x1F8010F0, 0x1F801014,
};
unsigned int _spu_tsa = 0x00000000;
unsigned int _spu_transMode = 0x00000000;
unsigned int _spu_addrMode = 0x00000000;
unsigned int _spu_mem_mode = 0x00000002;
unsigned int _spu_mem_mode_plus = 0x00000003;
unsigned int _spu_mem_mode_unit = 0x00000008;
unsigned int _spu_mem_mode_unitM = 0x00000007;
unsigned int _spu_inTransfer = 0x00000001;
unsigned int _spu_transferCallback = 0x00000000;
unsigned int _spu_IRQCallback[11] = {
    0x00000000, 0x07070707, 0x07070707, 0x07070707, 0x07070707, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00117350, 0x00450000,
};
unsigned int _spu_EVdma = 0x00000000;
unsigned int _spu_keystat = 0x00000000;
unsigned int _spu_trans_mode = 0x00000000;
unsigned int _spu_rev_flag = 0x00000000;
unsigned int _spu_rev_reserve_wa = 0x00000000;
unsigned int _spu_rev_offsetaddr = 0x00000000;
unsigned int _spu_rev_attr[5] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
unsigned int _spu_RQvoice = 0x00000000;
unsigned int _spu_RQmask = 0x00000000;
