/* INIT.OVL .data file offset 0x0FEF8-0x10230 (runtime 0x80168770, 824 bytes), 16 object(s).
 * Split at the addresses the overlay code references and at string literals. D_<address> names are
 * placeholders; <overlay>_<offset> label code addresses inside the overlay. Element types are storage
 * widths; the original declarations are not reconstructed. */

extern char InitFunction_02EDC[];
extern char iLevFileIRModel[];
extern char iLevFileMovies[];
extern char init_00020[];
extern char init_00028[];
extern char init_00030[];
extern char init_00038[];
extern char init_00040[];
extern char init_00048[];
extern char init_00050[];
extern char init_00058[];
extern char init_00060[];
extern char init_00068[];
extern char init_00070[];
extern char init_00078[];
extern char init_00080[];
extern char init_0008C[];
extern char init_00098[];
extern char init_000A0[];
extern char init_000A8[];
extern char init_000B0[];
extern char init_000BC[];
extern char init_000C4[];
extern char init_000CC[];
extern char init_000D4[];
extern char init_00350[];
extern char init_00404[];
extern char init_00410[];
extern char init_00420[];
extern char init_0042C[];
extern char init_00438[];
extern char init_00448[];
extern char init_00458[];
extern char init_00464[];
extern char init_00470[];
extern char init_0047C[];
extern char init_00488[];
extern char init_00494[];
extern char init_004A0[];
extern char init_004AC[];
extern char init_004B8[];
extern char init_004C4[];
extern char init_004D0[];
extern char init_00CF4[];
extern char init_00F8C[];
extern char init_01100[];
extern char init_012C4[];
extern char init_0150C[];
extern char init_01688[];
extern char init_017CC[];
extern char init_018D0[];
extern char init_019D4[];
extern char init_01AF4[];
extern char init_01C28[];
extern char init_01D44[];
extern char init_01E10[];
extern char init_01F14[];
extern char init_02018[];
extern char init_02238[];
extern char init_0230C[];
extern char init_025BC[];
extern char init_02750[];

unsigned int gLevelOverlays[43] = {
    (unsigned int)init_000D4, (unsigned int)init_000CC, (unsigned int)init_000C4, (unsigned int)init_000BC, (unsigned int)init_000B0, (unsigned int)init_000A8,
    (unsigned int)init_000A0, (unsigned int)init_00098, (unsigned int)init_0008C, (unsigned int)init_00080, (unsigned int)init_00078, (unsigned int)init_00070,
    (unsigned int)init_00068, (unsigned int)init_00060, (unsigned int)init_00058, (unsigned int)init_00050, (unsigned int)init_00048, (unsigned int)init_00040,
    (unsigned int)init_00038, (unsigned int)init_00030, (unsigned int)init_00028, (unsigned int)init_00058, (unsigned int)init_00058, (unsigned int)init_00020,
    (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020,
    (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020,
    (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020, (unsigned int)init_00020,
    (unsigned int)init_00020,
};
unsigned int LoadLevFileBlock[23] = {
    0x00000000, (unsigned int)init_00CF4, (unsigned int)init_00F8C, (unsigned int)init_01100, (unsigned int)init_012C4, (unsigned int)init_0150C,
    (unsigned int)init_01688, (unsigned int)init_017CC, (unsigned int)init_019D4, (unsigned int)init_01D44, (unsigned int)init_01E10, (unsigned int)init_01F14,
    (unsigned int)init_02018, (unsigned int)iLevFileIRModel, (unsigned int)init_0230C, (unsigned int)init_02750, (unsigned int)InitFunction_02EDC, (unsigned int)init_01C28,
    (unsigned int)init_018D0, (unsigned int)iLevFileMovies, (unsigned int)init_025BC, (unsigned int)init_01AF4, (unsigned int)init_02238,
};
unsigned int mBorderPaletteColors[4] = {
    0x14090840, 0x0914089E, 0x091414C0, 0x001F1FFF,
};
unsigned int gLoadingString = 0xFFFFFFFF;
unsigned int timeRunning = 0x00000000;
unsigned int mLevelLoadTime[43] = {
    0x00000071, 0x0000006B, 0x00000076, 0x0000006D, 0x00000076, 0x0000006F,
    0x0000006C, 0x00000069, 0x0000005F, 0x00000066, 0x00000073, 0x00000077,
    0x00000066, 0x0000003F, 0x0000006F, 0x0000006A, 0x0000007D, 0x0000006D,
    0x00000079, 0x00000065, 0x00000066, 0x00000053, 0x00000055, 0x0000006E,
    0x00000063, 0x0000007D, 0x00000066, 0x00000063, 0x00000069, 0x00000067,
    0x0000005F, 0x00000073, 0x00000081, 0x00000069, 0x00000078, 0x00000096,
    0x00000085, 0x00000078, 0x0000006E, 0x0000006E, 0x00000064, 0x00000078,
    0x000000A5,
};
unsigned int D_8016893C = 0x00000000;
unsigned int D_80168940 = 0x00000000;
unsigned int D_80168944[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
unsigned int gSpriteFnames[67] = {
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00410,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350,
    (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00350, (unsigned int)init_00404, (unsigned int)init_00350,
    0x00000000,
};
unsigned int gParticleTextureFnames[4] = {
    (unsigned int)init_00448, (unsigned int)init_00438, (unsigned int)init_0042C, (unsigned int)init_00420,
};
unsigned int gBulletTextureFnames[6] = {
    (unsigned int)init_00350, (unsigned int)init_00488, (unsigned int)init_0047C, (unsigned int)init_00470, (unsigned int)init_00464, (unsigned int)init_00458,
};
unsigned int gFootFxTextureFnames = (unsigned int)init_004A0;
unsigned int D_80168A8C = (unsigned int)init_00494;
unsigned int gLensFlareTextureFnames[4] = {
    (unsigned int)init_004D0, (unsigned int)init_004C4, (unsigned int)init_004B8, (unsigned int)init_004AC,
};
unsigned int gCameraAnimIds[2] = {
    0x00000000, 0x00000000,
};
