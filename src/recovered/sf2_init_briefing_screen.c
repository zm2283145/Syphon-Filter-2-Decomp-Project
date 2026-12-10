#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x4198 (1,212 bytes): InitFunction_04198. Placeholder offset name; no SF3 or SF2
 * name is attested. Mission briefing screen setup: its opening (briefing window, title lines and up to two
 * objective strings drawn into the init heap's text sprites) follows SF1's authored LevelShowBriefing
 * (SF1 INIT 0x8014D5A0), and SF3 adds the plasma backdrop, its POLY_FT4, the title border/grid packets and
 * five shaded border lines. Fresh C from the SF3 disassembly; assembled with --expand-div for the
 * divide-trap checks of the line shading. */
void InitFunction_04250(void)
{
typedef struct {
    uint32_t type : 8;
    uint32_t flag : 1;
    uint32_t mode : 7;
    uint32_t width : 8;
    uint32_t height : 8;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    int32_t speed;
} SfInitPlasma;

typedef struct {
    char *lines[3];
    int32_t count;
    char *objectives[2];
} SfInitBriefing;


    extern int32_t InitGlobal_80117478[];
    extern SfInitBriefing *menuValues_80122318;
    extern uint8_t *gInitHeap;
    extern uint8_t *menuDisplay;
    extern char D_8015EBA8[];
    extern uint8_t D_8015EA5C[];
    extern uint8_t D_8016EB64[];
    extern uint8_t D_8016EE08[21][48];
    extern uint8_t D_8016F1F8[42][24];
    extern uint8_t D_8016F5E8[44][24];
    extern uint8_t D_8016FA08[48];
    extern uint8_t D_8016FA38[5][24];
    extern SfInitPlasma D_8016FEE0;
    extern void MenuCallee_80062D10(int32_t a, int32_t b);
    extern int32_t TextAddWindow(int32_t x, int32_t y, int32_t w, int32_t h);
    extern int sprintf(char *out, const char *format, ...);
    extern int32_t TextAddString(int32_t window, char *text, int32_t a, void *sprites);
    extern int strlen(const char *s);
    extern int32_t TextStringLength(int32_t string, int32_t a);
    extern void PlasmaInitPalette(int32_t count, void *keys);
    extern void PlasmaInit(SfInitPlasma *plasma, int32_t width, int32_t height, int32_t type);
    extern void MenuPlasmaCallee_800C5168(SfInitPlasma *plasma, uint8_t *sprite, int32_t a, int32_t b);
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    extern void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0, uint32_t xy1);
    extern void TitleCallee_80064664(int32_t kind, void *style, void *frame, void *line, void *packets);
    extern void TitleCallee_80064858(void *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    char text[80];
    int32_t i;
    int32_t count;
    int32_t len;
    uint8_t *sprites;
    int32_t k;
    int32_t r;
    int32_t g;
    int32_t b;
    int32_t d;
    uint8_t *line;

    MenuCallee_80062D10(0, 8);
    InitGlobal_80117478[0] = TextAddWindow(-155, -90, 310, 170);
    TextSetWindowColor(InitGlobal_80117478[0], 110, 130, 200);
    sprintf(text, D_8015EBA8, menuValues_80122318->lines[0], menuValues_80122318->lines[1],
            menuValues_80122318->lines[2]);
    TextAddString(InitGlobal_80117478[0], text, -1, 0);
    if (gInitHeap != 0) {
        count = menuValues_80122318->count;
        len = 0;
        if (count >= 3)
            count = 2;
        for (i = 0; i < count; i++)
            len += strlen(menuValues_80122318->objectives[i]);
        sprites = gInitHeap;
        TextSpriteInitialize(sprites, len);
        for (i = 0; i < count; i++)
            sprites += TextStringLength(TextAddString(InitGlobal_80117478[0], menuValues_80122318->objectives[i], -1, sprites), 0) * 16;
        gInitHeap = sprites;
    }
    PlasmaInitPalette(4, D_8016EB64);
    PlasmaInit(&D_8016FEE0, 10, 32, 26);
    D_8016FEE0.b4 = 8;
    D_8016FEE0.b6 = 4;
    D_8016FEE0.b5 = 16;
    D_8016FEE0.b7 = 16;
    D_8016FEE0.mode |= 2;
    D_8016FEE0.mode |= 1;
    D_8016FEE0.speed = 0xF33;
    MenuPlasmaCallee_800C5168(&D_8016FEE0, D_8016FA08, 1, 2);
    *(uint32_t *)(D_8016FA08 + 16) = 0x004DFF7F;
    *(uint32_t *)(D_8016FA08 + 24) = 0x0056FF7F;
    *(uint32_t *)(D_8016FA08 + 32) = 0x004DFFEA;
    *(uint32_t *)(D_8016FA08 + 40) = 0x0056FFEA;
    *(uint32_t *)(D_8016FA08 + 12) = 0x2C404040;
    D_8016FA08[15] |= 2;
    EGSDisplayAddPoly(menuDisplay, D_8016FA08);
    TitleCallee_80064664(21, D_8015EA5C, D_8016EE08, D_8016F1F8, &D_8016FEE0);
    TitleCallee_80064858(D_8016F5E8, 27, 17, -167, 167, -93, 75, 11, 3);
    for (i = 0; i < sizeof(D_8016EE08) / sizeof(D_8016EE08[0]); i++)
        EGSDisplayAddPoly(menuDisplay, D_8016EE08[i]);
    for (i = 0; i < sizeof(D_8016F1F8) / sizeof(D_8016F1F8[0]); i++)
        EGSDisplayAddPoly(menuDisplay, D_8016F1F8[i]);
    for (i = 0; i < 44; i++)
        EGSDisplayAddPoly(menuDisplay, D_8016F5E8[i]);
    line = D_8016FA38[0];
    b = 100 << 16;
    for (k = 0; k < 10; line += 24, k += 2) {
        if (k == 0) {
            r = 20;
            g = 60;
        } else {
            d = 8 - k;
            r = d * 30 / (9 - k) + 20;
            g = d * 60 / (9 - k) + 60;
        }
        EGSDisplayBuildLineF(line, b + (g << 8) + r, 0x04000400, 0x04000400);
        *(uint16_t *)(line + 6) = 1;
        line[15] |= 2;
        EGSDisplayAddPoly(menuDisplay, line);
    }
}