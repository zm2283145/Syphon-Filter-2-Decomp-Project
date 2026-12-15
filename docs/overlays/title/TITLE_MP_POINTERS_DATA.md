# TITLE multiplayer string pointers

Three small initialized pointer groups sit between the TITLE multiplayer
entry tables. The January 17, 2000 prototype MAP names each owner and the
string objects they point to. The NTSC-U retail build preserves each owner’s
size and pointer offsets while relocating the BSS strings.

| Source-built owner | Retail file range | Bytes | Prototype file range |
| --- | --- | ---: | --- |
| `mMpScorePtr`, `mMpTimePtr` | `[0xB4A4, 0xB4AC)` | 8 | `[0xB074, 0xB07C)` |
| `mMpSfxPtr`, `mMpMusicPtr`, `mMpVoicePtr` | `[0xB4D0, 0xB4DC)` | 12 | `[0xB0A0, 0xB0AC)` |
| `mMpPlayerHandicapPtr` | `[0xB530, 0xB538)` | 8 | `[0xB100, 0xB108)` |

The typed sources are
[`title_mp_score_time_ptrs.c`](../../../src/overlays/title/data/title_mp_score_time_ptrs.c),
[`title_mp_volume_ptrs.c`](../../../src/overlays/title/data/title_mp_volume_ptrs.c), and
[`title_mp_handicap_ptrs.c`](../../../src/overlays/title/data/title_mp_handicap_ptrs.c).
Each pointer is initialized from a named string symbol or a 20-byte offset
within `mMpPlayerHandicapString`. The verifiers pin those symbols and rebuild
only **28 initialized pointer bytes** on both retail discs:

```powershell
python tools/match_title_mp_score_time_ptrs.py
python tools/match_title_mp_volume_ptrs.py
python tools/match_title_mp_handicap_ptrs.py
```

Each also accepts `--verify` for a pinned-hash rebuild without disc images.
Their respective SHA-256 hashes are
`9ccfe8ba2ba55d05ef4c523cbf2a7768a4f6f9cfa819702b7c8e99983ae9ec91`,
`5a42e5fd444bccb32162c301bab93365fbc0473af1455a4195fabe69a03808ae`,
and `02f709d01835e21533069bc855fc98fda5e3e0ebdb8dca2539f0323625f6954b`.
The string bytes themselves are BSS and receive no data-match credit. Read-only
checks of SF1 retail TITLE and SF3 retail TITLE/TITLE2 found no exact copy of
these pointer groups; those games give no SF2 matching credit.
