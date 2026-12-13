#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0xC4B8 (1,128 bytes): InitFunction_0C4B8. Placeholder offset name; no SF1/SF2
 * name is attested. Scrim setup: sets the camera's scrim flag depending on whether the level model is found,
 * then builds the thirteen DR_MOVE scrim primitives and their source rectangles and creates the scrim
 * animation. Fresh C from the SF3 disassembly. */
void InitFunction_0C254(uint8_t *camera)
{
typedef struct { int16_t x, y, w, h; } SfRect;
typedef struct { int16_t vx, vy; } SfDVec;
typedef struct { uint32_t tag; uint32_t code[5]; } SfDrMove;
typedef struct { void *next; int16_t flag; int16_t pad; SfDrMove prim; } SfScrimMove;

extern uint8_t *gLevData;
extern SfScrimMove mPMI[13];
extern SfRect D_8012A16C[13];
extern char D_80158C38[];
extern char D_80158C44[];
extern uint8_t *GameCameraCreateScrimAnim(uint8_t *camera, uint8_t *model);


    uint8_t *model = 0;
    uint8_t found = 0;
    uint8_t *anim;
    int i;
    SfScrimMove *m;

    if (camera == 0)
        return;
    for (i = 0; i < 2; i++) {
        switch (i) {
        case 0:
            LevelGetModel((uint32_t)D_80158C38, (uint32_t *)&model);
            break;
        case 1:
            LevelGetModel((uint32_t)D_80158C44, (uint32_t *)&model);
            break;
        }
        if (model) {
            anim = GameCameraCreateScrimAnim(camera, model);
            ((uint8_t **)(camera + 0x1320))[i] = anim;
            found = 1;
            *(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) |= 0x20000000;
        }
    }
    if (found)
        GameCameraSetScrimFlag(camera, 1);
    else
        ((void (*)(void *, int))GameCameraSetScrimFlag)(camera, -1);
    if (*(int16_t *)(gLevData + 0x54)) {
        SfDVec vram, tex;

        vram.vx = *(int16_t *)(gLevData + 0x54);
        vram.vy = *(int16_t *)(gLevData + 0x56);
        tex.vx = *(int16_t *)(gLevData + 0x58);
        tex.vy = *(int16_t *)(gLevData + 0x5A);
        D_8012A16C[0].x = vram.vx;        D_8012A16C[0].y = vram.vy;        D_8012A16C[0].w = 1; D_8012A16C[0].h = 0x40;
        D_8012A16C[1].x = vram.vx + 0x3F; D_8012A16C[1].y = vram.vy + 0x40; D_8012A16C[1].w = 1; D_8012A16C[1].h = 0x40;
        D_8012A16C[2].x = vram.vx;        D_8012A16C[2].y = vram.vy + 0x40; D_8012A16C[2].w = 1; D_8012A16C[2].h = 0x40;
        D_8012A16C[3].x = vram.vx;        D_8012A16C[3].y = vram.vy + 0x80; D_8012A16C[3].w = 1; D_8012A16C[3].h = 0x40;
        D_8012A16C[4].x = vram.vx + 0x3F; D_8012A16C[4].y = vram.vy + 0xC0; D_8012A16C[4].w = 1; D_8012A16C[4].h = 0x40;
        D_8012A16C[5].x = vram.vx;        D_8012A16C[5].y = vram.vy + 0xC0; D_8012A16C[5].w = 1; D_8012A16C[5].h = 0x40;
        for (i = 0; i < 6; i++) {
            SetDrawMove((SfDrawMove24View *)&mPMI[i].prim, (const SfRectangleWords8View *)&D_8012A16C[i], tex.vx + i, tex.vy);
            m = &mPMI[i];
            m->flag = 1;
            m->next = 0;
        }
        D_8012A16C[6].x = vram.vx + 1; D_8012A16C[6].y = vram.vy; D_8012A16C[6].w = 0x3F; D_8012A16C[6].h = 0x100;
        SetDrawMove((SfDrawMove24View *)&mPMI[6].prim, (const SfRectangleWords8View *)&D_8012A16C[6], vram.vx, vram.vy);
        mPMI[6].flag = 1;
        mPMI[6].next = 0;
        for (i = 7; i < 13; i++) {
            int16_t x = tex.vx - 7;

            D_8012A16C[i].x = x + i;
            D_8012A16C[i].y = tex.vy;
            D_8012A16C[i].w = 1;
            D_8012A16C[i].h = 0x40;
        }
        SetDrawMove((SfDrawMove24View *)&mPMI[7].prim, (const SfRectangleWords8View *)&D_8012A16C[7], vram.vx + 0x3F, vram.vy + 0x40);
        mPMI[7].flag = 1;
        mPMI[7].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[8].prim, (const SfRectangleWords8View *)&D_8012A16C[8], vram.vx + 0x3E, vram.vy + 0x40);
        mPMI[8].flag = 1;
        mPMI[8].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[9].prim, (const SfRectangleWords8View *)&D_8012A16C[9], vram.vx + 0x3F, vram.vy);
        mPMI[9].flag = 1;
        mPMI[9].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[10].prim, (const SfRectangleWords8View *)&D_8012A16C[10], vram.vx + 0x3F, vram.vy + 0xC0);
        mPMI[10].flag = 1;
        mPMI[10].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[11].prim, (const SfRectangleWords8View *)&D_8012A16C[11], vram.vx + 0x3E, vram.vy + 0xC0);
        mPMI[11].flag = 1;
        mPMI[11].next = 0;
        SetDrawMove((SfDrawMove24View *)&mPMI[12].prim, (const SfRectangleWords8View *)&D_8012A16C[12], vram.vx + 0x3F, vram.vy + 0x80);
        mPMI[12].flag = 1;
        mPMI[12].next = 0;
        GameCameraSetScrimFR(camera, 1);
    } else {
        GameCameraSetScrimFR(camera, 0);
    }
}