# TITLE multiplayer main entries

The January 17, 2000 prototype MAP bounds `mMpMainEntries` between
`0x80157F3C` and `mMpSfxPtr` at `0x80157F60`, giving three 12-byte records
at TITLE file `[0xB07C, 0xB0A0)`. Retail has the corresponding 36-byte
sequence at `[0xB4AC, 0xB4D0)` on both NTSC-U discs.

[`src/overlays/title/data/title_mp_main_entries.c`](../../../src/overlays/title/data/title_mp_main_entries.c)
models the three records with typed fields. Their setting pointers refer to `mStrings` plus offsets or the named
`mMpScorePtr`; label pointers refer to `mMpMainHStrings`. These symbols
relocate consistently between the prototype MAP and retail. The exact
field meanings remain provisional. The source and pinned linker rebuild
only the 36 initialized pointer/constant bytes; the pointed-to BSS is not
credited.

```powershell
python tools/match_title_mp_main_entries.py
python tools/match_title_mp_main_entries.py --verify
```

Both commands rebuild **36/36 exact bytes**, SHA-256
`b1a80cc8b04b2005955475594423419498f52a4b5daa3526a565aecdb9db5ebe`.
Read-only searches found no exact 36-byte copy in SF1 retail TITLE or SF3
retail TITLE/TITLE2; those games give no SF2 matching credit.
