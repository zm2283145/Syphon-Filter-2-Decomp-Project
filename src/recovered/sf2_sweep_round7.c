#include "sf/recovered.h"

/* sf_func_800644AC: fired-weapon handler. NPC shooters play the weapon song or sound, count down the refire latch and request the fire CAS action; players spend a round, play the shot and request a reload or clip-swap action when the clip runs dry. */
void sf_func_800644AC(uint8_t *gobj, int32_t slot) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern struct {
        uint8_t pad0[0xC];
        uint8_t refire;
        uint8_t uses_ammo;
        uint8_t pad0e;
        uint8_t clips;
        uint8_t pad10[2];
        int8_t song;
        int8_t wpn_snd;
        int16_t npc_snd;
        uint8_t pad16[0xE];
    } gWeaponInfo[];
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysPlayWpnSnd(int32_t, int32_t, uint8_t *, int32_t);
    extern void WeaponDoFiredCallback(int32_t, int32_t);
    extern uint8_t WeaponReload(uint8_t *, int32_t);
    extern void WeaponPlayReloadSndCASAnimCB(int32_t, int32_t, int32_t);
    extern void NPCSoundGobj(int32_t, int32_t, int32_t, int32_t);
    extern void InterfaceWeaponDisplayUpdate(int32_t);
    extern int32_t CASRequestAction(int32_t, int32_t);
    extern int32_t func_8014C8A4(int32_t);
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    struct {
        uint8_t pad0[0x44];
        struct { uint16_t clips; uint16_t rounds; } ammo[0x22];
        int32_t weapon;
        uint8_t padd0[8];
        int32_t display;
    } *mode;
    uint16_t *ammo;
    uint8_t *ai;
    int8_t snd;
    uint8_t fire;

    if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0]) {
        int32_t weapon;
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        snd = gWeaponInfo[weapon].wpn_snd;
        if (snd == -2) {
            int32_t song;
            if (gMultiPlayerFlag) {
                song = func_8014C8A4(weapon);
            } else {
                song = gWeaponInfo[weapon].song;
            }
            SysPlaySong(1, song, gobj, 0);
        } else if (snd >= 0) {
            SysPlayWpnSnd(1, snd, gobj, (*(int32_t *)(*(uint8_t **)(gobj + 0x1C) + 0xC) << 20) >> 28);
        }
        WeaponDoFiredCallback(*(int16_t *)(gobj + 2), weapon);
        if ((gWeaponInfo[weapon].clips & 7) || (fire = 1, weapon == 9)) {
            (*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8))[0x3A]--;
            ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8);
            fire = 0;
            if (ai[0x3A] == 0) {
                fire = 1;
                ai[0x3A] = gWeaponInfo[weapon].refire;
            }
        }
        if (*(uint8_t **)(gobj + 0x10) && fire) {
            if (weapon != 8 && weapon != 0x15 && weapon != 0x1C) {
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30) = 0x3E;
            } else {
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30) = 0x55;
            }
            *(int8_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x34) = 0x14;
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                CASRequestAction(*(int16_t *)(gobj + 2), 6);
            }
            CASRequestAction(*(int16_t *)(gobj + 2), *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30));
        }
    } else {
        int32_t weapon;
        mode = *(void **)(gobj + 0x20);
        weapon = slot;
        if (weapon == 0) {
            weapon = mode->weapon;
        }
        ammo = (uint16_t *)&mode->ammo[weapon];
        if (ammo[1] != 0) {
            if (gWeaponInfo[weapon].uses_ammo != 0) {
                ammo[1]--;
            }
            snd = gWeaponInfo[weapon].song;
            if (snd >= 0) {
                int32_t song;
                if (gMultiPlayerFlag) {
                    song = func_8014C8A4(weapon);
                } else {
                    song = snd;
                }
                SysPlaySong(1, song, gobj, 0);
                if ((uint32_t)(weapon - 0x16) >= 2) {
                    NPCSoundGobj(2, *(int16_t *)(gobj + 2), 0, gWeaponInfo[weapon].npc_snd);
                    WeaponDoFiredCallback(*(int16_t *)(gobj + 2), weapon);
                }
            }
        }
        if ((*(uint8_t **)(gobj + 0x10))[0xC] != 8
            && (!(gWeaponInfo[weapon].clips & 7) || (ammo[1] == 0 && ammo[0] != 0))) {
            if (weapon != 8 && weapon != 0x15 && weapon != 0x1C) {
                if (WeaponReload(gobj, weapon)) {
                    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                        CASRequestAction(*(int16_t *)(gobj + 2), 6);
                    }
                    CASRequestAction(*(int16_t *)(gobj + 2), 0x3E);
                }
            } else {
                uint8_t *bits = *(uint8_t **)(gobj + 0x10);
                if (!BFT(bits, 3) && !BFT(bits, 2)) {
                    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                        CASRequestAction(*(int16_t *)(gobj + 2), 6);
                    }
                    CASRequestAction(*(int16_t *)(gobj + 2), 0x55);
                } else if (weapon == 8) {
                    WeaponPlayReloadSndCASAnimCB(*(int16_t *)(gobj + 2), 0x55, 0);
                }
            }
        }
        InterfaceWeaponDisplayUpdate(mode->display);
    }
}
#undef BFT

/* sf_func_8006F870: bullet-impact particle burst. Emits the hit spray along the surface normal, then a blood or secondary spray depending on whether the hit gobj is an NPC or a player. */
void *sf_func_8006F870(int32_t owner, int32_t gidx, int32_t *pos, uint32_t *dir) {
    #define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    typedef struct {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfVec;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitEmitterPoint(SfVec *);
    extern void ParticleInitLifeColorFade(int32_t, int32_t);
    extern void ParticleInitDirection(SfVec *, int32_t, int32_t);
    extern uint8_t *ParticleStart(int32_t, int32_t, int32_t);
    extern uint8_t **gobjArr[] __asm__("gGobjArray");
    extern uint8_t mpFlag[] __asm__("gMultiPlayerFlag");
    SfVec norm;
    SfVec pt;
    SfVec fwd;
    uint8_t *gobj;
    uint8_t *p;
    uint8_t *q;
    int32_t flags;
    int32_t sort;
    int32_t bit;

    sort = -0x10;
    flags = 0;
    gobj = 0;
    if (gidx >= 0) {
        gobj = gobjArr[0][gidx];
        if ((gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
            && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x204) != 0) {
            return 0;
        }
        sort = (int16_t)EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(gobj + 8));
    }
    GTEMath_VectorNormal(dir, (uint32_t *)&norm);
    pt.vx = pos[0] + (norm.vx >> 10);
    pt.vy = pos[1] + (norm.vy >> 10);
    pt.vz = pos[2] + (norm.vz >> 10);
    ParticleInitEmitterPoint(&pt);
    ParticleInitAngle(0x555, 0, 0xFF);
    ParticleInitLifeColorFade(0xF, 0xC8);
    if (gobj != 0 && (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])) {
        int16_t *m = (int16_t *)***(uint8_t ****)(*(uint8_t **)(gobj + 0x20) + 0xE0);
        fwd.vx = m[2];
        fwd.vy = m[5];
        fwd.vz = m[8];
        flags = 8;
        fwd.vy = -fwd.vy;
        if (norm.vx * fwd.vx + norm.vz * fwd.vz > 0) {
            sort += 0x32;
        } else {
            sort -= 0x14;
        }
    }
    ParticleInitDirection(&norm, 0x1FFF, 1);
    if (gobj != 0) {
        particleInitFlag = flags | 0x20830;
    } else {
        particleInitFlag = flags | 0x830;
    }
    p = ParticleStart(0x14, 7, 1);
    if (p != 0) {
        *(int16_t *)(p + 0x24) = -0x400;
        *(int16_t *)(p + 0x1E) = gidx;
        *(int8_t *)(p + 0x2E) = sort;
        if ((owner < 0 && !mpFlag[0]) || gobj == 0) {
            return p;
        }
        if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0]) {
            uint8_t *a = *(uint8_t **)(gobj + 0x18);
            int32_t hp = *(int16_t *)(a + 8);
            int32_t lim = *(int16_t *)(a + 0xC);
            if (hp <= 0) {
                return p;
            }
            if (lim < 0x33 && lim < hp) {
                return p;
            }
            if (*(uint8_t **)(gobj + 0xC) == 0) {
                return p;
            }
            ParticleInitLifeColorFade(0xF, 0xC8);
            particleInitFlag = 0x20910;
            ParticleInitDirection(&norm, 0x7FFF, 0);
            q = ParticleStart(8, 7, 1);
            if (q != 0) {
                *(int8_t *)(q + 0x2E) = sort;
                *(int16_t *)(q + 0x24) = -0x148B;
                *(int16_t *)(q + 0x1E) = gidx;
                *(uint16_t *)(q + 0x26) = *(uint16_t *)(*(uint8_t **)(gobj + 0xC) + 0x106);
            }
        } else {
            *(int8_t *)(p + 0x2E) = sort;
            bit = 1;
            if (BFT(*(uint8_t **)(gobj + 0x10), bit)) {
                ParticleInitEmitterPoint(&pt);
                ParticleInitAngle(0x555, 0, 0xFF);
                ParticleInitLifeColorFade(0xF, 0x80);
                particleInitFlag = 0x40428;
                ParticleInitDirection(&norm, 0x1FF, 0);
                particleInitRadius = 6;
                q = ParticleStart(6, 7, 2);
                if (q != 0) {
                    *(int8_t *)(q + 0x2E) = sort;
                    *(int16_t *)(q + 0x24) = -0x10;
                    *(int16_t *)(q + 0x1E) = gidx;
                }
            }
        }
    }
    return p;
}
#undef BFT

/* NPCDoAction: per-frame NPC action update. Retail places it directly after the matched NPCDoDamage (0x80081EBC, 696 bytes), as in the January SYPHON.MAP. The two scratchpad calls use SF_SCRATCHPAD_ASM_CALL1. */
void NPCDoAction(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, w; } V4;
    typedef struct { uint8_t r, g, b; } C3;
    extern V4 npcPos;
    extern int16_t gTaserGobjID[];
    extern int32_t pathInfo;
    extern uint8_t tbl[] __asm__("D_801150A0");
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, int32_t *);
    extern void NPCProcessShortScream(int32_t);
    extern void func_8007ED60(uint8_t *);
    extern void NPCAim(uint8_t *);
    extern void sf_shadow_set_color(uint8_t *, C3 *, int32_t);
    extern void NPCPutFireOnNPCMove(int32_t);
    uint8_t *npc = *(uint8_t **)(gobj + 0x1c);
    int32_t path;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path, &pathInfo);
    if (npc != 0 && (*(uint32_t *)npc & 0x80)) {
        npcPos = **(V4 **)(gobj + 0xc);
        if ((int32_t)((*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8) + 0x24) >> 23) & 3) > 0) {
            NPCProcessShortScream(*(int16_t *)(gobj + 2));
        }
        if ((*(int16_t **)(gobj + 0x18))[4] > 0 && *(int16_t *)(gobj + 2) != gTaserGobjID[0]) {
            SF_SCRATCHPAD_ASM_CALL1(func_8007ED60, gobj);
            SF_SCRATCHPAD_ASM_CALL1(NPCAim, gobj);
        } else if (*(uint32_t *)(npc + 0xc) & 0x2000) {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (!(*(uint32_t *)(ai + 0x24) & 0x400000) && (*(int16_t **)(gobj + 0x18))[7] != 0x59
                && !(*(uint32_t *)npc & 4)) {
                if (*(uint16_t *)(gobj + 2) & 4) {
                    *(int16_t *)(ai + 0x2e) = -1;
                }
                if (*(int16_t *)(ai + 0x2e) >= 0) {
                    int32_t flag = 0;
                    int32_t a = (rcos(*(int16_t *)(ai + 0x2e)) + 0x1000) >> 5;
                    C3 col;
                    if (a >= 0xff) a = 0xff;
                    if (*(int16_t *)(ai + 0x2e) < 0xfc0) {
                        if (*(int16_t *)(ai + 0x2e) < 0x801) {
                            col.r = a;
                            flag = 1;
                            *(int16_t *)(ai + 0x2e) += 0x80;
                        } else {
                            col.r = 0;
                            *(int16_t *)(ai + 0x2e) += 0x40;
                            a = a * tbl[*(uint16_t *)(gobj + 2) & 3] >> 8;
                        }
                        col.g = col.b = a;
                        sf_shadow_set_color(gobj, &col, flag);
                    }
                }
            }
        }
        if (*(uint32_t *)npc & 2) {
            NPCPutFireOnNPCMove(*(int16_t *)(gobj + 2));
        }
        {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (ai[0x37] < 0xff) ai[0x37]++;
        }
    }
}

/* TextIsStringShowing: string-cache visibility test; the name comes from existing caller linker symbols. */
int32_t TextIsStringShowing(uint32_t id)
{
    extern uint8_t sc[] __asm__("mStringCache");
    extern uint32_t nu __asm__("mNextUpdate");
    uint8_t *rec;
    int32_t showing;

    if (id != (uint32_t)-1) {
        rec = sc + (id & 0xFF) * 28;
        showing = rec[0x15] == (id >> 8);
        showing = *(uint32_t *)rec ? showing & 1 : 0;
        if (*(uint32_t *)(rec + 8) != (uint32_t)-1) {
            showing &= !(*(uint32_t *)(rec + 8) < nu);
        }
    } else {
        showing = 0;
    }
    return showing;
}

/* iCASIsAnimValid: January SYPHON.MAP name. Retail keeps the map order and sizes CASGetAnimSequence (148 bytes),
 * iCASIsAnimValid (172) and iCASIsActionValid. Rejects a request while the current sequence entry is kind 2, or when
 * both mask bytes of the requested anim sequence intersect the gobj CAS action bits. Same shape as SF3 iCASIsAnimValid. */
int32_t iCASIsAnimValid(uint8_t *gobj, uint8_t *act, uint8_t *req, int32_t mode)
{
    extern uint8_t *CASGetAnimSequence_u(uint8_t *act, uint8_t anim, int32_t mode) __asm__("CASGetAnimSequence");
    int32_t *list = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);
    uint8_t *seq;

    if (list[0] != -1 && list[list[0] + 4] == 2)
        return 0;
    seq = CASGetAnimSequence_u(act, req[1], mode);
    if (seq != 0) {
        if (*(int32_t *)(*(uint8_t **)(gobj + 16) + 8) & seq[4]) {
            if (*(int32_t *)(*(uint8_t **)(gobj + 16) + 8) & seq[5])
                return 0;
        }
    }
    return 1;
}
