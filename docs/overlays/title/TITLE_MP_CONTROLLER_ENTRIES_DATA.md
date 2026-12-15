# TITLE multiplayer controller entries

The January 17, 2000 prototype MAP bounds `mMpControllerEntries` between
`0x80158058` and `controllerAssignments` at `0x80158130`: eighteen 12-byte
records at TITLE file `[0xB198, 0xB270)`. Retail has their corresponding
216-byte table at `[0xB5C8, 0xB6A0)` on both NTSC-U discs.

Each record has a choice count and two pointers. The counts and offsets
within the named `mStrings` and `mMpPlayerHStrings` objects remain
the same across prototype and retail; the pointer addresses relocate with the TITLE data. The final
nine records mirror the first nine for the second player, with different
label offsets. [`src/overlays/title/data/title_mp_controller_entries.c`](../../../src/overlays/title/data/title_mp_controller_entries.c)
rebuilds those typed records. Exact field semantics remain provisional.

```powershell
python tools/match_title_mp_controller_entries.py
python tools/match_title_mp_controller_entries.py --verify
```

Both commands rebuild **216/216 exact initialized-data bytes**, SHA-256
`317ee529154a09128ae3ee39b0349f6d776b07c9b90b0eb58f7a114542dfd4d9`.
The linker adds eight trailing zero padding bytes; neither they nor the
pointed-to data are credited by this range. Read-only searches found no
exact 216-byte copy in SF1 retail TITLE or SF3 retail TITLE/TITLE2; those
games give no SF2 matching credit.
