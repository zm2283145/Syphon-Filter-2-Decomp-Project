/* Sony PsyQ runtime library routine SpuSetCommonCDReverb (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void SpuSetCommonCDReverb(int32_t on)
{
    extern uint8_t *_spu_RXX;
    if (on == 0) {
        *(uint16_t *)(_spu_RXX + 0x1AA) &= ~4;
    } else {
        *(uint16_t *)(_spu_RXX + 0x1AA) |= 4;
    }
}

