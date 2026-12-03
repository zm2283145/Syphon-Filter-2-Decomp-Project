/* MAIN .data 0x8011D13C-0x8011D4D4 (920 bytes), 34 object(s).
 * SF3 counterpart span 0x8011FE10-0x801201A8 (same size and pointer layout); object extents follow the SF3 split.
 * Names come from the prototype SYPHON.MAP where it has the object; D_/jtbl_<address> are placeholders.
 * Element types are storage widths; the original declarations are not reconstructed. */

extern char D_8010BEB4[];
extern char D_8010BEC0[];
extern char D_8010BECC[];
extern char D_8010BED8[];
extern char D_8010BEE4[];
extern char D_8010BEF0[];
extern char D_8010BEFC[];
extern char D_8010BF08[];
extern char D_8010BF0C[];
extern char D_8010BF18[];
extern char D_8010BF28[];
extern char D_8010BF34[];
extern char D_8010BF3C[];
extern char D_8010BF48[];
extern char D_8010BF54[];
extern char D_8010BF5C[];
extern char D_8010BF68[];
extern char D_8010BF74[];
extern char D_8010BF80[];
extern char D_8010BF8C[];
extern char D_8010BF94[];
extern char D_8010BFA0[];
extern char D_8010BFA8[];
extern char D_8010BFB0[];
extern char D_8010BFBC[];
extern char D_8010BFC4[];
extern char D_8010BFD0[];
extern char D_8010BFDC[];
extern char D_8010BFE8[];
extern char D_8010C0AC[];
extern char D_8011D1C8[];
extern char D_8011D1D4[];
extern char D_8011D1D9[];
extern char D_8011D498[];
extern char D_80141A10[];

unsigned int _padFuncNextPort = 0x00000000;
unsigned int _padFuncClrInfo = 0x00000000;
unsigned int _padFuncGetTxd = 0x00000000;
unsigned int _padFuncCurrLimit = 0x00000000;
unsigned int _padFuncPtr2Port = 0x00000000;
unsigned int _padFuncPort2Info = 0x00000000;
unsigned int _padFuncSendAuto = 0x00000000;
unsigned int _padFuncChkEng = 0x00000000;
unsigned int _padFuncRecvAuto = 0x00000000;
unsigned int _padFuncClrCmdNo = 0x00000000;
unsigned int _padFuncIntGun = 0x00000000;
unsigned int _padFuncSetGunPort = 0x00000000;
unsigned int _padFuncGetGunPos = 0x00000000;
unsigned int _padInfoDir = 0x00000000;
unsigned int _padIntExec = 0x00000000;
unsigned int _padGunExec = 0x00000000;
unsigned int _padSioChan = 0x00000000;
unsigned int _padSioState = 0x00000000;
unsigned int _padTotalCurr = 0x00000000;
unsigned int _padModeMtap = 0x00000000;
unsigned int _padChanStart = 0x00000000;
unsigned int _padChanStop = 0x00000001;
unsigned int _padFixResult[10] = {
    0xFFFFFFFF, 0xFFFFFFFF, 0x1F801070, 0x1F801040, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00047350, 0x00450000,
};
unsigned int CD_cbsync = 0x00000000;
unsigned int CD_cbready = 0x00000000;
unsigned int CD_debug = 0x00000000;
unsigned int CD_status = 0x00000000;
unsigned int CD_status1 = 0x00000000;
unsigned int CD_nopen = 0x00000000;
unsigned int CD_pos = 0x00000002;
unsigned int CD_mode = 0x00000000;
unsigned int DS_active = 0x00000000;
unsigned int CD_comstr[32] = {
    (unsigned int)D_8010BFA8, (unsigned int)D_8010BFA0, (unsigned int)D_8010BF94, (unsigned int)D_8010BF8C, (unsigned int)D_8010BF80, (unsigned int)D_8010BF74,
    (unsigned int)D_8010BF68, (unsigned int)D_8010BF5C, (unsigned int)D_8010BF54, (unsigned int)D_8010BF48, (unsigned int)D_8010BF3C, (unsigned int)D_8010BF34,
    (unsigned int)D_8010BF28, (unsigned int)D_8010BF18, (unsigned int)D_8010BF0C, (unsigned int)D_8010BF08, (unsigned int)D_8010BEFC, (unsigned int)D_8010BEF0,
    (unsigned int)D_8010BF08, (unsigned int)D_8010BEE4, (unsigned int)D_8010BED8, (unsigned int)D_8010BECC, (unsigned int)D_8010BEC0, (unsigned int)D_8010BF08,
    (unsigned int)D_8010BF08, (unsigned int)D_8010BF08, (unsigned int)D_8010BF08, (unsigned int)D_8010BEB4, (unsigned int)D_8010BF08, (unsigned int)D_8010BF08,
    (unsigned int)D_8010BF08, (unsigned int)D_8010BF08,
};
unsigned int CD_intstr[157] = {
    (unsigned int)D_8010BFE8, (unsigned int)D_8010BFDC, (unsigned int)D_8010BFD0, (unsigned int)D_8010BFC4, (unsigned int)D_8010BFBC, (unsigned int)D_8010BFB0,
    (unsigned int)D_8010BF08, (unsigned int)D_8010BF08, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00000001, 0x00000001,
    0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000001,
    0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000001, 0x00000001, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001,
    0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001,
    0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000000, 0x00000000,
    0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001,
    0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001,
    0x00000001, 0x00000001, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000001, 0x00000000,
    0x00000000, 0x00000000, 0x00000001, 0x00000000, 0x00000001, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x1F801800, 0x1F801801,
    0x1F801802, 0x1F801803, 0x1F801020, 0x1F801C00, 0x00000000, (unsigned int)D_8011D498,
    (unsigned int)D_80141A10, (unsigned int)D_8011D1D9, (unsigned int)D_8011D1C8, (unsigned int)D_8011D1D4, (unsigned int)D_8010C0AC, 0x1F801018,
    0x1F8010F0, 0x1F8010B0, 0x1F8010B4, 0x1F8010B8, 0x00000000, 0x00000000,
    0x00000000,
};
