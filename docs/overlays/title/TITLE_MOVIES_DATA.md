# TITLE movie descriptor reconstruction

The January 17 SF2 prototype MAP names `mTitleModeMovies`, `mStartupMovies`,
`mTitleScreenMovie`, and `mTitleDemoMovies`. The mapped prototype table has
seven 24-byte descriptors starting at file offset `0xA89C`. Retail has eight
descriptors starting at `0xAC94`: the original entries correspond to retail
entries 1–7, with several changed fields. Retail also has six descriptor
pointers at `0xAD54`, which point to entries 0, 1, 2, 3, 4, and 6. The
prototype's six pointers start at `0xA944` and point to its entries 0, 1, 2,
3, 4, and 6. The extra retail entry is therefore a new leading descriptor.

[`src/overlays/title/data/title_movies.c`](../../../src/overlays/title/data/title_movies.c) reconstructs
the eight typed records and their symbolic pointers. The control fields and
reserved words retain provisional names; their gameplay meanings are still
unknown. The pinned compiler places the four-pointer array in `.data` and the
two singleton pointers in `.sdata`; the linker combines them in the observed
retail order. The expected runtime address is `0x801565E4`, using the
independently inferred TITLE load base `0x8014B950`.

[`config/title_movies_data.json`](../../../config/title_movies_data.json) pins both
retail executable fingerprints, the overlay fingerprint, the 216-byte region
fingerprint, and all four symbol addresses. Rebuild and compare with both local
retail discs:

```powershell
python tools/match_title_movies.py
```

For CI without disc images, rebuild and compare with the pinned retail hash:

```powershell
python tools/match_title_movies.py --verify
```

Both checks yield **216/216 exact initialized-data bytes**, SHA-256
`5865c7ea606eb3e574ffd74d6364058e2da3d4557dfa2de80879da255fbfe453`.
This range has no BSS. A read-only comparison finds no exact 216-byte table
in SF1 or SF3 retail TITLE; SF3 does contain the first 24-byte descriptor
shape. That comparison gives no SF2 matched-byte credit.
