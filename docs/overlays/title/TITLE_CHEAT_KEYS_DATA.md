# TITLE cheat-key table

The January 17, 2000 prototype MAP places `mTitleCheatKeys` immediately
after `mMpModes` at TITLE file offset `0xB364`. In retail, `mMpModes` ends at
`0xB794`, where the expanded 48-byte `mTitleCheatKeys` table begins. Its
two `0xFFFFFFFF` words and final 28 initialized bytes align with retained
prototype fields; the leading and middle words changed. The retail table
occupies `[0xB794, 0xB7C4)` and is followed by four zero padding bytes
before the inferred BSS start. Only the 48 initialized table bytes are
credited.

[`src/overlays/title/data/title_cheat_keys.c`](../../../src/overlays/title/data/title_cheat_keys.c)
rebuilds the full typed table. The field names are provisional because the
MAP gives the owner name, not the meanings of each value. Verify its pinned
address and bytes against both NTSC-U retail discs or the tracked hash:

```powershell
python tools/match_title_cheat_keys.py
python tools/match_title_cheat_keys.py --verify
```

Both modes rebuild **48/48 exact bytes**, SHA-256
`85255a08f17aa18d8327a6204ff17a2c9aaf8856e8f27955840110792517ddc0`.
Read-only checks of SF1 retail TITLE and SF3 retail TITLE/TITLE2 found no
exact 48-byte copy; those games contribute no SF2 matching credit.
