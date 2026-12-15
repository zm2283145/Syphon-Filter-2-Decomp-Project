# TITLE multiplayer options entries

The January 17, 2000 prototype MAP places `mMpOptionsEntries` at TITLE
file offset `0xB0AC` and bounds it by `mMpPlayerHandicapPtr` 84 bytes later.
Retail has the corresponding seven 12-byte records at `[0xB4DC, 0xB530)`.
The option values are unchanged. Their pointer fields relocate to named
`mMpSfxPtr`, `mMpMusicPtr`, `mMpVoicePtr`, or positions within
`mStrings`; label pointers use `mMpMainHStrings` at the same offsets as the prototype.

[`src/overlays/title/data/title_mp_options_entries.c`](../../../src/overlays/title/data/title_mp_options_entries.c)
rebuilds the seven typed records. Field meanings beyond the names above are
provisional. The source-built region contains only initialized values and
pointers; none of the pointed-to data is credited by this range.

```powershell
python tools/match_title_mp_options_entries.py
python tools/match_title_mp_options_entries.py --verify
```

Both commands rebuild **84/84 exact bytes** on the two NTSC-U retail discs,
SHA-256 `e3a7bfaefb3cc2835102fa49a30084c7f0efd04981416b2ac024e5a35ef130e7`.
Read-only searches found no exact 84-byte copy in SF1 retail TITLE or SF3
retail TITLE/TITLE2; those games give no SF2 matching credit.
