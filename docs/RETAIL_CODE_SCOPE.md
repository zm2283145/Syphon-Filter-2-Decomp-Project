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

`tools/build_progress.py` partitions every byte in that interval into exact
recovered C functions and unrecovered gaps. It rebuilds each C function with
the pinned PS1 toolchain against the retail bytes, wraps the actual retail
spans in local ELF files, and asks objdiff to generate a metadata-only report.
The gaps have no source object and therefore count as zero matched bytes.
The current report matches **28,616 bytes**, about **2.811%** of the scope.

The first report treated each entire unrecovered gap as a single function,
which displayed a misleading total of 38, then 49 as more exact functions
were added. The revised report scans all four-byte-aligned words in retail
`.text` for MIPS `jal` instructions (opcode 3), calculates each destination,
and keeps unique destinations inside the code range. This yields **1,887
direct-call targets**. Unknown gaps are subdivided at these targets; known
exact functions retain their own entries. The resulting objdiff report has
**1,964 candidate entries**; the count can change when a recovered function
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
bytes reproduced by authored C count as matched code. The overlays have
separate `overlay_code` and `overlay_data` categories in the same report.
