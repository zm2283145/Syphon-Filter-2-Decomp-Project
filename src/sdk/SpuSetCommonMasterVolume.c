/* Sony PsyQ runtime library routine SpuSetCommonMasterVolume (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void SpuSetCommonMasterVolume(int16_t left, int16_t right)
{
    extern uint8_t *_spu_RXX;
    *(int16_t *)(_spu_RXX + 0x180) = left & 0x7FFF;
    *(int16_t *)(_spu_RXX + 0x182) = right & 0x7FFF;
}

