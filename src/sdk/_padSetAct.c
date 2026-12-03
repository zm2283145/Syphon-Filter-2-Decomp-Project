/* Sony PsyQ runtime library routine _padSetAct (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void _padSetAct(uint8_t *pad, SfAddress table, uint8_t size)
{
    *(SfAddress *)(pad + 0x28) = table;
    pad[0x34] = size;
}

