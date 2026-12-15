# TITLE controller assignments

The January 17, 2000 prototype MAP places `controllerAssignments`
between `mMpControllerEntries` and `mTitleMpMode`, a 16-byte table at
TITLE file `[0xB270, 0xB280)`. Retail has the same four `-1` initializers
at `[0xB6A0, 0xB6B0)`, between the corresponding tables on both discs.

[`src/overlays/title/data/title_controller_assignments.c`](../../../src/overlays/title/data/title_controller_assignments.c)
rebuilds the typed four-entry array. The name and boundaries come from the
MAP; the 16-byte all-`0xFF` sequence alone is not evidence of shared code
or data in another game.

```powershell
python tools/match_title_controller_assignments.py
python tools/match_title_controller_assignments.py --verify
```

Both commands rebuild **16/16 exact initialized-data bytes**, SHA-256
`5ac6a5945f16500911219129984ba8b387a06f24fe383ce4e81a73294065461b`.
No BSS or adjacent linker padding is credited.
