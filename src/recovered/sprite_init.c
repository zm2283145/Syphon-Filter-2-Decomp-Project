#include "sf/recovered.h"

/* Initializes the observed 44-byte retail sprite records. */
void SpriteInit(uint8_t *sprite, int32_t count)
{
    while (count-- > 0) {
        *(uint32_t *)(sprite + 0) = 0;
        *(uint16_t *)(sprite + 6) = 400;
        *(uint16_t *)(sprite + 4) = 400;
        *(uint16_t *)(sprite + 10) = 0;
        *(uint16_t *)(sprite + 8) = 0;
        *(uint16_t *)(sprite + 12) = 0;
        sprite[15] = 0;
        sprite[14] = 0;
        *(uint16_t *)(sprite + 18) = 0;
        *(uint16_t *)(sprite + 16) = 0;
        sprite[22] = 255;
        sprite[21] = 255;
        sprite[20] = 255;
        *(uint16_t *)(sprite + 26) = 0;
        *(uint16_t *)(sprite + 24) = 0;
        *(uint16_t *)(sprite + 30) = 4096;
        *(uint16_t *)(sprite + 28) = 4096;
        *(uint32_t *)(sprite + 32) = 0;
        *(uint32_t *)(sprite + 36) = 0;
        *(uint32_t *)(sprite + 40) = 0;
        sprite += 44;
    }
}
