# TITLE multiplayer player entries

The January 17, 2000 prototype MAP places `mMpPlayerEntries` at TITLE
file offset `0xB108` and bounds it by `mMpControllerEntries` 144 bytes later.
Retail has the corresponding twelve 12-byte records at `[0xB538, 0xB5C8)`.
Their values are unchanged; pointer fields relocate to the named
`mMpPlayerHandicapPtr` or positions within `mStrings`; label pointers use
`mMpPlayerHStrings` at the same offsets as the prototype.

[`src/overlays/title/data/title_mp_player_entries.c`](../../../src/overlays/title/data/title_mp_player_entries.c)
rebuilds the twelve typed records. Field semantics beyond the mapped names
remain provisional. Only the initialized records are credited, not their
pointer targets.

```powershell
python tools/match_title_mp_player_entries.py
python tools/match_title_mp_player_entries.py --verify
```

Both commands rebuild **144/144 exact bytes** on both NTSC-U retail discs,
SHA-256 `84d4185873fb9fffba99f3667190b1e8907ceea57a338a2556b31042648badaf`.
Read-only searches found no exact 144-byte copy in SF1 retail TITLE or SF3
retail TITLE/TITLE2; those games give no SF2 matching credit.
