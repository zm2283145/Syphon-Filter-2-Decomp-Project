/* Sony PsyQ runtime library routine CdStatus (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
int32_t CdStatus(void)
{
    extern uint8_t CD_status;
    return CD_status;
}

