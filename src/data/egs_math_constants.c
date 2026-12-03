/* EGS math constants (identity matrix and unit vectors). Retail .rdata 0x801088E0-0x80108970.
 * Names and sizes from the prototype SYPHON.MAP, placed by unchanged prototype bytes
 * (gEGSUnitVectorZ follows gEGSUnitVectorY as in the prototype); element types authored. */

const short gEGSMathIdentityMatrix[40] = {
    4096, 0, 0, 0, 4096, 0, 0, 0, 4096, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};

const int gEGSZeroVector[4] = {
    0, 0, 0, 0,
};

const int gEGSUnitVectorX[4] = {
    4096, 0, 0, 0,
};

const int gEGSUnitVectorY[4] = {
    0, 4096, 0, 0,
};

const int gEGSUnitVectorZ[4] = {
    0, 0, 4096, 0,
};
