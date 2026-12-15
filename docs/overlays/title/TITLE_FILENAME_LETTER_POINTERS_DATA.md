# TITLE filename letter pointers

The January 17, 2000 prototype MAP bounds `mFilenameLettersPointers` at
`[0xAD98, 0xADB8)` in the TITLE overlay and names `mFilenameLetters` in BSS.
Both NTSC-U retail discs preserve the eight-pointer table at
`TITLE.OVL` `[0xB1A8, 0xB1C8)`. Each pointer addresses the next four-byte
filename letter record. The table SHA-256 is
`7dd80a021b5aefd5e20b5e73d52e17af6795b4d485bee20bbe38774097d3862e`.

[`title_filename_letter_pointers.c`](../../../src/overlays/title/data/title_filename_letter_pointers.c)
defines a typed array of pointers to eight four-byte records. The
[`match_title_filename_letter_pointers.py`](../../../tools/match_title_filename_letter_pointers.py)
verifier checks the prototype MAP, each pointer stride and relocation, both
retail discs, and the pinned source build:

```powershell
python tools/match_title_filename_letter_pointers.py
python tools/match_title_filename_letter_pointers.py --verify
```

Only the 32 initialized pointer bytes receive source-match credit. The
pointed-to BSS records do not. The exact table was absent from the inspected
SF1 retail TITLE and SF3 retail TITLE/TITLE2 overlays.
