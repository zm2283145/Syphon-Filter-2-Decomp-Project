#include "sf/recovered.h"

/* Bulk sweep round 32: INIT overlay routine. Compiled with gcc-2.7.2-psx and checked against its retail
 * INIT.OVL offset and SHA-256. */

/* ModelStreamInit: Opens the level model hog for streaming, reads its directory, allocates the HMD cache and records each model block header. */
void ModelStreamInit(int32_t count) {
    extern int32_t D_8013BF10;
    extern SfHogSectorHeaderView *gModelStreamHeader;
    extern SfHog D_8011F9E8;
    extern char D_80158D54[];
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern SfAddress D_8011F328;
    extern SfAddress gModelHogs[];
    extern uint8_t gModelHeaders[][0x28];
    extern int32_t D_8013BF04;
    extern void EGSAnimCreateHMDCache(void *, int32_t *, int32_t);
    char name[40];
    SfAddress block;
    SfHogSectorHeaderView *dir;
    int32_t i;
    int32_t n;
    SfAddress *file;
    if ((int16_t)gHMDVertTriplets < 100) gHMDVertTriplets = 100;
    D_8013BF10 = 0;
    D_8011F9E8.header = (SfAddress)(gModelStreamHeader = (SfHogSectorHeaderView *)EGSMemMalloc(0x80));
    dir = (SfHogSectorHeaderView *)EGSMemMalloc(0x800);
    sprintf(name, D_80158D54, gLevelNames[gSysInfo]);
    file = &D_8011F328;
    EGSFileOpen(name, file);
    EGSFileReadHogDirectory((SfFileSlot *)D_8011F328, dir);
    EGSFileClose(file);
    EGSMiscMemcpy(gModelStreamHeader, dir, 0x20);
    OpenHogForStreaming(name, gModelStreamHeader);
    EGSMemFree((SfAddress)dir);
    for (i = 0; i < count; i++) {
        gModelHogs[i] = EGSMemMalloc(0x4000);
        EGSAnimCreateHMDCache(gModelHeaders[i], &D_8013BF04, 5);
    }
    n = EGSHogGetBlockCount(&D_8011F9E8);
    for (i = 0; i < n; i++) {
        EGSHogGetBlockName(&D_8011F9E8, i, &block);
    }
}
