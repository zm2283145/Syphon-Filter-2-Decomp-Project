# Level scripts (`<LEVEL>.SS`)

Every mission FOG archive (FOG layout: marker `0x80000001`, 28-byte directory
entries at offset 16: `name[20]`, start sector, sector count) contains one
`<LEVEL>.SS` entry: compiled level-script bytecode, plain data interpreted by
the main executable. All 26 distinct containers (97,332 bytes) are decompiled
into `src/scripts/<LEVEL>.ss` and rebuilt byte for byte by
`tools/level_script_asm.py`. ByteMatch credits a container in the
`level_scripts` category only while its source assembles to the SHA-256 pinned
in `config/level_script_scope.json` (`tools/level_script_progress.py`).
The tool and the text syntax are shared with the SF3 repository (same engine).

```sh
python tools/level_script_asm.py --survey              # round-trip every extracted .SS
python tools/level_script_asm.py --disassemble [LEVEL]  # (re)write src/scripts/*.ss (exact only)
python tools/level_script_asm.py --verify              # assemble the sources, check hashes (CI)
```

`--verify` needs no game files. `--survey`/`--disassemble` read the containers
that `tools/build_progress.py --disc1-archive ... --disc2-archive ...` extracts
to the ignored `analysis/level_scripts/`.

## Source-built disc placement

```sh
python link/level_scripts.py --disc1-archive DISC1.zip --disc2-archive DISC2.zip --out local/build/combined/scripts
```

Use the original US archives with one raw BIN track each. The command assembles
the tracked sources before reading either archive. It verifies both retail
executables, resolves the `.SS` entries through the ISO9660 and FOG directories,
and compares every packaged sector, including the generated `0xCD` fill, at its
actual disc LBA. It writes one sparse package per disc only after both pass.
Each file is a sequence of ascending little-endian 32-bit LBAs, each followed
by its 2,048-byte user sector. These are not full FOG archives or disc images.

Verification covers 29 placements (38 sectors) on disc 1 and 14 placements
(39 sectors) on disc 2. The 26 distinct containers account for 97,332 bytes,
excluding repeated copies and sector fill. Packaging does not add native
linked code or data to ByteMatch.

## Complete level archives

The [combined build](LINKING.md#reproduce-the-audit) now takes the
source-built script sectors through [full FOG assembly](../link/level_files.py).
It recreates all 17 directory entries in each archive from member lengths,
including the absent slots. It verifies the ISO9660 location and compares
the entire output to the original US disc. The two executable filenames
must agree with their boot configurations.

| US disc | Archives | Script sectors | Linked BNR copies | Complete archive bytes |
| --- | ---: | ---: | ---: | ---: |
| 1 | 29 | 38 | 87 | 84,653,030 |
| 2 | 14 | 39 | 130 | 57,495,912 |
| Total | 43 | 77 | 217 | 142,148,942 |

Each archive contains one assembled script, the four rebuilt system
overlays and the selected mission overlay. The DLF also contains the
mission payload without sector fill. The builder regenerates the nested
BNR archive directories and uses linked modules at 217 placements.
Both TRAIN scenery copies use the [separately rebuilt file](LINKING.md#inherited-scenery-file).
The authenticated archives provide original assets and other untracked
resources.

The [script dispatch checks](../link/script_dispatch.py) follow the INIT
level-name lookup, script path, load and search for `LEVEL`. They compare
the assembler's 128 command slots and 48 condition slots against the
linked MAIN tables. Every occupied slot requires its source relocation,
operand types and the actual handler's linked function extent. These
tables use 163 distinct functions. Nine condition slots are empty.

The private outputs and per-file hashes are under
`local/build/combined/SHARED/levels/`. These are complete level files.
The checks do not exercise the interpreter or build a bootable disc.
The 97,332 distinct bytecode bytes occur in 98,352 placed bytes before
sector fill. They remain excluded from native credit.

## Inventory

43 FOG archives (29 on disc 1, 14 on disc 2) carry 43 `.SS` entries of 1-5
sectors. The bytes through the end of the last script are tracked; the rest of
the last sector is `0xCD` fill and is excluded. 18 multiplayer `ARENAxx.SS`
files are the identical one-script container (`LEVEL`), so the scope has 26
distinct containers. Script counts range from 1 (`ARENA*`) to 20 (`SLUMS`).

## Container

All values little endian.

```
u32 count                       number of script records
u32 offset[count]               file offset of each record (records are contiguous)
record (size = header.size + 4):
  +0  u32 flags                 byte 0 = state/enable flags, byte 3 = timer count
  +4  u32 0                     runtime link
  +8  u32 events                -> event table (timers + 2*timerCount, rounded up to 4)
  +12 u32 data                  -> u16 operand table ("DATA"), up to +16
  +16 u32 timers                -> s16 timer array (timerCount entries)
  +20 u32 0x24                  -> NUL-padded script name; FindScriptByName compares it
  +24 u32 timers                (always equal to +16)
  +28 u32 start                 usually a position inside the event table (some point past
                                the record; kept verbatim)
  +32 u32 size                  offset of the record's last u32 word
  +36 name[]                    padded to 4
  data[], timers[], pad to 4
  event table, terminated by 0xFF00, padded to 4 with one u16 (old buffer contents)
  u32 leftover                  old compiler-buffer contents (e.g. "ONTR"), kept verbatim
```

Text form per record: `script NAME`, `flags`, optional `namefield`, `data`,
`timers`, `timerpad`, `start`, then `event <id> <filter>` ... `endevent`
blocks, optional `eventend`/`tail`, `leftover`, `endscript`.

## Events (`iScriptEvent`, `ScriptEvent` 0x800B38B0)

An event-table entry is `[0xC0 | id, length]`, a filter word, then a command
block ending in `0xFF00`. Filter `0x3FFF` = any; bit `0x8000` = a range of DATA
entries; bit `0x4000` = members of a generator; bit `0x2000` = through DATA;
otherwise it must equal the event parameter. Only the first matching entry
runs. Most events arrive as system messages (`SysScriptEvent` 0x8002A4EC:
`ScriptEvent(value >> 16, value & 0xFFFF)`). Ids confirmed from their senders:

| Id | Meaning (parameter) | Sender |
| ---: | --- | --- |
| 0 | every tick (timers count down; event 8 when one reaches 0) | `iScriptEvent` |
| 1 / 2 | script enabled / disabled | `ScriptEnable` / `ScriptDisable` |
| 8 | timer expired (timer index) | `iScriptEvent` |
| 10 | object used / picked up (object id) | `sf_pickup_complete_notify` 0x800AB8E8, `OBJ_INTR.BNR` |
| 11 | XA/subtitle start (`SubtitleXAStart`) and the `ssDo` command | `SubtitleXAStart`, `ssDo` |
| 16 | script flush / restart | `ScriptFlush` |

## Command blocks (`ssBlockExecute`)

| Word | Meaning | Text form |
| --- | --- | --- |
| `0xFF00` | end of block | `end` |
| `0xFE ll`, `ss`, conditions, body | `if`: true continues at word `ss`, false skips `ll` words | `if` / `cond ...` / `then` / body / `endif` |
| `0xFD ll` | skip `ll` words; as the last word counted by an `if` it jumps over the `else` body | `else`; stand-alone `skip` ... `endskip` |
| `0xFC ll` text | `InterfaceMessage` | `message "..."` |
| `0xFA ll` text | subtitle | `subtitle "..."` |
| `0xF9 ll` text | subtitle, waits | `subtitle_wait "..."` |
| other | `ssCmdArray[hi & 0x7F]` | `<handler> <op1> [<op2>]`; `!` keeps bit 7 of the high byte |

Operand 1 is always read: low-byte bit 7 set = 7-bit immediate (`#n`),
otherwise the next word. Operand 2 is read when the table's second kind is not
255: low-byte bit 6 set (with a word operand 1) = 6-bit immediate, otherwise
the next word. Unused low-byte bits are kept as `/lo=0xNN`. Operand aliases:
`THIS` = `0x1FFF`, `NPCS` = `0x1FFE`.

Conditions (`ssEvaluateIf`, `ssCondArray[hi & 0x3F]`): `cond <handler> <op1>
[<op2>] [/not,and,or,all,any]` (flag bits 0x80, 0x40, 0x20, 0x08, 0x04; other
bits as `x=0x....`).

## Handler tables and names

`src/data/script_commands.c` (`ssCmdArray`, retail 0x8011527C, 128 entries)
and `src/data/script_conditions.c` (`ssCondArray`, 0x801150FC, 48 entries) are
matched main `.data`; the text form names each instruction after its handler.
Names come from the prototype `SYPHON.MAP`: the prototype `ssCmdArray`
(disc 8 build 0x801130E4) has the same 128 slots, which gives the map names of
the four retail handlers that have no symbol of their own
(`ssGobjUseTerrainModel` 0x800AFE50, `ssGobjMessage` 0x800B1DE4, `ssCheckpoint`
0x800B1F90, `ssNpcRadarBlink` 0x800B0DF0). Condition slot 0x26
(`func_800B0B14`) is new in retail (empty in the prototype) and keeps a
placeholder name. A handler used by several slots is written `name@index`.
