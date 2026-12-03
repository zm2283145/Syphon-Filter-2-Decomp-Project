#include "sf/recovered.h"

int particleWeatherZOffset(int *pos, int *dir)
{
    extern unsigned char particleHotboxFlag;
    extern int particleHotboxPos[];
    extern int particleHotboxDepth;
    extern int particleInHotboxCounter;
    extern int sf_weather_z_offset_8011f16c;
    extern int SquareRoot0(int);
    int target;
    if (particleHotboxFlag) {
        int dx = pos[0] - particleHotboxPos[0];
        int dz = pos[2] - particleHotboxPos[2];
        if (dir[0] * dx + dir[2] * dz <= 0)
            target = particleHotboxDepth;
        else {
            target = (particleHotboxDepth >> 1) - SquareRoot0(dx * dx + dz * dz);
            if (target < 0)
                target = 0;
            target += 1000;
        }
        if (sf_weather_z_offset_8011f16c < target)
            sf_weather_z_offset_8011f16c += 200;
        else
            sf_weather_z_offset_8011f16c = target;
        if (particleInHotboxCounter < 255)
            particleInHotboxCounter++;
    } else {
        sf_weather_z_offset_8011f16c -= 200;
        if (sf_weather_z_offset_8011f16c < 0)
            sf_weather_z_offset_8011f16c = 0;
        particleInHotboxCounter = 0;
    }
    return sf_weather_z_offset_8011f16c;
}
