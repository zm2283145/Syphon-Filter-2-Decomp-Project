#include "sf/recovered.h"

void ParticleInitLifeColorNoInfrared(uint32_t life, uint32_t color)
{
    sf2_particle_life_color_word0 = life;
    sf2_particle_life_color_word1 = color;
    sf2_particle_life_color_word2 = 0;
    sf2_particle_life_color_word3 = 0;
}
