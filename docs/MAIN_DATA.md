# Main executable data

ByteMatch tracks every initialized byte of the retail main executable
`SCUS_944.51` data sections as the `main_data` category (with per-section
views `main_data_rdata`, `main_data_data`, `main_data_sdata`). Code
percentages are unaffected: these bytes are data units (`total_data`), never
code units. The scope is pinned in `config/main_data_scope.json`.

| Section | Retail range (half-open) | Bytes | Boundary evidence |
| --- | --- | ---: | --- |
| `.rdata` | `0x801087DC`-`0x8010C1E4` | 14,856 | Starts at the retail `.text` end; ends where the prototype's first `.data` object (`hmdMin`) appears, after the same final `.rdata` strings as the prototype. |
| `.data` | `0x8010C1E4`-`0x8011EC64` | 76,416 | Ends at the retail GP base (`lui/addiu gp` at `0x800F8614`); the prototype MAP has `__data_orgend = __sdata_org = __SN_GP_BASE`. |
| `.sdata` | `0x8011EC64`-`0x8011F48C` | 2,088 | Ends where the entry routine (`0x800F8598`) starts clearing BSS. |
| **Total** | | **93,360** | |

Not tracked (documented in the scope file):

* `.sbss`/`.bss` `0x8011F48C`-`0x80142150`: zeroed at startup, nothing to match.
* `0x80142150`-`0x8016A408`: all-zero overlay load area (overlays are tracked in their own categories).
* `0x8016A408`-`0x801EC800`: embedded HOG asset archives (prototype MAP group `load`:
  `INTRFACEHog`, `SPFXHog`, `XLOADHog`). They are linked game assets rather than
  compiled source, so they are not counted as decompilation data.

## Matching data from source

Each credited object is one C file under `src/data/`, listed in
`config/main_data_objects.json` with its section, retail address, size,
SHA-256, symbols and any external symbol addresses. `tools/match_main_data.py`
compiles it with the pinned GCC 2.7.2 / maspsx toolchain, links the expected
section at the retail address (input sections aligned to 4 bytes, other
sections must be empty), checks the unpadded size from the compiler's assembly,
and compares the bytes with the retail executable (or, in CI with `--verify`,
with the tracked SHA-256). Unlisted bytes stay `UnrecoveredData_*` units with
zero credit.

Names follow the January 2000 prototype `SYPHON.MAP`. A prototype data symbol
is placed in retail where its prototype bytes reappear (pointer words treated
as relocatable) in address order; an object boundary is accepted when the next
symbol is found exactly one prototype size later. Where a group was edited for
retail, the comment in the C file says how the boundaries were placed.
Element types are authored from the byte layout unless the map or code
establishes the original type.