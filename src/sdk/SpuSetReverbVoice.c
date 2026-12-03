/* Sony PsyQ runtime library routine SpuSetReverbVoice (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
uint32_t SpuSetReverbVoice(int32_t on, uint32_t bits)
{
    extern uint32_t _SpuSetAnyVoice(int32_t on, uint32_t bits, int32_t lo, int32_t hi);
    return _SpuSetAnyVoice(on, bits, 0xCC, 0xCD);
}

