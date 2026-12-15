# TITLE card error pointer

The January 17, 2000 prototype MAP places `mCardErrors` at the start of
TITLE `.data` (`0x801576D0`) and `mMpModelFilenames` four bytes later. The
prototype pointer value is `0x801598EC`. Both NTSC-U retail discs have its
corresponding initialized pointer at `TITLE.OVL` `[0xAC08, 0xAC0C)`, with
value `0x801587B4` and SHA-256
`aed22f86bc21124d7b9ce631bd4a0d70fefcf21dceaf18342a2d8f4ad07897db`.

[`title_card_errors_pointer.c`](../../../src/overlays/title/data/title_card_errors_pointer.c)
rebuilds this four-byte pointer from an external table symbol. The
[`match_title_card_errors_pointer.py`](../../../tools/match_title_card_errors_pointer.py)
verifier checks the prototype MAP and pointer, both retail discs, and the
pinned source build:

```powershell
python tools/match_title_card_errors_pointer.py
python tools/match_title_card_errors_pointer.py --verify
```

The external table label `mCardErrorArray` is provisional. Only the
initialized pointer receives source-match credit; its target bytes do not.
