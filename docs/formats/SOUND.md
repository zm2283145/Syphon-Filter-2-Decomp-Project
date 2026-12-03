# Sound banks - SF2 (SBNK / MMID)

SF1 used Sony VAB headers with an Eidetic prefix ([SF1 AUDIO.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/AUDIO.md)). SF2
switched the headers to the **989 Studios sound-library** formats (`SBNK` banks and
`MMID` MIDI collections); the bodies (`.VB`) are still raw SPU ADPCM.
The `SLF.RFF` container is unchanged: HOG #1 = `*.VB`, HOG #2 (at word offset in HOG #1's
stamp) = `*.VH` (`SBNK`) + `MI.MMD` (`MMID`), then a trailing music section.
`COMMON\BEEPSX.*` moved into `XLOAD.HOG` (and the EXE), same SBNK format.

**Confidence: medium** (identified from file contents; the 989snd library code in the EXE has
no prototype symbols beyond the `iSnd*` wrappers).

## SBNK (`*.VH`)
| Off | Field (observed) |
|---|---|
| 0x00 | `'SBNK'` |
| 0x04 | u32 big-endian 1 (version) |
| 0x08 | u32 (4) |
| 0x0C | 4-char bank name (`AM02`, `PL02`, `MI02`...) - SF2 bumps the SF1 suffix `03` -> `02` |
| 0x10 | u16 1, u16 0x7F (volume) |
| 0x18 | u16 0x40 (pan), u16 counts (e.g. 0x0D, 0x15, 0x0E: programs / tones / sounds) |
| 0x20 | u32 offsets of the internal tables (0x40, 0x940, 0x9A8) |
| 0x30 | u32 size of the matching `.VB` body (AM: 0x16ED0 = AM.VB size) |
| 0x40.. | sound / program records, each tagged with the bank name |

## MMID (`*.MMD`)
| Off | Field |
|---|---|
| 0x00 | `'MMID'` |
| 0x04 | u16 1, u16 count (4) |
| 0x08 | collection name (`MI02`) |
| 0x10 | u32 offsets[count] of `'MID '` records |
| `MID ` record | `'MID '`, u32 1, ..., 4-char bank tag the sequence plays on (`PL02`), offsets |

## Open questions
- Full field list (the 989snd library was used by many 989 Studios titles; matching its
  structures to the EXE code is future work).
