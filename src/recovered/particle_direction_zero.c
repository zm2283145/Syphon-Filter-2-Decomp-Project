#include "sf/recovered.h"

void ParticleInitDirectionZero(void)
{
    sf2_particle_direction_word0 = 0;
    sf2_particle_direction_word1 = 0;
    sf2_particle_direction_vector[0] = 0;
    sf2_particle_direction_vector[1] = 0;
    sf2_particle_direction_vector[2] = 0;
}
