#include "sf/recovered.h"

void ParticleWind(void)
{
    extern int16_t phaseY0, phaseY1, phase1, phase3, phase5, phase7;
    extern uint16_t phase0, phase2, phase4, phase6;
    struct {
        volatile int32_t x, y, z;
        uint8_t reserved[124];
    } work;
    register int32_t y0 __asm__("$16") = phaseY0;
    register int32_t y1 __asm__("$15") = phaseY1;
    register uint32_t wave0 __asm__("$13") = phase0;
    register int32_t wave1 __asm__("$14") = phase1;
    register uint32_t wave2 __asm__("$11"), wave4 __asm__("$8"), wave6 __asm__("$4");
    register int32_t wave3 __asm__("$12"), wave5 __asm__("$10"), wave7 __asm__("$9");
    register int32_t sinDirection __asm__("$7");
    register int32_t cosDirection __asm__("$24");
    register int32_t x __asm__("$5"), z __asm__("$6");
    register int32_t firstStrength __asm__("$3");
    register int32_t middleStrength __asm__("$2");
    register int32_t lastStrength __asm__("$3");
    register int32_t firstDeltaZ __asm__("$4"), firstDeltaX __asm__("$2");
    register int32_t middleDeltaX __asm__("$4"), middleDeltaZ __asm__("$3");
    register int32_t lastDeltaX __asm__("$2"), lastDeltaZ __asm__("$3");
    register int32_t firstCosine __asm__("$24"), height0 __asm__("$3");
    register int32_t firstSine __asm__("$2"), height1 __asm__("$2");
    register int32_t sine __asm__("$3"), cosine __asm__("$2");
    register uint32_t cosineIndex __asm__("$4"), lastIndex __asm__("$3");
    register int32_t xStep __asm__("$2"), zStep __asm__("$2");
    register int32_t finalSine __asm__("$2"), finalCosine __asm__("$3");
    register uint32_t index __asm__("$2");

#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define AFTER_STORES(a, b) \
    __asm__ volatile ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b) : "memory")
#define TABLE_INDEX(phase) (((phase) >> 6) & 62)
#define TABLE_LOAD(result, index) \
    __asm__ volatile ("lh %0,cosTable(%1)" : "=r"(result) : "r"(index))
#define LOOKUP(result, phase) TABLE_LOAD(result, TABLE_INDEX(phase))
#define READ_TABLE(result, offset) \
    __asm__ volatile ("lh %0,cosTable+" #offset : "=r"(result))
#define STORE_WIND(offset, value) \
    __asm__ volatile ("sw %0,particleWind+" #offset : : "r"(value) : "memory")
/* Keep the final LO reads after their intervening phase stores. The x and z
 * inputs ensure the previous C products have been consumed first. */
#define START_PRODUCT(strength, direction) \
    __asm__ volatile ("mult %0,%1" : : "r"(strength), "r"(direction), "r"(x), "r"(z) : "memory")
#define FINISH_PRODUCT(value) \
    __asm__ volatile ("mflo %0" : "=r"(value) : : "memory")
    BIND2(y0, y1);
    BIND2(wave0, wave1);
    READ_TABLE(sinDirection, 24);
    LOOKUP(height0, y0 + 1024);
    BIND1(height0);
    index = TABLE_INDEX(y1 + 1024);
    BIND1(index);
    sinDirection = -sinDirection;
    BIND1(sinDirection);
    TABLE_LOAD(height1, index);
    work.y = (-height0 >> 3) + (-height1 >> 3);
    LOOKUP(firstCosine, wave0);
    LOOKUP(firstSine, wave1 + 1024);
    firstStrength = firstCosine + 16384;
    BIND2(firstStrength, firstSine);
    firstStrength -= firstSine;
    BIND1(firstStrength);
    firstStrength >>= 6;
    BIND1(firstStrength);
    firstDeltaZ = firstStrength * sinDirection;
    BIND1(firstDeltaZ);
    READ_TABLE(cosDirection, 8);
    BIND1(cosDirection);
    firstDeltaX = firstStrength * cosDirection;
    wave2 = phase2;
    wave3 = phase3;
    BIND2(wave2, wave3);
    z = firstDeltaZ >> 13;
    cosineIndex = TABLE_INDEX(wave2);
    BIND2(z, cosineIndex);
    work.z = z;
    x = firstDeltaX >> 13;
    BIND1(x);
    index = TABLE_INDEX(wave3 + 1024);
    BIND2(index, x);
    work.x = x;
    BIND2(x, z);

    TABLE_LOAD(sine, index);
    TABLE_LOAD(cosine, cosineIndex);
    sine -= 16384;
    BIND2(sine, cosine);
    middleStrength = (cosine - sine) >> 6;
    BIND1(middleStrength);
    middleDeltaX = middleStrength * cosDirection;
    BIND2(middleDeltaX, sinDirection);
    middleDeltaZ = middleStrength * sinDirection;
    wave4 = phase4;
    wave5 = phase5;
    BIND2(wave4, wave5);
    xStep = middleDeltaX >> 14;
    BIND1(xStep);
    x -= xStep;
    cosineIndex = TABLE_INDEX(wave4);
    BIND2(x, cosineIndex);
    work.x = x;
    zStep = middleDeltaZ >> 14;
    BIND1(zStep);
    z += zStep;
    BIND1(z);
    index = TABLE_INDEX(wave5 + 1024);
    BIND2(index, z);
    work.z = z;
    BIND2(x, z);

    TABLE_LOAD(sine, index);
    TABLE_LOAD(cosine, cosineIndex);
    sine -= 16384;
    BIND2(sine, cosine);
    middleStrength = (cosine - sine) >> 6;
    BIND1(middleStrength);
    middleDeltaX = middleStrength * cosDirection;
    BIND2(middleDeltaX, sinDirection);
    middleDeltaZ = middleStrength * sinDirection;
    wave7 = phase7;
    BIND1(wave7);
    y0 += 50;
    y1 += 75;
    BIND2(y0, y1);
    xStep = middleDeltaX >> 14;
    BIND1(xStep);
    wave6 = phase6;
    BIND2(wave6, wave7);
    x += xStep;
    work.x = x;
    zStep = middleDeltaZ >> 14;
    BIND1(zStep);
    z -= zStep;
    lastIndex = TABLE_INDEX(wave6);
    BIND1(lastIndex);
    index = TABLE_INDEX(wave7 + 1024);
    BIND2(index, lastIndex);
    work.z = z;
    BIND2(x, z);

    TABLE_LOAD(finalSine, index);
    TABLE_LOAD(finalCosine, lastIndex);
    finalSine -= 16384;
    BIND2(finalSine, finalCosine);
    lastStrength = finalCosine - finalSine;
    BIND1(lastStrength);
    lastStrength >>= 6;
    BIND1(lastStrength);
    START_PRODUCT(lastStrength, cosDirection);
    phaseY0 = y0;
    phaseY1 = y1;
    AFTER_STORES(wave0, wave1);
    wave0 += 3;
    wave1 += 4;
    BIND2(wave0, wave1);
    phase0 = wave0;
    AFTER_STORES(wave2, wave3);
    wave2 += 36;
    wave3 += 48;
    wave4 += 48;
    wave5 += 60;
    wave6 += 20;
    wave7 += 28;
    BIND2(wave6, wave7);
    FINISH_PRODUCT(lastDeltaX);
    phase1 = wave1;
    phase2 = wave2;
    START_PRODUCT(lastStrength, sinDirection);
    phase3 = wave3;
    phase4 = wave4;
    phase5 = wave5;
    AFTER_STORES(x, lastDeltaX);
    x -= lastDeltaX >> 14;
    work.x = x;
    work.y = 0;
    STORE_WIND(0, x);
    __asm__ volatile ("sw $0,particleWind+4" : : : "memory");
    phase6 = wave6;
    phase7 = wave7;
    FINISH_PRODUCT(lastDeltaZ);
    zStep = lastDeltaZ >> 14;
    BIND1(zStep);
    z -= zStep;
    work.z = z;
    STORE_WIND(8, z);
#undef FINISH_PRODUCT
#undef START_PRODUCT
#undef STORE_WIND
#undef READ_TABLE
#undef LOOKUP
#undef TABLE_LOAD
#undef TABLE_INDEX
#undef AFTER_STORES
#undef BIND2
#undef BIND1
}
