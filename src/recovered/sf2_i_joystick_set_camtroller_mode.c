/* iJoystickSetCamtrollerMode: SF3 port (relocation-masked match). SetOrClearState
 * writes the highest active mode back through &mode; the caller stores the return
 * value at offset 472 in its camera state. */
int iJoystickSetCamtrollerMode(uint8_t *joy, int mode, int on)
{
    extern int SetOrClearState(uint32_t *states, int count, int index, unsigned char set, int *highest);
    extern int JoystickSetMode(uint8_t *joy, int mode);

    if ((unsigned char)SetOrClearState((uint32_t *)(joy + 0x1dc), 19, mode, (uint8_t)on, &mode))
        JoystickSetMode(joy,
             *(int *)(*(uint8_t **)(joy + 0x1d4) + mode * 12));
    *(int *)(joy + 0x244) = *(int *)(*(uint8_t **)(joy + 0x1d4) + mode * 12 + 8);
    return mode;
}
