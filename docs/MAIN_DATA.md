# Main executable data

ByteMatch tracks every initialized byte of the retail main executable
`SCUS_944.51` data sections as the `main_data` category (with per-section
views `main_data_rdata`, `main_data_data`, `main_data_sdata`). These bytes are data units (`total_data`), never
code units. The scope is pinned in `config/main_data_scope.json`.

| Section | Retail range (half-open) | Bytes | Boundary evidence |
| --- | --- | ---: | --- |
| `.rdata` | `0x801087DC`-`0x8010C1E4` | 14,856 | Starts at the retail `.text` end; ends where the prototype's first `.data` object (`hmdMin`) appears, after the same final `.rdata` strings as the prototype. |
| `.data` | `0x8010C1E4`-`0x8011EC64` | 76,416 | Ends at the retail GP base (`lui/addiu gp` at `0x800F8614`); the prototype MAP has `__data_orgend = __sdata_org = __SN_GP_BASE`. |
| `.sdata` | `0x8011EC64`-`0x8011F48C` | 2,088 | Ends where the entry routine (`0x800F8598`) starts clearing BSS. |
| Display globals | `0x8001D170`-`0x8001D17C` | 12 | Three initialized words embedded in the display module. |
| LOS globals | `0x80099780`-`0x80099788` | 8 | Two writable pointers between `gLOSFace` and `LOSRotBoxV`. |
| **Total** | | **93,380** | |

`src/data/los_globals.c` rebuilds `gTestHit` and `gTestRay` at the two
addresses checked by the linker. The January map places them at offsets
380 and 384 from `gLOSFace`, before `LOSRotBoxV` at offset 388. Both US
images have the same layout: a return and delay slot, two zero words,
then `LOSRotBoxV`. Stores at 0x800997B4 and 0x800997BC save its third and
fourth arguments. Loads at 0x80099704, 0x80099744 and 0x8009974C use the
same words. Neither word is a direct control-flow target.

The display globals have one data owner in `src/data/display_globals.c`.
The linker checks all three symbols. The matching interval must appear in
the main-code exclusions with the same hash. The ordinary contiguous
sections after the code still start at 0x801087DC. Both prototype maps
name gFlashIntensity, gAmbientLight and gCollidePolys consecutively at
0x8001C9EC and 0x8001CC1C respectively. Both executables match the retail
window including the preceding return, delay slot and following prologue.
Retail stores to the first two words at 0x80016A00 and 0x800AE1DC.
The third is the named zero word before EGSDisplaySetupGTENoLight.
No direct retail call or jump enters the three words.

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