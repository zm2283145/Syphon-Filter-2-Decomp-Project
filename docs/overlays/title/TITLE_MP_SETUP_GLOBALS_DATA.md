# TITLE multiplayer setup globals

The January 17, 2000 prototype MAP names six adjacent initialized globals
from `mMpArenaNames` through `mMpPlayersUnlocked`. Its range
`[0xA884, 0xA89C)` in the prototype TITLE overlay maps to retail
`TITLE.OVL` `[0xAC7C, 0xAC94)`. The retail 24-byte SHA-256 is
`4c999eb32950828b882b1885e255e1cc6f30c468f7974a45404f57a4a9a7d8e3`
on both NTSC-U discs.

The first two words are pointers to arena and model name sources. Their
prototype addresses `0x80139BD0` and `0x801597D8` relocate to retail
`0x80138630` and `0x801586A0`. The four loaded/unlocked counters are zero
in both builds. The source keeps these named objects in `.data`; the compiler
adds eight bytes of trailing section padding, which are excluded from the
24-byte source match.

[`title_mp_setup_globals.c`](../../../src/overlays/title/data/title_mp_setup_globals.c)
rebuilds the pointer and counter initializers. The [verifier](../../../tools/match_title_mp_setup_globals.py)
checks the prototype MAP and values, exact retail ranges on both discs, and
the pinned source build:

```powershell
python tools/match_title_mp_setup_globals.py
python tools/match_title_mp_setup_globals.py --verify
```

The external arena/model source labels in the manifest are provisional;
their addresses and pointer fields are fixed by the retail bytes. The 24-byte
sequence is absent from the inspected SF1 retail TITLE and SF3 retail
TITLE/TITLE2 overlays.
