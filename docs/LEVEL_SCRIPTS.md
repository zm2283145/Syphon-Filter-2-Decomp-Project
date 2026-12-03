# Level scripts (`<LEVEL>.SS`)

Every mission FOG archive (FOG layout: marker `0x80000001`, 28-byte directory
entries at offset 16: `name[20]`, start sector, sector count) contains one
`<LEVEL>.SS` entry. It is **compiled level-script bytecode**: plain data
interpreted by the main executable, not MIPS code and not a relocatable module.
The original scripts were written in a text language and compiled by an offline
tool; reproducing a `.SS` byte-for-byte means writing the script source plus an
assembler for this format. ByteMatch tracks the containers in the
`level_scripts` category (`config/level_script_scope.json`, built by
`tools/level_script_progress.py`) with zero credit until such a rebuilder exists.

## Inventory

43 FOG archives (29 on disc 1, 14 on disc 2) carry 43 `.SS` entries of 1-5
sectors. The bytes through the end of the last script are tracked; the rest of
the last sector is `0xCD` fill (the compiler's uninitialized-heap pattern) and is
excluded. 18 multiplayer `ARENAxx.SS` files are the identical one-script
container (`LEVEL`), so the scope has **26 distinct containers, 97,332 bytes**.
Script counts range from 1 (`ARENA*`) to 20 (`SLUMS`); most mission files start
with a script named `DAMNIT` and end with `LEVEL`.

## Container format (little-endian)

```
u32 script_count
u32 script_offset[script_count]      ; from file start, 4-byte aligned
-- per script, at script_offset[i] --
u8  flags[4]                         ; e.g. 01 01 00 00; 01 00 FF 04
u32 reserved                         ; 0 in every retail file
u32 block_a, block_b, block_c        ; offsets from the script start (pointers after load)
u32 name_offset                      ; 0x24; FindScriptByName strcmp()s the word at script+20
u32 block_d, block_e                 ; offsets from the script start
u32 end_offset                       ; script size; one further u32 follows each script
char name[]                          ; e.g. "DAMNIT", "OPEN_SESAME", NUL-padded to 4
u16 bytecode[]                       ; event/condition/command blocks
```

The word after each script's end is sometimes zero and sometimes leftover text
from the compiler's buffer (e.g. `ONTR`, `RATA`), which confirms the files were
written from an unscrubbed buffer and must be reproduced verbatim.

## Interpreter (main executable, prototype names)

* `ScriptInit` (INIT overlay) loads the container, fills `ssScriptArray`/
  `ssScriptCount`/`ssLevelScript`, and converts the header offsets to pointers.
* `FindScriptByName`, `FindScriptEntry`, `ScriptEnable`/`ScriptDisable`,
  `ScriptSave`/`ScriptRestore`/`ScriptReset`, `ScriptEvent`/`iScriptEvent`
  manage scripts at run time.
* `ssBlockExecute` runs a block of 16-bit instructions. For instruction `h`:
  * `h == 0xFF00`: end of block.
  * high byte `0xFE`: `if`: `ssEvaluateIf(p + 2 halfwords)` evaluates a condition
    list through `ssCondArray`; when false, skip `p[1]` halfwords, else the low
    byte gives the instruction length in halfwords.
  * `0xFD`/`0xFA`: skip `low byte` halfwords; `0xFC`: `InterfaceMessage`;
    `0xF9`: `Subtitle` (inline text).
  * otherwise `(h >> 8) & 0x7F` indexes `ssCmdArray` (8-byte entries:
    function pointer, `s16` argument-1 kind, `s16` argument-2 kind; 128 entries,
    retail `0x8011527C`). Bit `0x80` of the low byte makes argument 1 an
    immediate 7-bit value (else the next halfword); bit `0x40` likewise makes
    argument 2 a 6-bit immediate. Argument values with bit `0x2000` are variable
    references (`ssData`/`ssThis` tables); `0x1FFF` means "this object"; kind
    `0xFF` means no argument. Special argument values iterate a command over all
    matching NPCs/objects before calling the `ss*` handler (the ~150 `ss*` command
    and condition functions in the map, e.g. `ssNpcEnable`, `ssVarIsEqual`).

The `ssCmdArray` and `ssCondArray` tables themselves are main `.data` objects
tracked in the `main_data` category.