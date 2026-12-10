

/* SF3 retail BIN/INIT.OVL +0xF468 (1,272 bytes): InitFunction_0F468. Placeholder offset name; no SF1/SF2
 * name is attested. Game camera setup: clears the camera block, runs the full camera setup (InitFunction_0F108)
 * with the rcos/rsin(0x19D) projection distance, copies the default mode, target and channel tables, resets the
 * per-channel state, scrim and target slots, then seeds move channel 0 (0xAD, then 0x33B twice) through
 * CameraSetMoveValue. Retail keeps an empty five-iteration counting loop after the channel registration calls;
 * it is reproduced as written. Fresh C from the SF3 disassembly; assembled with --expand-div for the projection
 * divide-trap checks. */
void InitFunction_0F1F4(void *cam0)
{
typedef struct { int32_t vx, vy, vz, pad; } SfGcVec;
typedef struct { int32_t w[8]; } SfGcBlock;
typedef struct { int32_t w[56]; } SfGcE0;
typedef struct {
    int32_t a, b;
    int32_t z[4];
    SfGcBlock block;
    uint8_t flag;
    uint8_t pad[3];
} SfGc3C;
typedef struct { int32_t value; int32_t pad[4]; } SfGc14;
typedef struct { uint8_t flag; uint8_t pad[0x43]; } SfGc44;
typedef struct { int32_t id; int32_t pad[8]; } SfGc24;
typedef struct {
    uint8_t pad00[0xA4];
    SfCameraMoveChannel *channels;
    SfCameraMoveScratch scratch;
    uint8_t padD8[0x14];
    SfGcBlock blockEC;
    int32_t word10C;
    SfGcBlock block110;
    int32_t word130;
    int32_t word134;
    uint8_t byte138;
    uint8_t pad139[3];
    int32_t word13C;
    SfGcE0 e0[15];
    SfGc3C x3c[18];
    uint8_t byte1298;
    uint8_t byte1299;
    uint8_t byte129A;
    uint8_t pad129B[0x21];
    SfGc14 x14[5];
    void *scrim[2];
    int32_t word1328;
    uint8_t byte132C;
    uint8_t pad132D[3];
    int32_t word137C;
    SfGc44 x44[5];
    uint8_t byte14D4;
    uint8_t byte14D5;
    uint8_t byte14D6;
    uint8_t pad14D7;
    int32_t word14D8;
    int32_t word14DC;
    int32_t word14E0;
    int32_t word14E4;
    int32_t word14E8;
    int32_t word14EC;
    SfGc24 x24[4];
    uint8_t pad1580[0x7C4];
} SfGameCam;

extern SfGcVec D_8015EDC8;
extern SfGcVec D_8015EDD8;
extern SfGcBlock D_8010F0D0;
extern SfGcE0 D_8010F630[15];
extern SfGc3C D_80110350[18];
extern uint8_t D_80121D44[];
extern uint8_t D_80121D4C[];
extern uint8_t D_80110884[];
extern uint8_t D_80122374;
extern int rcos(int a);
extern int rsin(int a);
extern uint8_t InitFunction_0F108(void *cam, void **display, SfGcVec *pos, SfGcVec *angle, int32_t fov,
                                  uint8_t *view, uint8_t priority, uint32_t seventh, int32_t infoCount,
                                  int32_t dataCount, uint8_t *mode, void *params, uint8_t activate, uint8_t show);
extern void func_800372A0(SfGameCam *cam, int32_t value, int32_t index, int32_t extra);

    SfGameCam *cam = (SfGameCam *)cam0;

    SfGcVec pos = D_8015EDC8;
    SfGcVec angle = D_8015EDD8;
    int32_t s;
    int32_t i;
    int32_t j;
    SfCameraMoveChannel *ch;

    if (cam != 0) {
        memset(cam, 0, sizeof(*cam));
        s = rcos(0x19D);
        InitFunction_0F108(cam, 0, &pos, &angle, s * 192 / rsin(0x19D), D_80121D44, 0, 0x960, 2, 9,
                           D_80110884, D_80121D4C, 0, 0);
        cam->blockEC = D_8010F0D0;
        cam->word10C = 0;
        cam->block110 = D_8010F0D0;
        cam->word130 = 0;
        cam->word134 = -1;
        cam->byte138 = 0;
        cam->word13C = 0;
        for (i = 0; i < 15; i++)
            cam->e0[i] = D_8010F630[i];
        for (i = 0; i < 18; i++)
            cam->x3c[i] = D_80110350[i];
        cam->byte1298 = 1;
        cam->byte1299 = 0;
        cam->byte129A = 1;
        for (j = 0; j < 18; j++) {
            cam->x3c[j].z[0] = 0;
            cam->x3c[j].z[1] = 0;
            cam->x3c[j].z[2] = 0;
            cam->x3c[j].z[3] = 0;
            cam->x3c[j].block = D_8010F0D0;
            cam->x3c[j].flag = 0;
        }
        for (i = 0; i < 5; i++)
            cam->x14[i].value = 0;
        func_800372A0(cam, 0x22, 0, 0);
        if (D_80122374)
            func_800372A0(cam, 0x1E0, 1, 0);
        else
            func_800372A0(cam, 0x160, 1, 0);
        func_800372A0(cam, 0x33B, 2, 0);
        func_800372A0(cam, 0x13, 3, 0);
        func_800372A0(cam, 0x80000001, 4, 0);
        for (i = 0; i < 5; i++)
            ;
        for (i = 0; i < 2; i++)
            cam->scrim[i] = 0;
        cam->word1328 = 0;
        cam->byte132C = 0;
        for (i = 0; i < 5; i++)
            cam->x44[i].flag = 0;
        cam->word137C = 0;
        cam->byte14D4 = 1;
        cam->byte14D5 = 1;
        cam->byte14D6 = 1;
        cam->word14D8 = 0;
        cam->word14DC = 0;
        cam->word14E0 = 0;
        cam->word14E8 = 0;
        for (i = 0; i < 4; i++)
            cam->x24[i].id = -1;
        cam->word14EC = 0;
        cam->scratch.packet_08.word[0] = 0xAD;
        cam->scratch.enabled_2c = 1;
        CameraSetMoveValue(&cam->channels->value_9c, &cam->channels->auxiliary_bc, cam->channels->word_04,
                           &cam->scratch);
        cam->scratch.packet_08.word[0] = 0x33B;
        cam->scratch.enabled_2c = 1;
        CameraSetMoveValue(&cam->channels->value_ac, &cam->channels->auxiliary_cc, cam->channels->word_04,
                           &cam->scratch);
        ch = cam->channels;
        cam->scratch.packet_08.word[0] = 0x33B;
        CameraSetMoveValue(&ch->value_0c, 0, ch->word_04, &cam->scratch);
        ch->state_1c.word[0] = 0;
        ch->state_1c.word[1] = 0;
        ch->state_1c.word[2] = 0;
        ch->state_2c.word[0] = 0;
        ch->state_2c.word[1] = 0;
        ch->state_2c.word[2] = 0;
    }
}
