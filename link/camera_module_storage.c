#include <stdint.h>

#if defined(OBJ_SCAM)
uint8_t OBJ_SCAM_D_0D58 = 0;
uint8_t OBJ_SCAM_D_0D60 = 0;
#elif defined(OBJ_IMAG)
uint16_t OBJ_IMAG_D_0570[6] = {0};
#else
#error Select the retail module
#endif
