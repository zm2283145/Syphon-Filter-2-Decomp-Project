# TITLE multiplayer model filename pointers

The January 17, 2000 prototype MAP bounds `mMpModelFilenames` between
`0x801576D4` and `mMpArenaNames` at `0x80157744`, giving 28 four-byte
pointers. In both NTSC-U retail discs, the corresponding 112-byte table is
`TITLE.OVL` `[0xAC0C, 0xAC7C)` (SHA-256
`811b6051c7b2b8657335db749005d8d04015d56cf8dc073f6696ce91907264cb`).
Each pointer targets a null-terminated character model filename in the TITLE
read-only data. The 28 names, including `GABE`, `LIAN`, and `VLAD`, match the
prototype strings. Their file offsets moved by 12 bytes while preserving
their order and contents.

[`title_mp_model_filenames.c`](../../../src/overlays/title/data/title_mp_model_filenames.c)
defines a typed array of symbolic string pointers. The [pinned
verifier](../../../tools/match_title_mp_model_filenames.py) checks the prototype MAP,
all 28 pointer targets and string contents, the two retail overlay hashes,
and an exact source rebuild:

```powershell
python tools/match_title_mp_model_filenames.py
python tools/match_title_mp_model_filenames.py --verify
```

Only the 112 initialized pointer bytes are a source match. The pointed-to
strings have not been rebuilt or credited. The exact pointer table does not
occur in the inspected SF1 retail TITLE or SF3 retail TITLE/TITLE2 overlays.
