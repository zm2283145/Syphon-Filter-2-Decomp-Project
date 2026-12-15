#include "sf/recovered.h"

void EGSFaceListInit(char *list, short count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (i < count - 1)
            *(char **)(list + i * 48 + 4) = list + (i + 1) * 48;
        else
            *(char **)(list + i * 48 + 4) = 0;
    }
}

void EGSFastInitFaceList(void *d_arg)
{
    typedef struct { uint8_t pad[0xf4]; uint8_t *faceList; } DisplayInfo;
    extern uint8_t *gFaceCache;
    DisplayInfo *d = d_arg;
    gFaceCache = d->faceList;
    EGSFaceListInit(d->faceList, 150);
}

void EGSDisplaySetFlashTime(int t)
{
    extern int gFlashEffect;
    extern int gFlashIntensity[];
    gFlashEffect = t;
    gFlashIntensity[0] = 120;
}

void *EGSDisplayInitTextureAnimation(void *textures, void *target, int type, int32_t user, int frame)
{
    typedef struct EGSTextureAnimation {
        struct EGSTextureAnimation *node;
        uint8_t type;
        uint8_t speed;
        uint8_t count;
        uint8_t pad;
        short frame;
        short pad2;
        int32_t timer;
        void *textures;
        void *target;
        int32_t user;
    } EGSTextureAnimation;
    extern EGSTextureAnimation *gTextureAnimationList;
    extern void *EGSMemMalloc_l(int size) __asm__("EGSMemMalloc");
    extern EGSTextureAnimation *EGSListAdd_l(EGSTextureAnimation **list, EGSTextureAnimation *node) __asm__("EGSListAdd");
    EGSTextureAnimation *anim = EGSMemMalloc_l(sizeof(EGSTextureAnimation));

    anim->speed = 16;
    anim->textures = textures;
    anim->target = target;
    anim->type = type;
    anim->count = 64;
    if (frame >= 0) {
        anim->frame = frame;
    } else {
        anim->frame = 0;
    }
    anim->user = user;
    anim->timer = 0;
    anim->node = EGSListAdd_l(&gTextureAnimationList, anim);
    return anim;
}

void EGSDisplayGetSectorRotBoxList(int *anim, int *count, int **boxes)
{
    int *list = 0;
    char *sector;
    if (anim == 0)
        return;
    sector = *(char **)(anim[4] + 0x20);
    if (sector != (char *)-1)
        list = *(int **)(sector + 0x84);
    if (list == 0 || anim[0] == 0) {
        *count = 0;
        *boxes = 0;
    } else {
        *count = list[0];
        *boxes = list + 1;
    }
}

/* Clear display state, then flush each camera in the active array. */
void EGSDisplayStopLevel(void)
{
    typedef struct SfStopCamera {
        uint8_t head[6];
        uint16_t flags;
        uint8_t mid[0xA0 - 8];
        int32_t word_a0;
        uint8_t tail[0x1E0 - 0xA4];
    } SfStopCamera;
    extern SfStopCamera sfStopCameras[] __asm__("gCameraArray");
    extern uint16_t sfStopCameraCount __asm__("gCameraID");
    extern uint8_t sfStopFogScrim __asm__("sf_fog_scrim_registered_byte");
    extern int32_t sfStopTexAnim __asm__("gTextureAnimationList");
    extern int32_t sfStopFlashlight __asm__("gFlashlightList");
    extern int32_t sfStopPointSource __asm__("gPointSourceList");
    extern int32_t sfStopFlashEffect __asm__("gFlashEffect");
    extern void sfStopFlush(SfStopCamera *camera) __asm__("EGSDisplayFlushCamera");
    extern uint16_t resetFlags;
    extern int32_t resetWord;
    extern volatile uint16_t cameraFlags;
    int32_t i;
    register unsigned flags __asm__("$2") = cameraFlags;
    register uint16_t first __asm__("$3") = flags & 0xFFEE;
    register uint16_t final __asm__("$2") = flags & 0xFF2E;
    cameraFlags = first;
    cameraFlags = final;
    /* Keep the initial camera count read after both flag stores. */
    __asm__("" : "=m"(sfStopCameraCount) : "m"(cameraFlags), "m"(sfStopCameraCount));
    sfStopFogScrim = 0;
    sfStopTexAnim = 0;
    sfStopFlashlight = 0;
    sfStopPointSource = 0;
    sfStopFlashEffect = 0;
    resetFlags = 0;
    resetWord = 0;
    for (i = 0; i < sfStopCameraCount; i++) {
        sfStopFlush(&sfStopCameras[i]);
    }
}

/* Adapted from SF1 reconstructed C; all offsets are bounded retail observations. */
uint32_t EndFlash(uint8_t *flash)
{
    uint32_t result;
    *(uint32_t *)(uintptr_t)*(uint32_t *)(flash + 28) = 0;
    result = flash[10] & 0xEF;
    flash[10] = (uint8_t)result;
    return result;
}

void EGSAnimGunFlash(unsigned char *anim, int type)
{
    extern char gDLA_npc_gun_flash[];
    int *flash = *(int **)(anim + 0x1c);
    if (flash[0] == 0) {
        flash[0] = (int)gDLA_npc_gun_flash;
        anim[10] |= 0x10;
        if (type != 666)
            EGSDisplayQueueInterrupt((SfAddress)EndFlash, type, (uint32_t)anim);
        *(int *)(*(char **)(anim + 0x10) + 0x1c) = 0x304050;
    }
}

void EGSAnimGunFlash2(char *anim, int b, unsigned int color)
{
    extern void EGSAnimGunFlash(char *, int, unsigned int);
    EGSAnimGunFlash(anim, b, color);
    *(unsigned int *)(*(char **)(anim + 0x10) + 0x1c) = color & 0xffffff;
}

/* Adapted from SF3's MIT-licensed C at ba141da, derived from an SF1 source lead. */
SfAddress EGSDisplayGetPointSector(const uint8_t *display,
                                   const int32_t *position)
{
    const uint8_t *node = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(display + 0x8c);
    while (node) {
        SfAddress object = *(const SfAddress *)node;
        const uint8_t *region = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(uintptr_t)(object + 0x10u);
        if ((*(const uint32_t *)(region + 0x28) & 0x01000000u) != 0u) {
            int32_t type = *(const int16_t *)(uintptr_t)
                (*(const SfAddress *)(region + 0x20) + 2u);
            if (type != -1 && type != 240) {
                int32_t x = position[0];
                if (*(const int32_t *)region < x &&
                    x < *(const int32_t *)(region + 0x10)) {
                    int32_t z = position[2];
                    if (*(const int32_t *)(region + 8) < z &&
                        z < *(const int32_t *)(region + 0x18)) {
                        return object;
                    }
                }
            }
        }
        node = (const uint8_t *)(uintptr_t)*(const SfAddress *)(node + 8);
    }
    return 0;
}

void InitDamagePolys(void)
{
    extern char gDamagePolys[];
    extern int gDamagePolyPtr;
    int i;
    for (i = 59 * 56; i >= 0; i -= 56)
        *(int *)(gDamagePolys + i + 0x20) = 0;
    gDamagePolyPtr = 0;
}

/* EGSDisplayRegisterDamage: registers a bullet-hole decal: takes the next of 60 damage polys (wrapping gDamagePolyPtr), initialises the pool on first use (D_8011ED40), stores owner, CLUT/tpage/uv words from the texture record, and builds the four corners from the hit position and two normalised cross-product axes (OuterProduct12 + GTEMath_VectorNormal) scaled by >>9 (>>8 for owner 666), y negated. Port of the SF1 claude/sf1-match-main round-4 body with the SF2 init flag */
void EGSDisplayRegisterDamage(void *posPtr, void *dirPtr, void *normalPtr, void *texPtr, void *ownerPtr)
{
    typedef struct SfRdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfRdVec;
    typedef struct SfRdSVec {
        int16_t vx;
        int16_t vy;
        int16_t vz;
        int16_t pad;
    } SfRdSVec;
    typedef struct SfRdPoly {
        SfRdSVec v[4];
        int32_t active;
        void *owner;
        int32_t uv[4];
    } SfRdPoly;
    typedef struct SfRdTex {
        uint8_t pad00[16];
        uint16_t px;
        uint16_t py;
        uint16_t pw;
        uint16_t ph;
        uint8_t pad18[4];
        uint16_t cx;
        int16_t cy;
    } SfRdTex;
    extern int32_t sfRdPtr __asm__("gDamagePolyPtr");
    extern SfRdPoly sfRdPolys[] __asm__("gDamagePolys");
    extern uint8_t D_8011ED40;
#define pos ((SfRdVec *)posPtr)
#define dir ((SfRdVec *)dirPtr)
#define normal ((SfRdVec *)normalPtr)
#define tex ((SfRdTex *)texPtr)
#define ownerId ((int32_t)ownerPtr)
    SfRdVec a;
    SfRdVec b;
    SfRdPoly *d;
    int32_t shift;
    int32_t u;
    int32_t w;
    uint16_t py;
    int16_t h;
    int32_t v;
    int32_t t;
    int32_t x;
    int32_t s;
    int32_t tp;

    d = &sfRdPolys[sfRdPtr++];
    shift = 9;
    u = tex->px & 0x3F;
    w = tex->pw * 2 - 1;
    py = tex->py;
    h = tex->ph - 1;
    if (ownerId == 666) {
        shift = 8;
    }
    if (D_8011ED40) {
        InitDamagePolys();
        D_8011ED40 = 0;
    }
    if (sfRdPtr == 60) {
        sfRdPtr = 0;
    }
    d->active = 1;
    d->owner = ownerPtr;
    t = ((tex->cy << 6) | ((tex->cx >> 4) & 0x3F)) << 16;
    v = py & 0xFF;
    d->uv[0] = t + (v << 8) + u * 2;
    x = ((v + h) << 8) + u * 2;
    tp = ((tex->px & 0x3FF) >> 6) | 0x80;
    s = ((((py >> 4) & 0x10) | tp | ((py & 0x200) * 4)) << 16) + (v << 8) + u * 2
        + (int16_t)w;
    d->uv[2] = x;
    d->uv[3] = x + (int16_t)w;
    d->uv[1] = s;
    OuterProduct12(dir, normal, &a);
    if (a.vx == 0 && a.vy == 0 && a.vz == 0) {
        OuterProduct12(dir, pos, &a);
    }
    GTEMath_VectorNormal((uint32_t)&a, (uint32_t)&a);
    OuterProduct12(&a, dir, &b);
    GTEMath_VectorNormal((uint32_t)&b, (uint32_t)&b);
    a.vx >>= shift;
    a.vy >>= shift;
    a.vz >>= shift;
    b.vx >>= shift;
    b.vy >>= shift;
    b.vz >>= shift;
    d->v[0].vx = pos->vx - a.vx + b.vx;
    d->v[0].vy = -(pos->vy - a.vy + b.vy);
    d->v[0].vz = pos->vz - a.vz + b.vz;
    d->v[1].vx = pos->vx + a.vx + b.vx;
    d->v[1].vy = -(pos->vy + a.vy + b.vy);
    d->v[1].vz = pos->vz + a.vz + b.vz;
    d->v[2].vx = pos->vx + a.vx - b.vx;
    d->v[2].vy = -(pos->vy + a.vy - b.vy);
    d->v[2].vz = pos->vz + a.vz - b.vz;
    d->v[3].vx = pos->vx - a.vx - b.vx;
    d->v[3].vy = -(pos->vy - a.vy - b.vy);
    d->v[3].vz = pos->vz - a.vz - b.vz;
#undef pos
#undef dir
#undef normal
#undef tex
#undef ownerId
}

void EGSDisplayRegisterFootprint(uint8_t *footprint, int texture, int sector)
{
    typedef struct SfFootVector { int x, y, z; } SfFootVector;
    extern void EGSDisplayRegisterDamage(SfFootVector *position, int sector, SfFootVector *normal, int texture, int type);
    SfFootVector normal;
    SfFootVector position;
    position.x = *(int *)(footprint + 20);
    position.y = *(int *)(footprint + 24);
    position.z = *(int *)(footprint + 28);
    position.y = -position.y;
    normal.x = *(short *)(footprint + 4);
    normal.y = *(short *)(footprint + 10);
    normal.z = *(short *)(footprint + 16);
    normal.y = -normal.y;
    normal.x = -normal.x;
    normal.y = -normal.y;
    normal.z = -normal.z;
    EGSDisplayRegisterDamage(&position, sector, &normal, texture, 666);
}

void EGSDisplayRemoveDamage(int object)
{
    extern struct { char pad[0x20]; int active; int object; char pad2[0x10]; } gDamagePolys[];
    int i;
    for (i = 0; i < 60; i++) {
        if (gDamagePolys[i].object == object)
            gDamagePolys[i].active = 0;
    }
}

/* Bulk-sweep round 4: ranked near misses refined into exact MAIN C. */

/* Called through the EGSDisplayHASetCurrentFrame alias in EGSDisplayHAStart3.
 * Looks up the gobj's HA animation, then walks its frame records until it
 * finds the requested frame code; returns 0x2D with no animation, 0x2E at the
 * 0xFC end marker. */
int32_t EGSDisplayHASetCurrentFrame(uint8_t *gobj, int32_t type, int32_t id) {
    uint8_t *ha;
    uint8_t *hdr;
    uint8_t *s;
    int32_t code;
    uint32_t bits;
    uint32_t hi;
    int32_t i;
    uint8_t c;

    ha = EGSDisplayGetHA(gobj, type);
    hdr = *(uint8_t **)(*(uint8_t **)(gobj + 0x10) + 0x20);
    if (ha == 0) {
        return 0x2D;
    }
    s = *(uint8_t **)(ha + 0xC);
    for (;;) {
        if ((s[0] >> 4) != 0xF) {
            return 0;
        }
        code = s[1];
        if (code == id) {
            *(uint8_t **)(ha + 0x10) = s;
            *(int32_t *)(ha + 0x14) = code;
            return 0;
        }
        if (code == 0xFC) {
            return 0x2E;
        }
        s += 2;
        hi = s[0];
        bits = s[1] | (hi << 8);
        s += 2;
        for (i = 0; i < *(int32_t *)(hdr + 4); i++, bits >>= 1) {
            c = *s;
            if (bits & 1) {
                if (!(c & 0x80)) {
                    s += 2;
                } else if (c & 0x40) {
                    s += 4;
                } else if (!(c & 0x20)) {
                    s += 3;
                } else {
                    s += 6;
                }
                if (code == 1 || i == 0) {
                    s += 3;
                }
            }
        }
    }
}

/* Claude MAIN matcher round 13: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* EGSDisplaySetAlternateViewpoint: mirrors the view matrix (negates m[i][2] and m[i][0]), clears the alternate-view flag word and copies the matrix into the view record behind it, sets the view (GsSetView2) and the GTE (EGSDisplaySetupGTE, identity) and saves GsWSMATRIX; then undoes the mirror, sets the view again, saves the plain GsWSMATRIX and resets the GTE. The flag and view matrix are one record (flag +0, matrix +4). Port of the SF3 matcher's reconstruction (Syphon-Filter-3-Decomp-Project claude/sf3-match-main) */
void EGSDisplaySetAlternateViewpoint(void *view)
{
    typedef struct SfAltMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfAltMatrix;
    typedef struct SfAltView { int32_t flag; SfAltMatrix view; } SfAltView;
    extern SfAltView D_80120850;
    extern uint8_t D_8011FB84[];
    extern SfAltMatrix D_801208A0;
    extern SfAltMatrix D_801208E0;
    extern SfAltMatrix D_8013CC50;
    extern void GsSetView2(void *view);
    extern void EGSDisplaySetupGTE(void *matrix);
    extern uint8_t gEGSIdentityMatrix[];
    SfAltMatrix *m = view;

    D_80120850.flag = 0;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
    D_80120850.view = *m;
    GsSetView2(D_8011FB84);
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
    D_801208A0 = D_8013CC50;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
    D_80120850.view = *m;
    GsSetView2(D_8011FB84);
    D_801208E0 = D_8013CC50;
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
}

/* Adapted from the SF1 project's MIT-licensed upstream_named_reuse.c. */
void EGSDisplayPointSourceInit(uint8_t *light)
{
    *(uint32_t *)(light + 0) = 0;
    *(uint32_t *)(light + 8) = 0;
    *(uint32_t *)(light + 12) = 0;
    *(uint16_t *)(light + 22) = 0;
}

/* Adapted from the SF1 project's MIT-licensed upstream-reuse C. */
void EGSDisplayPointSourceFrame(uint32_t *light, SfAddress frame)
{
    light[1] = frame;
}

void EGSDisplayPointSourceParams(uint8_t *light, int16_t parameter,
                                  uint32_t value)
{
    *(uint16_t *)(light + 22) = parameter;
    *(uint32_t *)(light + 12) = value;
}

uint32_t EGSDisplayPointSourceOn(uint32_t *light)
{
    if (light[0] || !light[1])
        return 0;
    light[0] = EGSListAdd(&gPointSourceList, (SfAddress)(uintptr_t)light);
    return 1;
}

uint32_t EGSDisplayPointSourceOff(uint32_t *light)
{
    if (!light[0])
        return 0;
    EGSListRemove(&gPointSourceList, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}

/* Retail field offsets and packet operations; original layouts are unknown. */
void EGSDisplayFlashlightInit(uint32_t *light)
{
    uint32_t mask = 0x00ffffff;
    int32_t index = 3;
    uint32_t *end = light + 3;
    light[3] = 80;
    light[4] = 14;
    light[0] = 0;
    light[2] = 0;
    light[1] = 0;
    light[5] = 6;
    light[6] = 0;
    light[7] = mask;
    do {
        end[16] = 0;
        --index;
        --end;
    } while (index >= 0);
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
void EGSDisplayFlashlightFrame(uint32_t *light, SfAddress frame,
                                uint8_t enabled)
{
    light[1] = enabled != 0;
    light[2] = frame;
}

void EGSDisplayFlashlightParams(uint32_t *light, uint32_t x, uint32_t y,
                                 uint32_t z)
{
    light[3] = x;
    light[4] = y;
    light[5] = z;
}

int EGSDisplayFlashlightOn(SfAddress *light)
{
    extern SfAddress gFlashlightList;
    if (light[0] != 0 || light[2] == 0)
        return 0;
    light[0] = EGSListAdd(&gFlashlightList, (uint32_t)light);
    return 1;
}

/* EGSDisplayFlashlightOff: SYPHON.MAP name (prototype 0x80017664; second of two identical masked retail copies, the first is
 * EGSDisplayPointSourceOff). Switches a flashlight off: removes its node (first word) from the gp-relative flashlight list
 * gFlashlightList and clears it; returns 1, or 0 when already off. Same body as the SF3 main-a match of this name. */
uint32_t EGSDisplayFlashlightOff(uint32_t *light)
{
    extern SfAddress gFlashlightList;

    if (!light[0])
        return 0;
    EGSListRemove(&gFlashlightList, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}

void EGSDisplayFlashlightSector(uint8_t *sector, uint32_t index, unsigned char on)
{
#define BIT_ARRAY_SET(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    })


#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] &= ~mask_; \
    })


    if (index < 128) {
        *(int *)(sector + 4) |= 2;
        if (on) {
            BIT_ARRAY_SET(sector + 64, index);
        } else {
            BIT_ARRAY_CLEAR(sector + 64, index);
        }
    }
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
void EGSDisplaySetCollideXZ(uint32_t collide, uint32_t fine)
{
    gCollideXZ = collide;
    gFineCollideXZ = fine;
}

void EGSDisplaySetCollideY(uint16_t collide)
{
    gCollideY = collide;
}

void EGSDisplaySplitScreen(int anim1, int anim2)
{
    typedef struct { int16_t x, y, w, h; } RECT;
    typedef struct {
        uint8_t pad0[6];
        uint16_t flags;
        uint8_t mode;
        uint8_t pad1[3];
        RECT *viewport;
    } EGSCamera;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gSplitVertical;
    extern RECT hR1;
    extern RECT hR2;
    extern RECT vR1;
    extern RECT vR2;
    extern void EGSCameraSetReferenceAnim_l(EGSCamera *camera, int anim) __asm__("EGSCameraSetReferenceAnim");
    EGSCamera *cam1 = **(EGSCamera ***)(gPlayerInfo + 224);
    EGSCamera *cam2 = **(EGSCamera ***)(gPlayerInfo + 1372 + 224);

    cam1->flags |= 0x200;
    if (gSplitVertical) {
        cam1->viewport = &vR1;
    } else {
        cam1->viewport = &hR1;
    }
    EGSCameraSetReferenceAnim_l(cam1, anim1);
    cam2->flags |= 0x200;
    if (gSplitVertical) {
        cam2->viewport = &vR2;
    } else {
        cam2->viewport = &hR2;
    }
    cam2->mode = 0;
    EGSCameraSetReferenceAnim_l(cam2, anim2);
}

void EGSDisplayTextOverMovies(uint8_t *display, uint8_t enabled)
{
    if (enabled)
        *(uint16_t *)(display + 6) |= 4u;
    else
        *(uint16_t *)(display + 6) &= ~4u;
}

unsigned int EGSDisplayGetFuzzyFoggedOutDistance(void)
{
    extern unsigned int gTerrainFog;
    unsigned int fog = gTerrainFog;
    unsigned int near = fog & 0xffff;
    unsigned int shift = (fog >> 16) - 1;
    unsigned int dist = near + ((4096 - near) >> shift);
    if (near >= 4096)
        return 15000;
    return dist + (dist >> 2);
}

void EGSDisplayFlushCamera(uint8_t *display)
{
    EGSListFlush((SfAddress *)(display + 0x8C));
    EGSListFlush((SfAddress *)(display + 0x90));
    EGSListFlush((SfAddress *)(display + 0x94));
    EGSListFlush((SfAddress *)(display + 0x98));
    *(uint32_t *)(display + 0x9C) = 0;
}

void EGSDisplayRegisterFogScrim(uint32_t value)
{
    sf_fog_scrim_info_word = value;
    sf_fog_scrim_registered_byte = 1;
}

void EGSDisplayNoSort(void)
{
    extern void sf_display_sort_800f1384(int value);
    sf_display_sort_800f1384(0);
}

void EGSDisplayResetOTs(void)
{
    extern struct SfOtblEntry20 { uint32_t first; uint32_t unknown_04[4]; } gOtblEntries[] __asm__("gOtbl");
    int32_t i;

    for (i = 0; i < gCameraID * 2; i++)
        gOtblEntries[i].first = 0;
}

/* EGSDisplayFogSprite: SYPHON.MAP name (ported from the SF3 main-a match) (follows EGSDisplayResetOTs; prototype 316 bytes, retail 324).
 * Fades a sprite's RGB (+20..+22) towards black with depth z between the terrain fog near distance (gTerrainFog low
 * half) and its far distance (near + ((4096 - near) >> (shift - 1))); black beyond far. Only while fog is enabled.
 * gFogFlag is the MAP name of the fog-enable flag. */
void EGSDisplayFogSprite(uint8_t *sprite, int32_t z)
{
    extern int32_t gTerrainFog;
    extern int32_t gFogFlag;
    int32_t fog = gTerrainFog;
    int32_t near = fog & 0xFFFF;
    int32_t shift = (fog >> 16) - 1;
    int32_t far = near + ((4096 - near) >> shift);
    int32_t range = far - near;

    if (gFogFlag != 0 && near < z && range > 0) {
        int32_t left = far - z;
        int32_t r, g, b;

        if (z >= far) {
            sprite[22] = 0;
            sprite[21] = 0;
            sprite[20] = 0;
            return;
        }
        r = sprite[20] * left / range;
        g = sprite[21] * left / range;
        b = sprite[22] * left / range;
        sprite[20] = r;
        sprite[21] = g;
        sprite[22] = b;
    }
}

/* EGSDisplayMonitorInit: SYPHON.MAP name (EGSDisplayFogSprite, EGSDisplayMonitorInit,
 * EGSDisplayMonitorOn in both games; ported from the SF3 main-a match). Allocates a 92-byte monitor record for 'owner'
 * (size 140, two cleared tables at +12 and +28) and creates the shared monitor camera (gMonitorCam) on first use from
 * the default position and angles (sf_monitor_camera_position_8010883C / sf_monitor_camera_angles_8011ED64: AUTHORED names). */
uint8_t *EGSDisplayMonitorInit(int32_t owner)
{
    typedef struct {
    int16_t v[4];
} SfMonitorAngles;
    extern const SfOffset4 sf_monitor_camera_position_8010883C; /* AUTHORED name */
    extern SfMonitorAngles sf_monitor_camera_angles_8011ED64;   /* AUTHORED name */
    extern SfAddress gMonitorCam;
    uint8_t *mon = (uint8_t *)EGSMemMalloc(92);
    int32_t i;

    if (gMonitorCam == 0) {
        SfOffset4 position = sf_monitor_camera_position_8010883C;
        SfMonitorAngles angles = sf_monitor_camera_angles_8011ED64;

        EGSCameraCreate(0, &position, 0, (uint8_t *)&angles, 4, 11, 100, &gMonitorCam);
    }
    mon[0] = 0;
    *(int16_t *)(mon + 4) = 0;
    *(int16_t *)(mon + 6) = 140;
    *(int32_t *)(mon + 8) = owner;
    for (i = 3; i >= 0; i--)
        ((int32_t *)(mon + 12))[i] = 0;
    for (i = 15; i >= 0; i--)
        ((int32_t *)(mon + 28))[i] = 0;
    return mon;
}

/* EGSDisplayMonitorOn: SYPHON.MAP name. Turns the monitor camera (gMonitorCam) on for 'anim': screen rectangle
 * (sf_egs_display_monitor_rect_8011ed6c, AUTHORED name), mode 3, size 140, the animation and its frame, flag bit 0 and the
 * current level serial (sf_level_serial_8012099c, AUTHORED name). */
void EGSDisplayMonitorOn(uint8_t *anim)
{
    typedef struct {
        int32_t frame;
        int16_t size;
        uint16_t flags;
        uint8_t mode;
        uint8_t pad9[3];
        void *rect;
        uint8_t pad16[4];
        int32_t active;
        uint8_t pad24[132];
        int32_t serial;
        uint8_t *anim;
    } EGSMonitor;
    extern EGSMonitor *gMonitorCam;
    extern uint8_t sf_egs_display_monitor_rect_8011ed6c[8];
    extern int32_t sf_level_serial_8012099c[];
    EGSMonitor *m = gMonitorCam;

    m->rect = sf_egs_display_monitor_rect_8011ed6c;
    m->active = 1;
    m->mode = 3;
    m->size = 140;
    m->frame = *(int32_t *)(anim + 8);
    m->anim = anim;
    m->serial = sf_level_serial_8012099c[0];
    m->flags |= 1;
}
