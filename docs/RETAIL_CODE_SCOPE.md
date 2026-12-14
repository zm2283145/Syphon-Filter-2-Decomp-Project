# Retail main-code scope

The ByteMatch version `SCUS_944.51_MAIN` covers the NTSC-U retail executable's
main `.text` from `0x80010000` through `0x801087DB` (end exclusive
`0x801087DC`): **1,017,820 bytes**. Disc 1 `SCUS_944.51` and Disc 2
`SCUS_944.92` have the same full executable SHA-256 and therefore the same
code bytes. The scoped code SHA-256 is
`0f2c66cb653a292be692b5b38f938277b6018a27ba1a2198ec0aee22c9f220bf`.

The January 17, 2000 prototype linker map starts `.text` at `0x80010000` and
ends it at `0x801063DC`. Its final callable instruction sequence is at
`0x801063CC`–`0x801063D4`, followed by four zero bytes before `.rdata`.
The same sequence is at `0x801087CC`–`0x801087D4` in retail, again followed
by four zero bytes. The following retail bytes contain read-only tables and
the string “Paul is dead.” This identifies `0x801087DC` as the retail
`.text` boundary by comparison with the mapped prototype layout. The PS-X EXE
header load address is `0x80010000`, and instructions begin there. These
checks use the locally supplied retail and prototype files; no game bytes or
linker map are committed.

After the independently pinned non-code exclusions in
`config/main_code_exclusions.json`, the code denominator is **834,720 bytes**.
The exclusions are the [player-animation archive and five CAS/XA tables](BYTEMATCH.md#main-code-exclusions), `_patch1Array`,
the retail-zero particle slot populated at runtime, 132 bytes of SDK alignment,
12 bytes of display globals at 0x8001D170 and eight bytes of LOS globals at
0x80099780, the 384-byte normalization lookup and 24 bytes of SDK signatures.
Only the globals, tables and signatures have separate [MAIN data](MAIN_DATA.md) owners.
The particle slot's existing direct-call target is retained as
runtime-entry evidence, not as a recovered retail-zero function.

`tools/build_progress.py` partitions the remaining bytes into exact
recovered C/assembly/library functions and unrecovered gaps. It rebuilds the
registered sources with the pinned PS1 toolchain against the retail bytes,
links the independently qualified SDK routines, wraps the actual retail
spans in local ELF files, and asks objdiff to generate a metadata-only report.
The gaps have no source object and therefore count as zero matched bytes.
The current report matches **683,972 bytes**, about **81.887%** of the
code denominator. Assembly and SDK categories are views of these same bytes,
not additive totals or authored-C claims.

The first report treated each entire unrecovered gap as a single function,
which displayed a misleading total of 38, then 49 as more exact functions
were added. The revised report scans all four-byte-aligned words in retail
`.text` for MIPS `jal` instructions (opcode 3), calculates each destination,
and keeps unique destinations inside the code range. This yields **1,887
direct-call targets**. Unknown gaps are subdivided at these targets; known
exact functions retain their own entries. The early revised objdiff report had
**1,964 candidate entries**; the count changes when a recovered function
splits a gap or resolves a candidate boundary. The address inventory is tracked
as metadata in `config/retail_call_targets.json` and rechecked against the
local retail executable when the report is regenerated.

This is a research inventory, not a verified count of SF2 functions. A `jal`
target can be a local helper, a few decoded words could be embedded data,
and functions reached only indirectly can be absent. The synthetic gap
boundaries likewise do not prove original function ends. ByteMatch's
**code-byte percentage remains exact for the chosen scope**; its function
percentage is approximate until retail boundaries are established.

The map names and prototype byte comparisons are research leads. Only retail
bytes independently reproduced by registered source or qualified library
inputs count as matched code. The overlays have
separate `overlay_code` and `overlay_data` categories in the same report.
