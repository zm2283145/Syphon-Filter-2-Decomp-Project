/* Original INIT word slots. Each relocation names the function in the selected bank. */
#include <stdint.h>
extern void ColoInit(void);
extern void AirbaseInit(void);
extern void HwayInit(void);
extern void BridgeInit(void);
extern void AirbasexInit(void);
extern void TrainInit(void);
extern void Train2Init(void);
extern void WreckInit(void);
extern void DarkmuseInit(void);
extern void ChinbossInit(void);
extern void DiscoInit(void);
extern void MoscowInit(void);
extern void Moscow2Init(void);
extern void Moscow3Init(void);
extern void GulagInit(void);
extern void Gulag2Init(void);
extern void Labs1Init(int32_t mode);
extern void Labs2Init(void);
extern void SlumsInit(void);
extern void Slums2Init(void);
extern void GarageInit(void);
extern void Arena1Init(void);

const unsigned int D_80158954[43] = {
    (unsigned int)ColoInit, (unsigned int)AirbaseInit, (unsigned int)HwayInit, (unsigned int)BridgeInit,
    (unsigned int)AirbasexInit, (unsigned int)TrainInit, (unsigned int)Train2Init, (unsigned int)WreckInit,
    (unsigned int)DarkmuseInit, (unsigned int)ChinbossInit, (unsigned int)DiscoInit, (unsigned int)MoscowInit,
    (unsigned int)Moscow2Init, (unsigned int)Moscow3Init, (unsigned int)GulagInit, (unsigned int)Gulag2Init,
    (unsigned int)Labs1Init, (unsigned int)Labs2Init, (unsigned int)SlumsInit, (unsigned int)Slums2Init,
    (unsigned int)GarageInit, (unsigned int)GulagInit, (unsigned int)GulagInit, (unsigned int)Arena1Init,
    (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init,
    (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init,
    (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init,
    (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init,
    (unsigned int)Arena1Init, (unsigned int)Arena1Init, (unsigned int)Arena1Init,
};
