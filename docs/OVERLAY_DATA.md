# SF2 retail overlay data scope

The NTSC-U retail Disc 1 and Disc 2 copies of `INIT.OVL`, `MENU.OVL`,
`MOVIE.OVL`, and `TITLE.OVL` have identical SHA-256 hashes per file. Their
file identities and the currently defensible data ranges are recorded in
[`config/overlay_data_scope.json`](../config/overlay_data_scope.json). Run
`python tools/verify_overlay_data_scope.py` from the repository root to check
those hashes and ranges against locally extracted inputs. The verifier emits
only counts and never copies game bytes into the repository.

## Confirmed retail data

| File | Half-open file range | Bytes | Evidence |
| --- | ---: | ---: | --- |
| `MOVIE.OVL` `.data` | `[0x4580, 0x55C0)` | 4,160 | This entire range is byte-identical to the January 17 prototype's mapped `.data` range `[0x45D0, 0x5610)`. Both the December 21 and January 17 prototype maps give `movie.data` size `0x1040`. Retail code ends before `0x4580`. |

The following retail `MOVIE.OVL` suffix `[0x55C0, 0x59F0)` contains 1,072
zero bytes, equal to `movie.bss` size `0x430` in both prototype maps. It is
excluded from data progress. A prototype match identifies a section boundary;
it does **not** mean source has been reconstructed. Matched overlay data remains
**zero bytes**.

The January map places `gNumDecodingBuffers` at `.data + 0x1C` and
`gRingBufferNumSectors` at `.data + 0x34`. Retail code stores to their apparent
counterparts at `0x801466EC` and `0x80146704`. Subtracting the matching file
offsets (`0x459C` and `0x45B4`) independently gives `0x80142150` as a
**candidate MOVIE load base**. A third `gMovieOpenFlag` reference to
`0x80146710` agrees with `.data + 0x40`. This is a cross-checked static
inference; a loader trace would establish the runtime mapping directly.

## Still unresolved

- `INIT.OVL`: disassembly locates a pointer table at `0xFEF8`, a candidate
  `.data` start. Its retail end and BSS start are not yet established. The two
  prototypes' section sizes differ.
- `MENU.OVL`: disassembly ends with a NOP at file offset `0x8ADC`, suggesting
  `.data` starts at `0x8AE0`. The retail data end is not independently confirmed.
- `MOVIE.OVL`: `.rdata` still needs an independently established retail end.
- `TITLE.OVL`: disassembly ends with a NOP at `0xAC04`; pointer-like words
  begin at `0xAC08`, a candidate `.data` start. Its end is unresolved.

The unresolved ranges are deliberately absent from the confirmed data scope.
No zero-filled BSS or unverified region should increase a ByteMatch matched
byte count. Retail file offsets are not runtime addresses; the candidate MOVIE
mapping above needs direct loader corroboration.
