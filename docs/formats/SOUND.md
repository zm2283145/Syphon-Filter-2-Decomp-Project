# Sound banks - SF2 / SF3 (989snd SBNK / MMID)

SF1 used Sony VAB headers with an Eidetic prefix (SF1 `AUDIO.md`). SF2 and SF3 use the
**989 Studios sound library** (989snd, `snd_*` in the prototype `SYPHON.MAP`): `SBNK` banks and
`MMID` MIDI collections; the bodies (`.VB`) are raw SPU ADPCM.
The `SLF.RFF` container is unchanged: HOG #1 = `*.VB`, HOG #2 = `*.VH` (`SBNK`) + `MI.MMD`
(`MMID`), then a trailing music section (another `MMID`, the level music). `BEEPSX.VH/.VB`
(menu sounds) sit in `XLOAD.HOG` and the EXE.

**Tool:** `docs/formats/tools/sound.py` - `bank VH VB -o DIR` writes one WAV per sample (with
loop points and unity note in a `smpl` chunk) plus a JSON of sounds / programs / tones;
`midi MMD -o DIR` writes one standard MIDI file per stream. Every SF2 AIRBASE and SF3 LONDON1
bank, both `BEEPSX` banks and all their MIDI streams convert; the number of samples found
equals the header's sample count in every bank.

**Confidence:** high for the layouts below (code: `snd_EndBankTransfer`, `snd_RegisterMIDI`,
`snd_PlaySoundVolPan`, `snd_IsSoundALooper`, `snd_GetSoundVol/Pitch`, `snd_PlayMIDISound`,
matched on `claude/sf2-main-b` plus the SF2 prototype disassembly); a few header words are open.

## SBNK header
| Off | Size | Field |
|---|---|---|
| 0x00 | char[4] | `'SBNK'` |
| 0x04 | u32 BE | version 1 |
| 0x08 | u32 | 4 |
| 0x0C | char[4] | bank id (`AM02`, `PL02`, `RC02`, music bank `air1`, `BEEP`) - `snd_FindBankByID` compares this word; sound and MIDI records refer to banks by it |
| 0x10 | u8 | bank number (`snd_FindBankByNum`) |
| 0x12 | u8 | master volume (0x7F, music 0x78) |
| 0x14 | u32 | runtime: next bank in `gBankListHead` list |
| 0x18 | s16 | number of sounds (36-byte records) |
| 0x1A | s16 | number of programs (8-byte records) |
| 0x1C | s16 | number of tones (24-byte records) |
| 0x1E | s16 | number of samples in the `.VB` |
| 0x20 | off | sounds (0x40) |
| 0x24 | off | programs |
| 0x28 | off | tones |
| 0x2C | u32 | runtime: SPU RAM address of the body (`snd_SRAMFree(+0x2C, +0x30)`) |
| 0x30 | u32 | size of the `.VB` body |
| 0x34 | 12 bytes | not decoded |

`snd_EndBankTransfer` relocates the program tone pointers (+ bank address) and adds the SPU
address to every tone's sample offset.

## Sound record (36 bytes) - what `snd_PlaySoundVolPan(bank, sound, vol, pan)` plays
| Off | Field |
|---|---|
| 0x00 | s32 type (below) |
| 0x04 | bank id the sound plays from (resolved to a bank pointer by `snd_ResolveBankXREFS`; a sound whose bank is missing does not play) |
| 0x08 | id of the MIDI block for types 4/5 (snd_ResolveBankXREFS -> snd_FindMIDIBlock, stored at +0x1C); equal to the bank id in other records |
| 0x0C | u8 (2 in most records) |
| 0x0D | u8 program (types 1-3) / number of following member sounds (type 14) |
| 0x0E, 0x0F | u8 note (current, default) - key used to pick tones (`snd_CollectTones`) |
| 0x10, 0x11 | u8 fine pitch (current, default); for type 4 a zero here makes it a looper |
| 0x12, 0x13 | u8 volume (current, default; -1 = default) |
| 0x14, 0x16 | s16 pan (current, default; -1 = default) |
| 0x18 | u8 passed to the voice as its group / reverb selector |
| 0x19 | u8 stream index inside an MMID collection (snd_GetRealMIDIStream) |
| 0x1C | runtime: bitmask of voices playing it (types 1-3) / MIDI block pointer (4/5) |

| Type | Behaviour (`snd_PlaySoundVolPan` jump table) |
|---|---|
| 0, 7-13 | nothing (returns -1) - empty slot |
| 1, 6 | key on every tone of the program whose key range holds the note |
| 2 | same, but stop the sound first if it is still playing (retrigger) |
| 3 | same, but refuse while it is playing; looper (`snd_IsSoundALooper`) |
| 4, 5 | MIDI sound: hand the record to the MIDI player (`snd_PlayMIDISound`); 5 always loops, 4 loops when fine = 0 |
| 14 | polyphony group: the next `+0x0D` records are its members; the first one not playing is started |

## Program (8 bytes)
`u8 tone_count; u8 volume; s16 pan; u32 offset of its first tone` (tones are contiguous).

## Tone (24 bytes)
| Off | Field |
|---|---|
| 0x00 | u8 priority (voice allocation) |
| 0x01 | u8 volume |
| 0x02 | u8 centre note (the key at which the sample plays at 44.1 kHz) |
| 0x03 | u8 centre fine |
| 0x04 | s16 pan |
| 0x06, 0x07 | u8 key range low / high |
| 0x08, 0x09 | s8 pitch-bend range low / high |
| 0x0A | u16 SPU ADSR1 |
| 0x0C | u16 SPU ADSR2 |
| 0x0E | u16 flags (bit 0 passed to the voice; reverb) |
| 0x10 | runtime: voice number |
| 0x14 | u32 sample offset in the `.VB` (SPU address after load) |

Samples are standard VAG bodies: a silent first block, data, the end block (flag 1, or 3
for loops, loop start = block with flag 4), then an `07 77 77..` terminator block.

## MMID collection and MID streams
```
'MMID', u16 1, u8 0, u8 count, char id[4] (MI02 / level tag), u32 0, u32 offsets[count]
```
Each offset points to a `'MID '` block (`snd_RegisterMIDI`):

| Off | Field |
|---|---|
| 0x00 | `'MID '` |
| 0x04 | u32 1 |
| 0x0C | runtime: next MIDI block |
| 0x10 | bank id the stream plays on (resolved to a bank pointer at +0x14) |
| 0x18 | offset of the event data (from the block start); +0x1C runtime play pointer |
| 0x20 | runtime: parent MMID |
| 0x2C | u32 tempo, microseconds per quarter note |
| 0x38 | u32 ticks per quarter note (240) |
| 0x3C | u8 volume |
| 0x54 | u8[16] channel volumes (0x7F) |
| 0x84 | u16[16] pitch-bend (0x2000) |

The event data is a standard MIDI track body (delta times, running status, meta events,
`FF 2F 00` end) except that SysEx events are stored as raw `F0 75 .. F7` without a length
(989-specific loop / marker messages). `sound.py midi` adds the lengths and writes format-0
SMF files; programs map to the SBNK programs of the stream's bank.
