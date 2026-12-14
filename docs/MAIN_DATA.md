# Main executable data

ByteMatch tracks every initialized byte of the retail main executable
`SCUS_944.51` data sections as the `main_data` category (with per-section
views `main_data_rdata`, `main_data_data`, `main_data_sdata`, `main_data_sdk`). These bytes are data units (`total_data`), never
code units. The scope is pinned in `config/main_data_scope.json` and `tools/sdk_tags.py`.

| Section | Retail range (half-open) | Bytes | Boundary evidence |
| --- | --- | ---: | --- |
| `.rdata` | `0x801087DC`-`0x8010C1E4` | 14,856 | Starts at the retail `.text` end; ends where the prototype's first `.data` object (`hmdMin`) appears, after the same final `.rdata` strings as the prototype. |
| `.data` | `0x8010C1E4`-`0x8011EC64` | 76,416 | Ends at the retail GP base (`lui/addiu gp` at `0x800F8614`); the prototype MAP has `__data_orgend = __sdata_org = __SN_GP_BASE`. |
| `.sdata` | `0x8011EC64`-`0x8011F48C` | 2,088 | Ends where the entry routine (`0x800F8598`) starts clearing BSS. |
| Display globals | `0x8001D170`-`0x8001D17C` | 12 | Three initialized words embedded in the display module. |
| LOS globals | `0x80099780`-`0x80099788` | 8 | Two writable pointers between `gLOSFace` and `LOSRotBoxV`. |
| `gCASDat` | `0x800ECA5C`-`0x800EE64C` | 7,152 | 149 action records of 48 bytes |
| `gXAScenes1` | `0x800EE64C`-`0x800EE740` | 244 | 377 streams, 25 offsets |
| `gXAScenes2` | `0x800EE740`-`0x800EE860` | 288 | 544 streams, 36 offsets |
| `gXATrash` | `0x800EE860`-`0x800EE92C` | 204 | 240 streams, 15 offsets |
| `gCASAnimDat` | `0x800EE92C`-`0x800EFC6C` | 4,928 | 153 animation records and a 32-byte sentinel |
| `_nrm_dat` | `0x800BE254`-`0x800BE3D4` | 384 | 192 signed halfword factors |
| [PsyQ signatures](SDK_LIBRARIES.md#retail-alignment) | Three pre-export records | 24 | Verified from original 4.5 modules |
| Uncredited alignment | `0x8010915D`-`0x80109160`, `0x8011F049`-`0x8011F04C` | -6 | Included in gross sections above |
| **Total** | | **106,598** | |

The January map places `_nrm_dat` at 0x800BC288, exactly 384 bytes before
`EGSLensFlareAddLightSourceToCamera`. Retail halfword loads at 0x80010BF8
and 0x80099E68 use the same index: subtract 64, double, then add the
relocated table base. For each n from 64 through 255 the initializer is
the integer square root of `(1 << 30) / n` using integer division. All
192 entries match both discs. This is a read-only table, not GTE code.

The compiler emits 33 `.rdata` and 317 `.sdata` bytes for the level-name
strings, ending with `AIRBASEX` and `COLO` including their terminators.
Both following objects start with word-aligned scalars. The verifier pins
both neighboring owners and checks the three zero bytes between each pair
in addition to the unchanged gross section hashes.

The five tables after the [player archive](BYTEMATCH.md#main-code-exclusions)
are individually built and linked. `CASInitOnceOnly` binds `casActions`
and `casAnimations` at the two CAS addresses. All 149 action IDs occur
exactly once; the animation scan preserves repeated IDs 38, 175 and 177.
`iCASIsActionValid` tests the action masks, and `iCASUpdateAnimData` reads
the two state sets and flag masks at offsets 8, 16, 24 and 28.

The January map spans exactly 154 animation records from `gCASAnimDat`
to `Gssub_make_matrix`, as does retail. The last record starts with
`id = -1, events = -1`. Its remaining 28 zero bytes occupy the event and
mask fields of that record, not a separate alignment interval. The next
SDK export starts immediately at the next record boundary.

`iSndRegisterXA` selects the three XA blocks. Each has a four-byte tag,
128-byte file name, writable sector base at +0x84, stream count and
streams per chunk. `snd_PlayXAStream` uses the base for chunk zero and
indexes subsequent chunks at +0x90. The resulting offset counts consume
the exact intervals to the next mapped symbols. No assembler fill beyond
the declared objects receives credit.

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

Apart from the separately verified SDK signatures, each credited object is one C file under `src/data/`, listed in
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