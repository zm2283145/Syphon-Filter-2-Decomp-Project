# TITLE query and namer state

The January 17, 2000 prototype MAP names 13 adjacent TITLE `.data` owners
from `mQueryString` through `mCardFailedCallback`, ending at `mModes`.
Their prototype file range `[0xADB8, 0xAE94)` corresponds to NTSC-U retail
`TITLE.OVL` `[0xB1C8, 0xB2A4)`. The 220-byte retail SHA-256 is
`4221c797d2b4c0b3bc15b68ee34c3959db3c8c50d9941d9f291492bad0d216be`
on both discs.

[`title_query_namer_state.c`](../../../src/overlays/title/data/title_query_namer_state.c)
rebuilds typed two-record query, save, and namer entry arrays, nine chooser
entries, and the named state and callback globals. The January and retail
regions differ in exactly four relocated pointers and the initial title
mode (`14` versus `15`); all other words agree. The array and zero-valued
globals are physically within the MAP-bounded initialized `.data` section.
They are explicitly compiled into `.data`; no BSS bytes are credited. The
compiler appends four alignment bytes outside the 220-byte matched range.

The [verifier](../../../tools/match_title_query_namer_state.py) checks all 13 MAP
owners, every prototype and retail word, both retail discs, and the pinned
source build:

```powershell
python tools/match_title_query_namer_state.py
python tools/match_title_query_namer_state.py --verify
```

The external save/namer prompt labels are provisional. The exact 220-byte
range is absent from the inspected SF1 retail TITLE and SF3 retail
TITLE/TITLE2 overlays.
