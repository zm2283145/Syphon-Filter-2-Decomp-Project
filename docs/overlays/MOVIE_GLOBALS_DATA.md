# MOVIE initialized globals

The January 17, 2000 prototype MAP places 24 named MOVIE globals from
`gMovieFile` through `gMovieColorMode` at the start of MOVIE `.data`.
Their mapped addresses are `0x80147C90` through `0x80147CE0`, corresponding
to prototype file `[0x45D0, 0x4624)`. Retail MOVIE has the same 84 bytes at
`[0x4580, 0x45D4)` on both NTSC-U discs. Every named variable keeps its
relative offset; the retail runtime addresses are the prototype names
shifted by `-0x15C0`.

[`src/overlays/movie/data/movie_data_globals.c`](../../src/overlays/movie/data/movie_data_globals.c)
rebuilds the 24 typed variables, including two pointer arrays and byte flags.
The `.data` placement keeps each named symbol at its mapped offset. The
linker pads the section after the final variable; the verifier credits only
the 84 initialized bytes and excludes the padding and all BSS.

```powershell
python tools/match_movie_globals.py
python tools/match_movie_globals.py --verify
```

Both commands rebuild **84/84 exact bytes**, SHA-256
`bf26251dbb34544881d0fd64c5c524d76e465aff2ca81cc829207ee6109d4758`.
A read-only search found the same 84-byte sequence in SF1 retail MOVIE at
file offset `0x43B0` and SF3 retail MOVIE at `0x4580`. This supports shared
engine data layout, but those copies give no additional SF2 matching credit.
