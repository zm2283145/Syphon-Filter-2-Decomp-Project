# SF2 retail overlay data scope

The NTSC-U retail Disc 1 and Disc 2 copies of `INIT.OVL`, `MENU.OVL`,
`MOVIE.OVL`, and `TITLE.OVL` have identical SHA-256 hashes per file. Their
file identities and the currently defensible data ranges are recorded in
[`config/overlay_data_scope.json`](../../config/overlay_data_scope.json). Run
`python tools/verify_overlay_data_scope.py` from the repository root to check
those hashes and ranges against locally extracted inputs. The verifier emits
only counts and never copies game bytes into the repository.

## Confirmed retail data

| File | Half-open file range | Bytes | Evidence |
| --- | ---: | ---: | --- |
| `MOVIE.OVL` named globals | `[0x4580, 0x45D4)` | 84 | The January MAP names 24 variables at the start of `.data`. Typed C rebuilds their retail values and offsets on both discs. |
| `MOVIE.OVL` remaining `.data` | `[0x45D4, 0x55C0)` | 4,076 | This unrecovered remainder is byte-identical to the January prototype. Together with the globals above, it forms the `0x1040`-byte `.data` section in both prototype maps. |
| `TITLE.OVL` `mCardErrors` pointer | `[0xAC08, 0xAC0C)` | 4 | The MAP names the first `.data` owner; typed C rebuilds the relocated pointer only. |
| `TITLE.OVL` `mMpModelFilenames` | `[0xAC0C, 0xAC7C)` | 112 | Twenty-eight typed pointers target named model filenames in TITLE read-only data. The January MAP bounds the table and all string identities agree after relocation. |
| `TITLE.OVL` multiplayer setup globals | `[0xAC7C, 0xAC94)` | 24 | Six MAP-named objects contain two relocated pointers and four zero counters in initialized `.data`; linker padding is excluded. |
| `TITLE.OVL` movie descriptors and pointers | `[0xAC94, 0xAD6C)` | 216 | The January map names the owners; the retail table adds one leading descriptor. Typed C rebuilds all bytes exactly on both discs. |
| `TITLE.OVL` `mFilenameArray` | `[0xAD6C, 0xADA8)` | 60 | Fifteen initialized pointers address successive 40-byte `mFileList` BSS records. Typed C rebuilds the pointers only. |
| `TITLE.OVL` `mFilenameLettersPointers` | `[0xB1A8, 0xB1C8)` | 32 | Eight pointers address successive four-byte `mFilenameLetters` BSS records; the BSS bytes are excluded. |
| `TITLE.OVL` query and namer state | `[0xB1C8, 0xB2A4)` | 220 | Typed entry arrays and MAP-named state fields rebuild; four pointers relocate and the initial title mode changes from 14 to 15. |
| `TITLE.OVL` `mModes` table | `[0xB2A4, 0xB484)` | 480 | The January map bounds `mModes` at `[0xAE94, 0xB074)` in its overlay file. At retail offset `+0x410`, 65 of 120 words are unchanged and 46 relocated words point to the corresponding named TITLE functions using the independently inferred runtime base `0x8014B950`. |
| `TITLE.OVL` score and time pointers | `[0xB4A4, 0xB4AC)` | 8 | Two named pointers relocate to the corresponding BSS strings; typed C rebuilds the initialized pointer bytes. |
| `TITLE.OVL` `mMpMainEntries` | `[0xB4AC, 0xB4D0)` | 36 | Three typed records preserve their values and relocate pointers to named strings and score state. |
| `TITLE.OVL` volume pointers | `[0xB4D0, 0xB4DC)` | 12 | Three named pointers relocate to SFX, music, and voice BSS strings. |
| `TITLE.OVL` `mMpOptionsEntries` | `[0xB4DC, 0xB530)` | 84 | Seven typed records preserve values and relocate named option/string pointers. |
| `TITLE.OVL` handicap pointers | `[0xB530, 0xB538)` | 8 | Two typed pointers address the handicap BSS string at offsets zero and 20. |
| `TITLE.OVL` `mMpPlayerEntries` | `[0xB538, 0xB5C8)` | 144 | Twelve typed records preserve values and pointer offsets. |
| `TITLE.OVL` `mMpControllerEntries` | `[0xB5C8, 0xB6A0)` | 216 | Eighteen typed records preserve counts and pointer offsets across both player sets. |
| `TITLE.OVL` `controllerAssignments` | `[0xB6A0, 0xB6B0)` | 16 | Four source-built `-1` initializers occupy the MAP-bounded table. |
| `TITLE.OVL` multiplayer mode tables | `[0xB6B0, 0xB6D4)` | 36 | The mapped adjacent `mTitleMpMode` and `mMpPositions` objects are byte-identical at their retail location and rebuild from typed C. |
| `TITLE.OVL` `mMpModes` | `[0xB6D4, 0xB794)` | 192 | Six typed 32-byte records preserve their counts and null slots; named callbacks and entry-array pointers relocate consistently from the January MAP. |
| `TITLE.OVL` `mTitleCheatKeys` | `[0xB794, 0xB7C4)` | 48 | The January map places this table after `mMpModes`; retail adds four bytes and retains aligned fields. Typed C rebuilds the complete retail table. |

The `mModes` table is a confirmed **subrange** of initialized data. Its SHA-256
is `00ac7522892e8bff6d376d2650a4e1f371065ca435a63c1c1aae589bed67591b`
on both retail discs. Eight more aligned words are pointer-shaped in both
builds; the full table is not byte-identical because code and data addresses
changed. Confirmed data scope now totals **6,108 bytes**. The typed C
`mModes` initializer rebuilds all **480 bytes** exactly on both retail discs.
The typed [TITLE movie table](title/TITLE_MOVIES_DATA.md) rebuilds another **216 bytes**.
The [filename pointers](title/TITLE_FILENAME_ARRAY_DATA.md), [multiplayer mode
tables](title/TITLE_MP_MODE_DATA.md), and [cheat-key table](title/TITLE_CHEAT_KEYS_DATA.md)
rebuild **60 + 36 + 48 = 144 bytes**. The [six multiplayer mode
descriptors](title/TITLE_MP_MODES_DATA.md) add **192 bytes**, and the [MOVIE
globals](MOVIE_GLOBALS_DATA.md) add **84 bytes**. Matched initialized data
now totals **2,032 bytes**. The five [main](title/TITLE_MP_MAIN_ENTRIES_DATA.md),
[options](title/TITLE_MP_OPTIONS_ENTRIES_DATA.md),
[player](title/TITLE_MP_PLAYER_ENTRIES_DATA.md),
[controller](title/TITLE_MP_CONTROLLER_ENTRIES_DATA.md), and
[assignment](title/TITLE_CONTROLLER_ASSIGNMENTS_DATA.md) tables add **496 bytes**.
The three [multiplayer pointer groups](title/TITLE_MP_POINTERS_DATA.md) add **28 bytes**.
The [model filename pointer table](title/TITLE_MP_MODEL_FILENAMES_DATA.md) adds
**112 bytes**; its read-only strings have not yet been source-rebuilt.
The [card error pointer](title/TITLE_CARD_ERRORS_POINTER_DATA.md),
[multiplayer setup globals](title/TITLE_MP_SETUP_GLOBALS_DATA.md),
[filename letter pointers](title/TITLE_FILENAME_LETTER_POINTERS_DATA.md), and
[query/namer state](title/TITLE_QUERY_NAMER_STATE_DATA.md) add another
**4 + 24 + 32 + 220 = 280 bytes**.
The remaining **4,076 confirmed bytes** are MOVIE data without a source match.

The following retail `MOVIE.OVL` suffix `[0x55C0, 0x59F0)` contains 1,072
zero bytes, equal to `movie.bss` size `0x430` in both prototype maps. It is
excluded from data progress. A prototype match identifies a section boundary;
it does **not** mean source has been reconstructed. The remaining 4,076 confirmed MOVIE data bytes have no source match yet.

The January map places `gNumDecodingBuffers` at `.data + 0x1C` and
`gRingBufferNumSectors` at `.data + 0x34`. Retail code stores to their apparent
counterparts at `0x801466EC` and `0x80146704`. Subtracting the matching file
offsets (`0x459C` and `0x45B4`) independently gives `0x80142150` as a
**candidate MOVIE load base**. A third `gMovieOpenFlag` reference to
`0x80146710` agrees with `.data + 0x40`. This is a cross-checked static
inference; a loader trace would establish the runtime mapping directly.

## Last initialized objects

The offsets below are US retail file offsets. The maps and other releases
corroborate the object identities. Only the directly supported bytes count.

* INIT resets the camera ID with a halfword store at `+0xEC3C` and
  increments it with a halfword load and store at `+0xED60` and `+0xED78`.
  Both prototype maps place `gCameraAnimIds` immediately before the BSS
  starting with `mModelAssociatedFireData`. The gap between their addresses
  is four bytes in December and eight in January. The US counter ends
  at `+0x1022A`, six bytes before BSS.
* MENU uses the fifth consecutive halfword as the menu repeat step. The
  loads at `+0x7484` and `+0x74A4` and stores at `+0x78C4` and `+0x78F8`
  refer to `+0x8FD0`. The first BSS object, `mMenuString`, starts at
  `+0x8FD8`. PAL English 1.0 places the corresponding halfword at
  `+0x9020` and the first BSS reference at `+0x9024`.
* TITLE has six switch destinations in `[+0x780, +0x798)`, then an empty
  string. The call at `+0xA730` passes `0x8014C0E8` to `TextReplaceString`.
  Its character counter at `0x800A6238` stops on the first NUL. PAL
  English 1.0 shares this literal at `+0x6EC` with a second caller and
  places the switch directly before code. The US string owns one byte,
  leaving seven bytes before code at `+0x7A0`.

## INIT and MENU storage boundaries

The January map's section sizes agree with both retail files and the
active retail references below. The linker checks those references as
well as the zero suffixes. Neither six-byte gap above belongs to BSS.

* INIT `[+0x10230, +0x11B90)` starts at `0x80168AA8`. The fire table
  has a count, padding, seven keys and seven list heads. Its reset and
  bounded loops place the next pointer at `+0x3C` relative to BSS.
  Loading polygons start at `+0x40`, the 16 by 32 halfword shadow texture
  at `+0xCF0`, level sounds at `+0x10F0`, plasma at `+0x1118` and ambient
  sounds at `+0x1928`. `gINTRFACEHog` is at the exclusive end, not inside.
* MENU `[+0x8FD8, +0x9560)` starts at `0x8014B128`. The menu string
  reference, selection rectangle at `+0x90`, previous modes at `+0x260`
  and string table at `+0x3B0` agree with the map. `iMenuTextFinallyHere`
  populates 118 pointers, ending exactly at `+0x588` relative to BSS.

## TITLE storage boundary

Both prototype maps put `mFileList` at the start of TITLE BSS. The
retail directory call at `+0x3D10` receives `0x80157118` as argument
three and a limit of 15. Each record is 40 bytes. The first filename
pointer at `+0xAD6C` has the same value, and the next counter starts
at `0x80157370`, exactly 600 bytes later. With load base `0x8014B950`,
BSS starts at `+0xB7C8`. The report excludes the four alignment bytes
after `mTitleCheatKeys` and the entire `[0xB7C8, 0xCF28)` suffix.

## Still unresolved

- `INIT.OVL` and `MENU.OVL`: the six bytes before each BSS start remain
  unowned. No initialized data coverage follows from the storage boundaries.
- `MOVIE.OVL`: `.rdata` still needs an independently established retail end.
- `TITLE.OVL`: disassembly ends with a NOP at `0xAC04`; pointer-like words
  begin at `0xAC08`, a candidate `.data` start. The `mModes` subrange above is
  established. The named tables above cover only part of the initialized data.

The unresolved ranges are deliberately absent from the confirmed data scope.
No zero-filled BSS or unverified region should increase a ByteMatch matched
byte count. Retail file offsets are not runtime addresses; the candidate MOVIE
mapping above needs direct loader corroboration.
