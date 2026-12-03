/* Game object dispatch table. Retail .data 0x8010C3D4-0x8010C5E4.
 * Names from the prototype SYPHON.MAP; pointer targets use prototype MAP names of
 * the routines/objects placed in retail, otherwise func_/D_ placeholders; struct layouts
 * are authored from the bytes. */

extern void CAMERAObjDispatch();
extern void PLAYERObjDispatch();
extern void func_80048230();
extern void ParticleFloorObjDispatch();
extern void NPCGenDispatch();
extern void NPCObjDispatch();
extern void func_800AC9E0();
extern void RELOC_OBJ_SCEN();
extern char D_80108B10[];
extern char D_80108B34[];
extern char D_80108B58[];
extern char D_80108B7C[];
extern char D_80108B9C[];
extern char D_80108BC0[];
extern char D_80108BE4[];
extern char D_80108C08[];
extern char D_80108C2C[];
extern char D_80108C4C[];
extern char D_80108C70[];
extern char D_80108C94[];
extern char D_80108CB8[];
extern char D_80108CDC[];
extern char D_80108D00[];
extern char D_80108D24[];
extern char D_80108D44[];
extern char D_80108D68[];
extern char D_80108D8C[];
extern char D_80108DAC[];
extern char D_80108DD0[];
extern char D_80108DF4[];
extern char D_80108E18[];
extern char D_80108E3C[];
extern char D_80108E60[];
extern char D_80108E80[];
extern char D_80108EA4[];
extern char D_80108EC8[];
extern char D_80108EE8[];
extern char D_80108F0C[];
extern char D_80108F30[];
extern char D_80108F54[];
extern char D_80108F74[];
extern char D_80108F98[];
extern char D_80108FBC[];
extern char D_80108FE0[];
extern char D_80109000[];
extern char D_8014B980[];
extern char D_8014B998[];
extern char D_8014BA5C[];
extern char D_8014BB70[];
extern char D_8014BB78[];
extern char D_8014BC54[];
extern char D_8014C140[];
extern char D_8014C16C[];
extern char D_8014C2A4[];
extern char D_8014C654[];

void *gDispatchFunctions[132] = {
    PLAYERObjDispatch, NPCObjDispatch, NPCObjDispatch, NPCObjDispatch,
    D_80109000, NPCGenDispatch, D_80108FE0, D_80108FBC,
    D_8014C16C, D_80108F98, D_80109000, D_80108F74,
    D_80108F74, D_80108F54, D_80108F30, D_80108F0C,
    D_80108F0C, D_80108F0C, D_80108F30, D_80108EE8,
    D_80108FE0, D_80108EC8, D_80108EA4, func_80048230,
    D_80108E80, D_80108E60, D_80108E3C, D_80108E3C,
    D_80108E3C, D_80108E3C, func_80048230, D_80108EC8,
    D_80108EC8, D_80108EC8, D_80108E18, D_80109000,
    D_80108DF4, D_80108DF4, D_80108DF4, D_80108DF4,
    D_80108DF4, D_80108DF4, D_80109000, D_80108DF4,
    D_80108DF4, D_80108DD0, D_80108E60, D_80108DAC,
    D_80108DAC, D_80108F74, D_80108D8C, D_80108D68,
    D_80108D8C, D_80108D8C, D_80108D8C, D_80108D8C,
    D_80108D8C, D_80108D8C, D_80108D8C, D_80108D8C,
    D_80108D8C, D_80108D44, D_80108D24, D_80108D8C,
    D_80108D68, D_80108D00, D_80109000, D_80109000,
    D_80108CDC, D_80108CB8, D_80108C94, func_800AC9E0,
    func_800AC9E0, func_800AC9E0, D_80108C70, D_80108C4C,
    CAMERAObjDispatch, CAMERAObjDispatch, D_80108C2C, D_80108C2C,
    D_80108C08, D_80108BE4, D_80108BC0, D_80108BC0,
    D_80108B9C, D_80108B9C, D_80108B9C, D_80108B9C,
    D_80108B9C, D_80108B9C, D_80108B9C, func_80048230,
    D_80108EC8, D_80108EC8, D_80108C2C, D_80108B7C,
    D_80108B7C, D_80108DF4, D_80108D8C, D_80108D8C,
    D_80108B58, D_80108F30, D_8014B980, D_80108F74,
    D_8014BC54, D_8014BA5C, D_8014C2A4, D_80108F74,
    D_80108B58, D_8014BC54, D_80108B34, D_8014BB70,
    D_8014C140, RELOC_OBJ_SCEN, D_80108B10, D_8014BB78,
    D_8014C654, D_8014C654, D_8014C16C, D_80108F74,
    D_80108F54, D_80108D24, D_80109000, D_80108EC8,
    D_80108EC8, D_80108EC8, D_8014B998, D_80108FE0,
    D_80108D8C, ParticleFloorObjDispatch, D_80108FE0, D_80108FE0,
};
