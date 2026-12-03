# Sound banks - SF2 (SBNK / MMID)

SF1 used Sony VAB headers with an Eidetic prefix ([AUDIO.md](AUDIO.md)). SF2
switched the headers to the **989 Studios sound-library** formats (`SBNK` banks and
`MMID` MIDI collections); the bodies (`.VB`) are still raw SPU ADPCM.
The `SLF.RFF` container is unchanged: HOG #1 = `*.VB`, HOG #2 (at word offset in HOG #1's
stamp) = `*.VH` (`SBNK`) + `MI.MMD` (`MMID`), then a trailing music section.
`COMMON\BEEPSX.*` moved into `XLOAD.HOG` (and the EXE), same SBNK format.

**Confidence: medium** (identified from file contents; the 989snd library code in the EXE has
no prototype symbols beyond the `iSnd*` wrappers).

## SBNK header (decoded from four SF2 banks, AIRBASE AM/PL/RC/MUSIC)
| Off | Size | Field |
|---|---|---|
| 0x00 | char[4] | `'SBNK'` |
| 0x04 | u32 BE | version 1 |
| 0x08 | u32 | 4 |
| 0x0C | char[4] | bank name (`AM02`, `PL02`, `RC02`, level music bank e.g. `air1`) - the tag MIDI blocks refer to |
| 0x10 | u16 | bank id (1, 3, 9, 10) |
| 0x12 | u16 | master volume (0x7F, music 0x78) |
| 0x14 | u32 | 0 |
| 0x18 | u16 | **A** = number of 36-byte sound records |
| 0x1A | u16 | **B** = number of 8-byte records |
| 0x1C | u16 | **C** = number of 24-byte records (tones) |
| 0x1E | u16 | **D** = number of samples in the `.VB` (14 / 16 / 13 / 24) |
| 0x20 | u32 | offset of table 1: A x 36 bytes (always 0x40) |
| 0x24 | u32 | offset of table 2: B x 8 bytes |
| 0x28 | u32 | offset of table 3: C x 24 bytes (+ padding) to end of file |
| 0x2C | u32 | 0 |
| 0x30 | u32 | size of the matching `.VB` body in bytes (exact for all four banks) |
| 0x34.. | | 0 / small values (0x100, 0x1000000...) - not decoded |

Table sizes check exactly for A and B in all four banks (e.g. AM: A=64 -> 0x900 bytes,
B=13 -> 0x68 bytes); table 3 matches C for PL/RC, with padding in AM/MUSIC.
Record fields inside the tables are not decoded (sound -> program/tone/sample mapping).

## MMID header
`'MMID'`, u16 1, u8 0, u8 count (4), collection name (`MI02`), u32 0, then u32 offsets[count]
of `'MID '` records (`'MID '`, u32 1, ..., bank tag such as `PL02`, data offsets).
## Open questions
- Record fields of the three SBNK tables and of MID  records (the 989snd library was used by many 989 Studios titles; matching its
  structures to the EXE code is future work).
