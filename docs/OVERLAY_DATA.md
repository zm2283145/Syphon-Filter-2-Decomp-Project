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
| `TITLE.OVL` movie descriptors and pointers | `[0xAC94, 0xAD6C)` | 216 | The January map names the owners; the retail table adds one leading descriptor. Typed C rebuilds all bytes exactly on both discs. |
| `TITLE.OVL` `mFilenameArray` | `[0xAD6C, 0xADA8)` | 60 | Fifteen initialized pointers address successive 40-byte `mFileList` BSS records. Typed C rebuilds the pointers only. |
| `TITLE.OVL` `mModes` table | `[0xB2A4, 0xB484)` | 480 | The January map bounds `mModes` at `[0xAE94, 0xB074)` in its overlay file. At retail offset `+0x410`, 65 of 120 words are unchanged and 46 relocated words point to the corresponding named TITLE functions using the independently inferred runtime base `0x8014B950`. |
| `TITLE.OVL` multiplayer mode tables | `[0xB6B0, 0xB6D4)` | 36 | The mapped adjacent `mTitleMpMode` and `mMpPositions` objects are byte-identical at their retail location and rebuild from typed C. |
| `TITLE.OVL` `mTitleCheatKeys` | `[0xB794, 0xB7C4)` | 48 | The January map places this table after `mMpModes`; retail adds four bytes and retains aligned fields. Typed C rebuilds the complete retail table. |

The TITLE table is a confirmed **subrange** of initialized data. Its SHA-256
is `00ac7522892e8bff6d376d2650a4e1f371065ca435a63c1c1aae589bed67591b`
on both retail discs. Eight more aligned words are pointer-shaped in both
builds; the full table is not byte-identical because code and data addresses
changed. Confirmed data scope now totals **5,000 bytes**. The typed C
`mModes` initializer rebuilds all **480 bytes** exactly on both retail discs.
The typed [TITLE movie table](TITLE_MOVIES_DATA.md) rebuilds another **216 bytes**.
The [filename pointers](TITLE_FILENAME_ARRAY_DATA.md), [multiplayer mode
tables](TITLE_MP_MODE_DATA.md), and [cheat-key table](TITLE_CHEAT_KEYS_DATA.md)
rebuild **60 + 36 + 48 = 144 bytes**. Matched initialized data now totals
**840 bytes**; the remaining **4,160 confirmed bytes** are MOVIE data without
a source match.

The following retail `MOVIE.OVL` suffix `[0x55C0, 0x59F0)` contains 1,072
zero bytes, equal to `movie.bss` size `0x430` in both prototype maps. It is
excluded from data progress. A prototype match identifies a section boundary;
it does **not** mean source has been reconstructed. The remaining 4,160 confirmed MOVIE data bytes have no source match yet.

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
  begin at `0xAC08`, a candidate `.data` start. The `mModes` subrange above is
  established; the full retail `.data` end and BSS start remain unresolved.

The unresolved ranges are deliberately absent from the confirmed data scope.
No zero-filled BSS or unverified region should increase a ByteMatch matched
byte count. Retail file offsets are not runtime addresses; the candidate MOVIE
mapping above needs direct loader corroboration.
