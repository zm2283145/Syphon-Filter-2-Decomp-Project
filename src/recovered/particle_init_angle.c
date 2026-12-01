#include "sf/recovered.h"

void ParticleInitAngle(uint32_t first, uint32_t second, uint32_t third)
{
    sf2_particle_angle.half_00 = (uint16_t)first;
    sf2_particle_angle.half_02 = (uint16_t)second;
    sf2_particle_angle.word_04 = third;
}
