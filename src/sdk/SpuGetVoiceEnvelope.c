/* Sony PsyQ runtime library routine SpuGetVoiceEnvelope (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void SpuGetVoiceEnvelope(int32_t voice, int16_t *envelope)
{
    extern uint8_t *_spu_RXX;
    *envelope = *(int16_t *)(_spu_RXX + voice * 16 + 12);
}


