#include "sf/recovered.h"

/* SF2 mission overlay routines (agent ovl-b), round 8. Callee and global names
 * are January 2000 prototype SYPHON.MAP names. iDiscoSparks_404,
 * iTrainHelicopterDrop_300, mDiscoParticleMask_28, mDiscoParticleDirection_38,
 * mDiscoState_1008 and mTrainDropRetries_1C04 have no map counterpart (static
 * routines and data) and are AUTHORED names. Struct field use is an authored
 * observation. */

void iDiscoSparks_404(SF2MissionActor *actor)
{
    typedef struct { int32_t word[4]; } SF2DiscoWords16;
    typedef struct SF2DiscoParticle {
        int32_t position[3];
        struct SF2DiscoParticle *next;
        uint8_t unknown_10[16];
        unsigned rgb : 24;
        unsigned code : 8;
        uint8_t unknown_24[2];
        int16_t mode;
    } SF2DiscoParticle;
    typedef struct {
        SF2DiscoParticle *first;
        uint8_t unknown_04[26];
        int16_t owner;
        uint8_t unknown_20[4];
        int16_t timer;
        uint8_t unknown_26[6];
        uint8_t type;
    } SF2DiscoEmitter;
    extern SF2DiscoEmitter *mDiscoState_1008;
    extern SF2DiscoWords16 mDiscoParticleMask_28;
    extern SF2DiscoWords16 mDiscoParticleDirection_38;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void ParticleInitEmitterMask(uint8_t *origin, SF2DiscoWords16 *mask);
    extern void ParticleInitDirection(SF2DiscoWords16 *direction, int32_t a, int32_t b);
    extern SF2DiscoEmitter *ParticleStart(int32_t count, int32_t type, int32_t mode);
    extern int32_t rand(void);
    if (mDiscoState_1008 == 0) {
        SF2DiscoWords16 mask = mDiscoParticleMask_28;
        SF2DiscoWords16 direction = mDiscoParticleDirection_38;
        SF2DiscoEmitter *emitter;
        ParticleInitLifeColor(3, 0xFFFFFF);
        ParticleInitAngle(1365, 0, 255);
        ParticleInitEmitterMask(actor->state, &mask);
        particleInitFlag = 0x03040020;
        ParticleInitDirection(&direction, 0, 0);
        particleInitRadius = 4;
        emitter = ParticleStart(30, 7, 2);
        if (emitter) {
            emitter->type = 3;
            emitter->timer = 0;
            mDiscoState_1008 = emitter;
            emitter->owner = actor->id;
        }
    } else {
        SF2DiscoParticle *particle = mDiscoState_1008->first;
        int32_t *origin = (int32_t *)actor->state;
        int32_t count = 0;
        while (particle) {
            SF2DiscoParticle *next;
            particle->mode = 3;
            next = particle->next;
            if (count < 20) {
                int32_t red, green, blue;
                particle->position[0] = origin[0] + (rand() & 63) - 32;
                particle->position[1] = origin[1] + (rand() & 63) - 32;
                particle->position[2] = origin[2] + (rand() & 63) - 32;
                red = rand();
                green = rand();
                blue = rand();
                particle->rgb = ((((red & 0xFF) << 16) + ((green & 0xFF) << 8) + (blue & 0xFF))
                                 & 0x7F7F7F) | 0x808080;
            } else if (!(gExeTick & 1)) {
                particle->position[0] = origin[0] + (rand() & 15) - 8;
                particle->position[1] = origin[1] + (rand() & 31) - 16;
                particle->position[2] = origin[2] + (rand() & 15) - 8;
            }
            count++;
            particle = next;
        }
    }
}
void iTrainHelicopterDrop_300(SF2MissionActor *actor)
{
    typedef struct {
        uint8_t flags;
        uint8_t flags_01;
        int16_t id;
        unsigned timer : 8;
        unsigned rest : 24;
    } SF2TrainDropper;
    typedef struct { int16_t x, y, z; uint8_t unknown_06[2]; int8_t index; uint8_t unknown_09[3]; } SF2TrainPathPoint;
    extern int32_t mTrainDropRetries_1C04;
    extern void NPCEnableGenerator(int32_t generator);
    extern int32_t NPCGenerate(int32_t generator);
    extern void LevelGetPathInfo(int32_t index, int32_t *count, SF2TrainPathPoint **points);
    SF2TrainDropper *dropper = (SF2TrainDropper *)actor;
    if ((dropper->flags_01 & 0x80) && dropper->timer) {
        uint32_t timer = dropper->timer;
        if (timer % 20 == 0) {
            int32_t source = ((int32_t *)&((SF2MissionEntry76 *)gameObjectsInfo)[dropper->id])[12];
            int32_t generator = ((int32_t *)&((SF2MissionEntry76 *)gameObjectsInfo)[source])[12];
            int32_t spawned;
            NPCEnableGenerator(generator);
            NPCSetGeneratorForceFlag(generator, 1);
            spawned = NPCGenerate(generator);
            NPCDisableGenerator(generator);
            if (spawned != -1) {
                SfVector3Words12 position;
                int32_t count;
                SF2TrainPathPoint *points;
                SfMatrixTranslation32View *frame =
                    ((SF2MissionActor *)gGobjArray[source])->node->frame;
                position.word[0] = frame->translation.word[0];
                position.word[1] = frame->translation.word[1];
                position.word[2] = frame->translation.word[2];
                position.word[1] = -position.word[1];
                LevelGetPathInfo(spawned, &count, &points);
                points[0].x = position.word[0];
                points[0].y = position.word[1];
                points[0].z = position.word[2];
                {
                    int32_t last = points[0].index;
                    points[last].x = position.word[0];
                    points[last].z = position.word[2];
                }
                npcForcePath((const uint8_t *)gGobjArray[spawned], 1);
            } else if (++mTrainDropRetries_1C04 < 5) {
                {
                    uint32_t word = ((uint32_t *)dropper)[1];
                    uint32_t next = word + 1;
                    word &= ~0xFF;
                    ((uint32_t *)dropper)[1] = word | (next & 0xFF);
                }
            } else {
                mTrainDropRetries_1C04 = 0;
            }
        }
        {
            uint32_t word = ((uint32_t *)dropper)[1];
            uint32_t next = word - 1;
            word &= ~0xFF;
            ((uint32_t *)dropper)[1] = word | (next & 0xFF);
        }
    }
}