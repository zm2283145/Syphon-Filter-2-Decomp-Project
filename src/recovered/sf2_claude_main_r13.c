#include "sf/recovered.h"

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

/* NPCCheckGenerators: aborts the last generated NPC after 5 ticks, returns 0 while a generation or NPC pop add/remove is pending; walks the player sector and its neighbour list (alternating direction each spawn) and fires the first enabled generator (bit 0x8000 with a non-zero count) for which NPCGenerate succeeds. Port of the SF3 matcher's reconstruction (claude/sf3-match-main); generatedIDTick, direction and generatorActivationList are the SF2 data words 0x8011F898, 0x8011F8A4 and 0x8011F58C */
int32_t NPCCheckGenerators(void)
{
    typedef struct SfGenLevel { uint8_t pad_00[144]; uint8_t adj[1][16]; } SfGenLevel;
    typedef struct SfGenActivation { int32_t count; uint8_t *gens; } SfGenActivation;
    extern uint32_t sfGenExeTick[] __asm__("gExeTick");
    extern int32_t sfGenSectorCount[] __asm__("gTerrSectorCount");
    extern uint8_t *sfGenTerrSector[] __asm__("gTerrSector");
    extern uint8_t *sfGenLevData[] __asm__("gLevData");
    extern SfGenActivation *sfGenActivation[] __asm__("D_8011F58C");
    extern uint8_t *sfGenInfo[] __asm__("generatorInfo");
    extern uint8_t **sfGenGobjs[] __asm__("gGobjArray");
    extern uint8_t **sfGenPlayerCamera[] __asm__("gPlayerCameraF8");
#define SF_GEN_GABE (*(int16_t *)(sfGenPlayerCamera[0][0] + 0x1A0))
#define SF_GEN_GET_SECTOR(id) ((id) < sfGenSectorCount[0] && (id) >= 0 ? sfGenTerrSector[0] + (id) * 64 : 0)
    extern int16_t generatedID;
    extern uint32_t generatedIDTick __asm__("D_8011F898");
    extern int16_t NPCPopRemoveID;
    extern int16_t NPCPopAddID;
    extern uint8_t direction __asm__("D_8011F8A4");
    extern int32_t NPCGenerate(int32_t generator);
    extern void NPCAbortGenerator(uint8_t *gobj);
    int32_t tried;
    int32_t n;
    uint8_t *adj;
    int32_t i;
    int32_t end;
    int32_t step;
    uint8_t *sector;
    uint8_t *terr;
    int32_t cnt;
    int32_t sectorId;
    SfGenActivation *act;
    int32_t j;
    int32_t g;
    int32_t bit;
    uint32_t w;
    uint8_t *gen;

    if (generatedID >= 0 && sfGenExeTick[0] - generatedIDTick >= 5) {
        NPCAbortGenerator(sfGenGobjs[0][generatedID]);
    }
    if (generatedID >= 0) {
        return 0;
    }
    if (NPCPopRemoveID >= 0) {
        return 0;
    }
    if (NPCPopAddID >= 0) {
        return 0;
    }
    tried = 0;
    i = 0;
    cnt = sfGenSectorCount[0];
    terr = sfGenTerrSector[0];
    adj = ((SfGenLevel *)sfGenLevData[0])->adj[SF_GEN_GABE];
    for (;;) {
        int32_t id = adj[i];
        if (id >= cnt || id < 0 || (uintptr_t)(terr + id * 64) == 0)
            break;
        i++;
    }
    if (!(direction & 1)) {
        n = -1;
        end = i;
        step = 1;
    } else {
        n = i - 1;
        end = -2;
        step = -1;
    }
    for (i = n; i != end; i += step) {
        if (i == -1) {
            sector = SF_GEN_GET_SECTOR(SF_GEN_GABE);
            sectorId = SF_GEN_GABE;
        } else {
            int32_t s = adj[i];
            sector = SF_GEN_GET_SECTOR(s);
            sectorId = adj[i];
        }
        if (sector == 0)
            break;
        act = &sfGenActivation[0][sectorId];
        for (j = 0; j < act->count; j++) {
            if (!(direction & 1))
                g = act->gens[j];
            else
                g = act->gens[act->count - j - 1];
            bit = 1 << (g & 0x1F);
            if (!(tried & bit)) {
                gen = sfGenInfo[0] + g * 16;
                w = *(uint32_t *)gen;
                tried |= bit;
                if ((w & 0x8000) && (w & 0x7FF) && NPCGenerate(g) >= 0) {
                    direction++;
                    return 1;
                }
            }
        }
    }
    return 0;
#undef SF_GEN_GABE
#undef SF_GEN_GET_SECTOR
}

/* ParticleTaser: starts the taser wire effect: target gobj from gTaserGobjID, shooter tip (WeaponGetTip), sniper flag from the shooter record (+0x20 -> +0x204), target offset from the target bone, normalised wire direction and segment count from the fuzzy distance, particle group (ParticleStart(32, 4, 1)), point light at the tip, and the player animation byte. Port of the SF3 matcher's reconstruction (claude/sf3-match-main) with SF2 data addresses (taser record 0x8012FC2C..0x8012FC64, gp words 0x8011F794..0x8011F7A3, light 0x80133350) */
void ParticleTaser(uint8_t *shooter, int32_t *pos)
{
    typedef struct SfTaserVec { int32_t x, y, z, pad; } SfTaserVec;
    typedef struct SfTaserBone { uint8_t pad_00[20]; int32_t x, y, z; } SfTaserBone;
    extern int16_t sfTaserTargetId[] __asm__("gTaserGobjID");
    extern uint8_t **sfTaserGobjs[] __asm__("gGobjArray");
    extern SfTaserVec SfTaserTip __asm__("D_8012FC2C");
    extern SfTaserVec SfTaserTipStart __asm__("D_8012FC3C");
    extern int32_t SfTaserDirection[4] __asm__("D_8012FC4C");
    extern int32_t taserTargetOffset[3] __asm__("D_8012FC5C");
    extern int16_t SfTaserLength __asm__("D_8011F79C");
    extern int16_t SfTaserLengthStart __asm__("D_8011F79E");
    extern int16_t SfTaserSegments __asm__("D_8011F7A0");
    extern uint8_t *SfTaserGroup __asm__("D_8011F794");
    extern uint8_t *taserShooterGobj __asm__("taserShooter");
    extern uint8_t SfTaserPlayerAnim __asm__("D_8011F7A3");
    extern uint8_t taserScopeMode __asm__("taserSniperFlag");
    extern uint8_t taserTargetBone;
    extern int16_t particleTaserState;
    extern int32_t particleInitFlag;
    extern int32_t D_80133350[];
    extern int32_t mPointSrcLights[];
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern int32_t sf_taser_fuzzy_distance(void *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sf_taser_point_params(void *light, int32_t scale, int32_t color) __asm__("EGSDisplayPointSourceParams");
    extern void sf_taser_point_on(void *light) __asm__("EGSDisplayPointSourceOn");
    extern void sf_taser_set_position(int32_t frame, int32_t relative, void *pos) __asm__("EGSFrameSetPosition");
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitDirection(int32_t *dir, int32_t a1, int32_t a2);
    extern uint8_t *ParticleStart(int32_t count, int32_t kind, int32_t flags);
    SfTaserVec dir;
    SfTaserVec target;
    int32_t dist;
    uint8_t *gobj = 0;
    uint8_t *group;
    SfTaserBone *bone;
    int32_t mode;

    if (sfTaserTargetId[0] >= 0)
        gobj = sfTaserGobjs[0][sfTaserTargetId[0]];
    WeaponGetTip(shooter, &SfTaserTip.x);
    mode = *(int32_t *)(*(uint8_t **)(shooter + 0x20) + 0x204);
    taserShooterGobj = shooter;
    taserScopeMode = mode;
    if (gobj != 0) {
        bone = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone];
        target.x = bone->x;
        target.y = bone->y;
        target.z = bone->z;
        target.y = -target.y;
        taserTargetOffset[0] = pos[0] - target.x;
        taserTargetOffset[1] = pos[1] - target.y;
        taserTargetOffset[2] = pos[2] - target.z;
    } else {
        taserTargetOffset[0] = 0;
        taserTargetOffset[1] = 0;
        taserTargetOffset[2] = 0;
    }
    dir.x = SfTaserTip.x - pos[0];
    dir.y = SfTaserTip.y - pos[1];
    dir.z = SfTaserTip.z - pos[2];
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    sf_taser_fuzzy_distance(&SfTaserTip, pos, &dist);
    if (dist > 2560)
        SfTaserSegments = 128;
    else
        SfTaserSegments = dist / 20;
    SfTaserDirection[0] = -dir.x >> 4;
    SfTaserDirection[1] = -dir.y >> 4;
    SfTaserDirection[2] = -dir.z >> 4;
    SfTaserLength = dist >> 8;
    if (SfTaserLength < 0)
        SfTaserLength = 0;
    particleInitFlag = 0x2200020;
    SfTaserLengthStart = SfTaserLength;
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColor(1, 0xFFFFFF);
    ParticleInitDirection(SfTaserDirection, 0, 0);
    group = ParticleStart(32, 4, 1);
    if (group != 0) {
        group[47] = 0;
        *(int32_t *)(group + 56) = 5;
        *(int16_t *)(group + 36) = 0;
        SfTaserTipStart = SfTaserTip;
        particleTaserState = 1;
        SfTaserGroup = group;
        sf_taser_set_position(D_80133350[11], 0, &SfTaserTip);
        sf_taser_point_params(D_80133350, 100, 0xFF0000);
        if (D_80133350[0] == 0) {
            sf_taser_point_on(D_80133350);
            mPointSrcLights[0] = 1;
        }
    }
    SfTaserPlayerAnim = *(uint16_t *)(*(uint8_t **)(shooter + 0x14) + 0x48);
}

/* SaveMemoryCardLoaded: accepts a loaded memory-card image (version 3, SaveVerifyData), copies the 43 start-of-level slots (152 bytes), the player data and the level data out of it and applies the saved options (pad map, display flags, ambient light, volumes, stereo, difficulty, screen offset, timer, continue flag); returns the level byte. Adapted from the SF3 matcher's reconstruction (claude/sf3-match-main) to SF2's slot count/size and data symbols */
int32_t SaveMemoryCardLoaded(void *image)
{
    typedef struct SfSaveOptions {
        uint32_t flag0 : 1;
        uint32_t stereo : 1;
        uint32_t cont : 1;
        uint32_t flag3 : 1;
        uint32_t flag4 : 1;
        uint32_t pad5 : 3;
        uint32_t light : 6;
        uint32_t hard : 1;
        uint32_t pad15 : 1;
        uint8_t volume[3];
        uint8_t joy[8];
        uint8_t pad_0d;
        int16_t screen_x;
        int16_t screen_y;
        uint8_t pad_12[2];
        int32_t timer;
    } SfSaveOptions;
    typedef struct SfSaveImage {
        int32_t version;
        SfSaveOptions options;
        uint8_t sol[43][152];
        uint8_t player[152];
        uint8_t level[1];
    } SfSaveImage;
    typedef struct SfGameOptionFlags {
        uint32_t pad0 : 9;
        uint32_t flag9 : 1;
        uint32_t flag10 : 1;
        uint32_t flag11 : 1;
        uint32_t pad12 : 20;
    } SfGameOptionFlags;
    extern uint8_t sf_mSolData[43][152] __asm__("mSolData");
    extern uint8_t sf_mPlayerData[] __asm__("mPlayerData");
    extern uint8_t sf_mLevelData[] __asm__("mLevelData");
    extern int32_t sf_gJoyMap[8] __asm__("gJoyMap");
    extern SfGameOptionFlags sf_gGameOptionFlags __asm__("gGameOptionFlags");
    extern int32_t sf_gAmbientLight __asm__("gAmbientLight");
    extern int16_t sf_gScreenOffset[2] __asm__("gScreenOffset");
    extern uint8_t sf_gDifficultyHard __asm__("gDifficultyHard");
    extern int32_t sf_gSaveTimer __asm__("gSaveTimer");
    extern int32_t sf_gContinueLevel __asm__("gContinueLevel");
    extern uint8_t sf_SaveVerifyData(void) __asm__("SaveVerifyData");
    extern void sf_EGSMiscMemcpy(void *dst, void *src, int32_t words) __asm__("EGSMiscMemcpy");
    extern void sf_SysSoundSetMasterVolume(int32_t channel, int32_t volume) __asm__("SysSoundSetMasterVolume");
    extern void sf_SysSoundSetStereoFlag(int32_t stereo) __asm__("SysSoundSetStereoFlag");
    SfSaveImage *save = image;
    SfSaveOptions *options;
    int32_t i;
    int32_t light;

    if (save->version != 3) {
        return 0;
    }
    if (!sf_SaveVerifyData()) {
        return 0;
    }
    for (i = 0; i < 43; i++) {
        sf_EGSMiscMemcpy(sf_mSolData[i], save->sol[i], 38);
    }
    sf_EGSMiscMemcpy(sf_mPlayerData, save->player, 38);
    sf_EGSMiscMemcpy(sf_mLevelData, save->level, 1589);
    options = &save->options;
    for (i = 0; i < 8; i++) {
        sf_gJoyMap[i] = options->joy[i];
    }
    sf_gGameOptionFlags.flag9 = options->flag0;
    sf_gGameOptionFlags.flag10 = options->flag3;
    sf_gGameOptionFlags.flag11 = options->flag4;
    light = options->light;
    sf_gAmbientLight = (light << 16) + (light << 8) + light;
    sf_SysSoundSetMasterVolume(0, options->volume[0]);
    sf_SysSoundSetMasterVolume(1, options->volume[1]);
    sf_SysSoundSetMasterVolume(2, options->volume[2]);
    sf_SysSoundSetStereoFlag(options->stereo);
    sf_gDifficultyHard = options->hard;
    sf_gScreenOffset[0] = options->screen_x;
    sf_gScreenOffset[1] = options->screen_y;
    sf_gSaveTimer = options->timer;
    sf_gContinueLevel = options->cont;
    return sf_mLevelData[0];
}

/* _LOSPoint2Point: line-of-sight request: builds the LOS context (from point, delta, midpoint, half length and radius, sector from the request's to-object or the player camera gobj), seeds the hit record, runs GTELOSLoop and copies out the no-hit flag, hit position/normal/info and the window-hit result (losWindowCount, losWindowArray tagged into the dummy cobj info at 0x8012F06C). Port of the SF3 matcher's reconstruction (claude/sf3-match-main); GTELOSLoop is the SF2 routine at 0x80099018 */
int32_t _LOSPoint2Point(void *request)
{
    typedef struct SfLosVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfLosVec;
    typedef struct SfLosHitInfo {
        uint32_t obj;
        uint8_t kind;
        uint8_t b05;
        uint8_t b06;
        uint8_t b07;
        uint8_t b08;
        uint8_t pad09[3];
        uint32_t w0c;
        uint32_t w10;
    } SfLosHitInfo;
    typedef struct SfLosRequest {
        SfLosVec *from;
        SfLosVec *to;
        uint32_t from_obj;
        uint32_t to_obj;
        uint8_t opaque10[12];
        uint8_t *no_hit;
        SfLosVec *hit_pos;
        SfLosVec *hit_normal;
        SfLosHitInfo *hit_info;
        uint8_t *window_hit;
        SfLosHitInfo *window_info;
    } SfLosRequest;
    typedef struct SfLosContext {
        int16_t sector;
        uint8_t pad02[2];
        uint32_t w04;
        uint8_t want_none;
        uint8_t opaque09[151];
        uint32_t ignore;
        uint32_t target;
        uint8_t first;
        uint8_t pad_a9[3];
        SfLosVec from;
        SfLosVec delta;
        SfLosVec mid;
        int32_t radius;
        int32_t length;
        int32_t half_length;
        int32_t nearest;
        uint8_t hit;
        uint8_t pad_ed[3];
        SfLosVec hit_pos;
        SfLosVec hit_normal;
        SfLosHitInfo hit_info;
    } SfLosContext;
    extern int32_t sfLosResultCount[] __asm__("losWindowCount");
    extern int32_t losResultGobjs[] __asm__("losWindowArray");
    extern SfLosHitInfo dummyCobjInfo __asm__("D_8012F06C");
    extern uint8_t **sfLosPlayerCamera[] __asm__("gPlayerCameraF8");
    extern void GTELOSLoop(void *ctx, int32_t a1, int32_t a2) __asm__("func_80099018");
    extern void EGSMath_VectorModulus_l(SfLosVec *v, int32_t *out) __asm__("EGSMath_VectorModulus");
    SfLosRequest *r = (SfLosRequest *)request;
    SfLosVec from;
    SfLosVec delta;
    SfLosVec half;
    SfLosVec mid;
    SfLosContext ctx;
    int32_t length;
    int32_t half_length;

    from = *r->from;
    delta.x = r->to->x - r->from->x;
    delta.y = r->to->y - r->from->y;
    delta.z = r->to->z - r->from->z;
    EGSMath_VectorModulus_l(&delta, &length);
    half.x = delta.x / 2;
    half.y = delta.y / 2;
    half.z = delta.z / 2;
    mid.x = from.x + half.x;
    mid.y = from.y + half.y;
    mid.z = from.z + half.z;
    half_length = length / 2;
    if (r->from_obj == 666 && r->to_obj != -1) {
        ctx.sector = r->to_obj;
    } else {
        ctx.sector = *(int16_t *)(sfLosPlayerCamera[0][0] + 0x1A0);
    }
    ctx.w04 = 0;
    ctx.want_none = r->hit_pos == 0;
    ctx.from = from;
    ctx.delta = delta;
    ctx.mid = mid;
    ctx.ignore = r->from_obj;
    ctx.target = r->to_obj;
    ctx.radius = half_length + 0xF00;
    ctx.length = length;
    ctx.half_length = half_length;
    ctx.first = 1;
    ctx.nearest = 0x7FFFFFFF;
    ctx.hit = 0;
    ctx.hit_pos = *r->to;
    if (r->to_obj != 0) {
        ctx.hit_info.obj = r->to_obj;
        ctx.hit_info.kind = 2;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    } else {
        ctx.hit_info.obj = 0;
        ctx.hit_info.kind = 0;
        ctx.hit_info.b05 = 0;
        ctx.hit_info.b06 = 0;
        ctx.hit_info.b07 = 0;
        ctx.hit_info.w0c = 0;
        ctx.hit_info.b08 = 0;
        ctx.hit_info.w10 = 0;
    }
    GTELOSLoop(&ctx, 1, r->from_obj == 666);
    if (r->no_hit != 0) {
        *r->no_hit = ctx.hit != 1;
    }
    if (r->hit_pos != 0) {
        *r->hit_pos = ctx.hit_pos;
        if (r->hit_normal != 0 && ctx.hit == 1) {
            *r->hit_normal = ctx.hit_normal;
        }
        if (r->hit_info != 0) {
            *r->hit_info = ctx.hit_info;
        }
    }
    if (r->window_hit != 0 && r->window_info != 0) {
        *r->window_hit = sfLosResultCount[0] != 0;
        {
            SfLosHitInfo *dummy = &dummyCobjInfo;
            dummy->kind = 2;
            dummy->obj = (uint32_t)losResultGobjs[0];
            *r->window_info = *dummy;
        }
    }
    return 0;
}

/* SysInit: system (re)initialisation by mode: clears the system tick and hog-file pointer, debug/heap init; mode 3 stops the animation timers of flagged gobjs; mode 1 brings up graphics, display and CD, points gLoadHogFile at its hog entry, loads the movie overlay, the clock and controller and finds the current disc by opening the CD key files; other modes reinitialise the display and pause/unpause the terrain stream; then loads the change overlay and runs the SYS*Init chain, clears gPlayerInfo (0xAB8 bytes) unless mode 3, empties the message queue, hooks the game tables, runs the INIT overlay entry and pushes the system state or reactivates the terrain; mDemoWin = -1. Adapted from the SF3 matcher's reconstruction (claude/sf3-match-main) to SF2's body */
void SysInit(uint8_t mode)
{
    typedef struct SfSysInitEntry { int16_t type; uint8_t pad_02[26]; } SfSysInitEntry;
    typedef struct SfSysInitQueue { int32_t count; SfSysInitEntry entries[100]; } SfSysInitQueue;
    typedef struct SfSysInitTimer { uint8_t pad_00[16]; int32_t active; } SfSysInitTimer;
    typedef struct SfSysInitAnim { uint8_t pad_00[32]; SfSysInitTimer *timer; uint8_t pad_24[4]; uint32_t flags; } SfSysInitAnim;
    typedef struct SfSysInitModel { uint8_t pad_00[16]; SfSysInitAnim *anim; } SfSysInitModel;
    typedef struct SfSysInitGobj { uint8_t pad_00[8]; SfSysInitModel *model; } SfSysInitGobj;
    extern SfSysInitQueue sfSysInitQueue __asm__("sysMsgQueue");
    extern int32_t sfSysInitTick[] __asm__("gSystemTick");
    extern int32_t sfSysInitObjCount __asm__("gLevelGameObjCount");
    extern SfSysInitGobj **sfSysInitGobjs __asm__("gGobjArray");
    extern int32_t sfSysInitEOLLock __asm__("mSaveEOLLock");
    extern uint8_t sfSysInitDisc __asm__("gCurrentDisc");
    extern uint8_t sfSysInitLevelReady __asm__("gLevelReady");
    extern uint8_t sfSysInitPlayerInfo[] __asm__("gPlayerInfo");
    extern uint32_t *sfSysInitHogFile __asm__("gLoadHogFile");
    extern uint32_t sfSysInitHogEntry __asm__("D_8011F538");
    extern uint8_t sfSysInitHogBase[] __asm__("D_801B92A8");
    extern int32_t sfSysInitStateDepth __asm__("mSystemStateDepth");
    extern int32_t sfSysInitDemoWin __asm__("mDemoWin");
    extern char *sfSysInitKeyFiles[] __asm__("gCdKeyFile");
    extern char sfSysInitMovieName[] __asm__("sf_sys_movie_overlay_name_8010904c");
    extern char sfSysInitOverlayName[] __asm__("sf2_change_overlay_name");
    extern uint8_t sfSysInitOverlayDest[] __asm__("sf2_change_overlay_destination");
    extern void sfSysInitBreakDraw(void) __asm__("func_800F86B0");
    extern void sfSysInitEntry(uint8_t mode) __asm__("func_8015D0CC");
    int32_t file[2];
    int32_t i;
    int32_t n;
    int32_t offset;

    sfSysInitTick[0] = 0;
    sfSysInitHogFile = 0;
    EGSDebugInit(0);
    EGSMemInit(0x801FF000);
    EGSDebugInit(0);
    if (mode == 3) {
        for (n = 0; n < sfSysInitObjCount; n++) {
            SfSysInitGobj *gobj = sfSysInitGobjs[n];
            SfSysInitAnim *anim = 0;

            if (gobj != 0) {
                if (gobj->model != 0) {
                    anim = gobj->model->anim;
                }
                if (anim != 0 && (anim->flags & 0x400000)) {
                    anim->timer->active = 0;
                }
            }
        }
    }
    EGSHMDSetAnimationFinishedCallback(0);
    if (mode == 1) {
        sfSysInitEOLLock = 0;
        EGSDeviceGraphicsInit(384, 240, 0);
        EGSDisplayInit();
        EGSDeviceCdInit();
        sfSysInitHogFile = &sfSysInitHogEntry;
        sfSysInitHogEntry = (uint32_t)sfSysInitHogBase;
        if (sfSysInitStateDepth != mode) {
            sfSysInitStateDepth = mode;
        }
        SysLoadTextureCacheOverlay(sfSysInitMovieName, 0);
        EGSDeviceCounterInitSystemClock();
        EGSDeviceControllerInit();
        for (i = 0; i < 2; i++) {
            if (EGSFileOpen(sfSysInitKeyFiles[i], file) == 0) {
                sfSysInitDisc = i;
                EGSFileClose(file);
                break;
            }
        }
    } else {
        EGSDisplayInit();
        EGSDeviceRender();
        EGSDeviceRender();
        PauseTerrainStream();
        UnpauseTerrainStream();
        sfSysInitBreakDraw();
    }
    SysLoadOverlay(sfSysInitOverlayName, sfSysInitOverlayDest, 0);
    SYSRelocInit();
    SYSCasInit();
    SYSCameraInit();
    SYSMovementInit();
    SYSGameInit();
    InitFunction_0F6EC();
    SysJoystickInit();
    if (mode != 3) {
        memset(sfSysInitPlayerInfo, 0, 0xAB8);
    }
    for (offset = 99 * 28; offset >= 0; offset -= 28) {
        *(int16_t *)((uint8_t *)sfSysInitQueue.entries + offset) = 0;
    }
    sfSysInitQueue.count = 0;
    GameSysTableHook();
    sfSysInitLevelReady = 0;
    sfSysInitEntry(mode);
    if (mode != 1) {
        TerrainUpdateActivation(1);
    } else {
        SysStatePush(4);
    }
    sfSysInitDemoWin = -1;
}
