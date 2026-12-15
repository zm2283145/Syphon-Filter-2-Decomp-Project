# TITLE multiplayer mode descriptor table

The January 17, 2000 prototype MAP places `mMpModes` at TITLE file offset
`0xB2A4`, ending at `mTitleCheatKeys` 192 bytes later. Retail has six
corresponding 32-byte mode descriptors at `[0xB6D4, 0xB794)`. Each record
contains a count, an entry-array pointer, and six callback slots. The six
counts and the zero callback slots are unchanged. The remaining nonzero
pointers relocate to retail arrays or code with the same MAP names. Two
entry-array pointers select interiors of the player/controller arrays;
these are expressed as typed array offsets in C.

[`src/overlays/title/data/title_mp_modes.c`](../../../src/overlays/title/data/title_mp_modes.c)
rebuilds the six records using named symbols. The callback signatures are
provisional; the table's pointer values and layout are exact. The verifier
pins the TITLE overlay, table, link address, symbol addresses, and both
NTSC-U retail executables:

```powershell
python tools/match_title_mp_modes.py
python tools/match_title_mp_modes.py --verify
```

Both modes rebuild **192/192 exact initialized-data bytes**, SHA-256
`1c91d82e9bfb7f0ff7f24c3a5c5fa1f440022f85a892f3672edb21f360eec758`.
Read-only searches found no exact 192-byte copy in SF1 retail TITLE or SF3
retail TITLE/TITLE2; those games give no SF2 matching credit. This table ends
immediately before the expanded retail `mTitleCheatKeys` table; no BSS bytes
are included.
