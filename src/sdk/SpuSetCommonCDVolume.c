/* Sony PsyQ runtime library routine SpuSetCommonCDVolume (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void SpuSetCommonCDVolume(int16_t left, int16_t right)
{
    extern uint8_t *_spu_RXX;
    *(int16_t *)(_spu_RXX + 0x1B0) = left;
    *(int16_t *)(_spu_RXX + 0x1B2) = right;
}

