# ByteMatch tracker setup

Project: [Syphon Filter 2 Decomp Project](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project).
The project was confirmed in ByteMatch's project list on November 30, 2026.
The default US version `SCUS_944.51_MAIN` tracks nonlegacy native code and data.
Its report has `main_code`, aggregate `overlays`, `overlay_code`, and
`overlay_data` categories, plus one category for each supported overlay file:
`overlay_init`, `overlay_menu`, `overlay_movie`, and `overlay_title`. The `movie_sdk` view isolates the PsyQ portion of MOVIE.
The `movie_sdk_asm` subset identifies the hand-written BIOS helper separately.
It also has one partial-scope category for each of 22 distinct mission
`.OVL` files embedded in the retail `.FOG` archives.
The scoped NTSC-U retail files are identical on
Disc 1 and Disc 2.

## Native link scope

Each [MAIN headline](../README.md#bytematch-reports) uses the nonlegacy
native inventory, not a map filter. Its code denominator is the full
tracked code size minus four inherited `OBJ_SCEN` functions (3,000 bytes).
The 32-byte `OBJ_SCEN_05A0` remains eligible. Its data denominator is
all initialized native data. Eligibility depends on identity, never on
link success. The numerator is unchanged from the full link audit.

Select the same release's RETAIL entry for the original denominators:
`legacy_scenery` retains the four matched but unlinked functions and
`level_scripts` retains the interpreted scripts without native credit.
The committed retail snapshots and the US module view are unchanged.

After the usual `--ci` validation, run
`python link/publish_report.py --version <version>` to produce the
primary upload under `local/build/bytematch/<version>/linked/report.json`.
The PAL full report goes to `retail/report.json` beside that directory.
US completion comes from the staged US report. For PAL the
[receipts](../link/pal_links.json) record positive, zero-based, half-open
ranges of linked units in the exact report order. They bind each audit to
the linker sources, regional provenance (including the retail report
hash), linked names and MAIN/overlay totals. Changing the report order
requires fresh receipts.

To refresh all nine receipts, run the [two-disc audits](REGIONAL_VERSIONS.md#pal-joint-links)
and place just their `<version>/audit.json` files under one private
directory. Run `python link/publish_report.py --record <directory>`.
Review the changed names and byte totals before publishing. Regional
uploads require a manual **ByteMatch report** workflow dispatch.

## US link views

The default US report includes 3,127 eligible functions (1,119,220 bytes).
The [full retail report](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project/SCUS_944.51_RETAIL)
includes all 3,131 functions and 26 interpreted scripts (97,332 bytes). These are views
of the same US build. Never add their totals. Before the split, the
default included scripts and showed 128,795 / 226,127 data bytes linked.
The link still supplies 128,795 bytes. Both native views have a
denominator of 128,795 bytes.

CI validates the complete committed report first. `native_report`
checks the independent script manifest and removes exactly those units
and the scripts category for the module map. `publish_report.py` then
removes the four legacy functions for MAIN and recounts each category.

The [module map](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project/SCUS_944.51_MODULES)
groups native units by full `src/` path. SDK inventory rows and units
without a game source path stay separate. Each tile retains its functions
and sums linked bytes, but counts as complete only if every member links.
For example, `src/bnr/scen.c` links 32 of 3,032 code bytes. Filters that
would select only part of a file remain on the detailed map because
ByteMatch assigns categories to whole tiles.

The [US staging tool](../tools/bytematch.py) adds three filters to the
objdiff report. Existing file categories, units, byte totals and PAL
reports retain their original scope. The [combined build](LINKING.md#reproduce-the-audit)
sets each unit's link status after matching. A unit can appear in several
filters and contributes once to the total.

| Category | Membership |
| --- | --- |
| `legacy_scenery` | `OBJ_SCEN_0000`, `OBJ_SCEN_0390`, `OBJ_SCEN_0560` and `OBJ_SCEN_05C0` |
| `us_code_nonlegacy` | All other MAIN and overlay code, including the 32-byte `OBJ_SCEN_05A0` |
| `native_data` | MAIN and overlay data, including the 1,584-byte scenery declaration |

The [TRAIN tests](LINKING.md#train-scenery-in-memory) explain the fixed
four-function scope. Link failures elsewhere stay visible in the first
applicable code or data view. The existing `level_scripts` view covers
the interpreted data. No filter changes matching or linking credit.

## US matching scope

The staged report covers the [verified retail main-code range](RETAIL_CODE_SCOPE.md)
(`0x80010000`-`0x801087DC`, 1,017,820 bytes) minus the non-code ranges of
`config/main_code_exclusions.json`: the [player-animation archive](#main-code-exclusions)
(169,580 bytes), five CAS/XA tables (12,816 bytes), the 48-byte `_patch1Array` data buffer,
the 96-byte runtime-written particle code slot, 20 bytes of display and LOS globals
and 132 bytes of SDK alignment, the 384-byte normalization table and 24 bytes of
SDK signatures. Pinned builds reproduce **834,720 / 834,720 main-code bytes**,
with authored C, original hand-written assembly, and SDK-library matches
identified separately. All **287,500 scoped overlay code bytes**
match across the shared overlays, partial mission scopes and BNR modules.
The [five unowned alignment gaps](overlays/OVERLAY_CODE_SCOPE.md) total 36 bytes;
they are neither code nor matched data. OBJ_RAIN at +0x3D4 owns 2,116 retail bytes. The compiler
must reproduce the whole allocation including the 96-byte runtime transform
buffer at +0x458. Its source declares a named assembly storage object.
The verifier checks its type, extent, zero contents and the branch over it.
Only after full comparison does the report concatenate the two instruction
spans for 2,020 bytes of code credit. The 12 trailing assembler fill bytes
are outside the allocation and receive no credit.

The 22 mission categories contain **35,872 reviewed code bytes**
and **35,872 matched bytes**.
The overlay-data category covers the reviewed initialized `.rdata` and `.data`
of `INIT`, `MENU`, `MOVIE` and `TITLE` (**14,501 bytes**, ranges and evidence in
`config/overlay_data_objects.json`), all rebuilt from C: 2,032 bytes by the typed TITLE/MOVIE
rebuilders and 12,469 bytes by `tools/match_overlay_data.py` from `src/data/overlay/*.c`,
plus **88 source-built mission ID bytes** from the 22 enum-based identity objects.
ARENA1 voice indices and the two Moscow fog meshes contribute another 5,216 source-built bytes.
The ARENA1 MultiPlayerWpnSnd switch adds 80 bytes from the same linked
function ELF. Its complete .rdata section and the function must both match.
Another 320 bytes cover typed mission constants, vectors, strings and path data. Six OBJ_*.BNR modules (PARA, RAIN, SCEN, SNKF, SNOW, VEH)
also carry **1,992 bytes** of initialized data after their code, rebuilt the same way. Each file excludes its BSS suffix.
The INIT camera ID and MENU repeat step each leave six unowned bytes before BSS.
TITLE excludes seven bytes between its final empty string and code.
The first retail TITLE filename pointer places BSS at +0xB7C8, following
four alignment bytes after the last initialized object. See the [overlay code](overlays/OVERLAY_CODE_SCOPE.md) and
[overlay data](overlays/OVERLAY_DATA.md) inventories. The 105 exact SF1-to-SF2 prototype spans and 163
SF2-prototype-to-retail candidates are comparison evidence, not matching C.
They do not count toward ByteMatch progress.

The per-file categories use the same objdiff units as the aggregate views;
they do not add their bytes a second time. Each of the four files also has its own data units in these categories.
See [mission overlay scopes](overlays/MISSION_OVERLAY_SCOPES.md) for each partial
interval and the repeated-file accounting.

## Main data and SDK views

The `main_data` category covers **106,598 / 106,598** initialized bytes:
106,574 rebuilt from `src/data/*.c` plus 24 verified SDK signature bytes
(`main_data_sdk`). Six bytes of verified level-name alignment receive no credit; see
[main data](MAIN_DATA.md). The `main_sdk` category is a view of the main-code units that lie in
the Sony PsyQ library ranges of `config/sdk_ranges.json`; see [SDK libraries](SDK_LIBRARIES.md).
Each embedded global is counted once as data.

## Hand-written assembly (`main_asm`)

Routines that the original wrote in assembly (trapping `add`/`sub`/`addi`, `$at` as a data
register, frames that are not 8-byte aligned, non-ABI register interfaces, raw GTE code) may be
matched as assembly sources under `src/asm/` (one routine per file, with labels, comments and
SYPHON.MAP names). Their ledger rows carry `hand_written_assembly: true` and a per-routine
`hand_written_evidence`, take no compiler or assembler settings, and are assembled with GNU as
(`-march=r3000 -mabi=32 -EL -no-pad-sections`), then linked and verified exactly like C. They
count in `main_code` and also form the `main_asm` view (**36,048 bytes**).
Subtracting this view from `main_code` leaves non-assembly matches, including
the separately identified SDK-library credit; it is not an authored-C-only
total. Anything that looks compiled must be matched in C instead.

## Per-function `.text` alignment fill (all rows)

Every routine is built as its own object, and GNU as zero-fills that object's
`.text` to a 16-byte multiple. Where retail places the next item directly after
the routine, the linked object therefore runs up to 12 bytes past the routine's
end. By the user's decision (2026-12-06), this fill is an artifact of the
per-function build for every row: credit is always the row's own size, the fill
bytes are never credited, and they remain owned by whatever follows in retail.
`tools/match_shared.py` fails any row whose linked `.text` runs past its size
with anything other than such zero fill (non-zero bytes, or 16 bytes or more).
`python tools/text_pad_audit.py` lists the affected rows on demand after a build;
at its introduction (2026-12-06) 1,265 of the 1,777 MAIN rows (13 of them flagged),
74 of 110 \shared_functions\ rows, 258 of 347 overlay rows and 43 of 55 mission rows
had such fill, and none had any other content past its end. Only rows that were once held for this
reason carry the explicit `unowned_alignment_pad` flag described below.

## Unowned alignment padding (flagged rows)

`tools/match_shared.py` builds each routine as its own object. GNU as pads that
object's `.text` with zero bytes to a 16-byte multiple, so when the retail routine
is followed directly by the next item, the linked allocation runs 4, 8 or 12 bytes
past the routine's end. By the user's decision (2026-12-06, the rule also used by
SF1 and SF3), a routine that was held only for this reason is credited when its row
carries an explicit, greppable flag:

```json
"unowned_alignment_pad": {"bytes": 8, "reason": "..."}
```

For a flagged row the build also requires that the linked `.text` is exactly
`size + bytes`, that `bytes` is the zero fill completing the 16-byte multiple, and
that every fill byte is zero; the routine's own bytes must still match retail.
Credit stays at the routine's own size, and the fill bytes remain owned by what
follows. The flag does not relax SDK exclusion, the no-forcing rule, identity or
ownership disputes, or holds recorded for any other reason. If a whole-allocation
exact grouping is found later, it replaces the flag. Rows without the flag are
built and checked as before.

## Forced matches (flagged rows)

By the owner's decision of 2026-12-13, a routine that matches only with a
last-resort construct (an extra register hint, an empty asm barrier, a shaping
or dummy local, `volatile`, a duplicate extern or alias, hand-computed offset
arithmetic, or a dummy call argument) may be credited when its row carries

```json
"forced_match": ["register hint", "..."]
```

and its source has a `/* FORCED: ... */` comment. The bytes stay in their
normal categories; `python tools/forced_matches.py` sums the flagged rows so
progress reports state clean C and forced C separately. Inline asm that emits
real instructions, data blobs, and anything that breaks whole-allocation
exactness, library containment or a hold remain excluded. Rows credited before
this decision are not relabelled.

## Main-code exclusions

`config/main_code_exclusions.json` lists ranges inside the main-code range that are not
code (user decision 2026-12-03: embedded archives that are not code leave the code and
data denominators). `tools/bytematch.py` checks each range's size and SHA-256 against
the retail executable and emits no code unit for it. Only `ParticleUpdateGlass`
spans a reviewed storage object: the linked 192-byte allocation includes an
80-byte body, 96-byte `STT_OBJECT` slot and 16-byte return path. The jump at
`0x8007603C` reaches `0x800760A4` after a nop delay slot. The verifier checks
the complete ELF and retail allocation before projecting the two code spans
as one 96-byte assembly unit. The direct-call inventory is retained independently: its
`0x80076044` target refers to the runtime-populated particle slot, not to
authored retail-zero instructions.

| Range | Bytes | SHA-256 | Content |
| --- | ---: | --- | --- |
| `0x8001122C`-`0x8001125C` | 48 | `17b0761f...10dcbcd1` | `_patch1Array`: zero data buffer addressed and indexed-written by `_Patch1` |
| `0x8001D170`-`0x8001D17C` | 12 | `a87766fd...dbf728f1` | Initialized display globals reported as MAIN data |
| `0x80076044`-`0x800760A4` | 96 | `2ea9ab91...ac6452d4` | Zero slot populated at runtime from the existing 24-word particle/GTE template; its separate 16-byte epilogue remains code |
| `0x80099780`-`0x80099788` | 8 | `af5570f5...e0e83dfc` | Writable `gTestHit` and `gTestRay` reported as MAIN data |
| `0x800C33F0`-`0x800ECA5C` | 169,580 | `bdfb33e0...20420c50` | Player-animation HOG only |
| `0x800ECA5C`-`0x800EFC6C` | 12,816 | Five individual hashes in the manifest | [CAS and XA tables](MAIN_DATA.md) reported once as MAIN data |

Evidence: the function before the header ends with `jr ra` + delay slot at `0x800C33E8`;
the first PsyQ routine (`Gssub_make_matrix`) starts at `0x800EFC6C` after the tables.
An additional 15 [SDK alignment intervals](SDK_LIBRARIES.md#retail-alignment)
total 132 bytes. Each range and hash is pinned separately in the exclusions
manifest. The 384-byte `_nrm_dat` and three 8-byte SDK prefixes are
individually verified data, not instructions. Main-code denominator:
**1,017,820 -> 835,424 -> 835,280 -> 835,268 -> 835,128 -> 834,720 bytes**.

The other embedded HOG archives in the executable (`AMGA.TIM` ... at `0x8016A408`,
`90SIDE.TIM` ... at `0x80190418`, `BEEPSX.VB` ... at `0x801B92A8`, `LOAD.TIM` ... at
`0x801D3B10`) all lie in `0x8016A408`-`0x801EC800`, which `config/main_data_scope.json`
already excludes from the data denominator (`embedded_hogs`); a scan of the whole
executable finds no other HOG header.

**Player archive boundary:** On both US discs, the 166 names end with `WKRHL2.UPR` and
the terminal offset at +0x2AC is 0x28CB8. Adding it to the data base
(+0x9B4) puts the archive end at `0x800ECA5C`, exactly where `CASInitOnceOnly`
binds `casActions`. Its 149 records of 48 bytes have distinct IDs 0–148
and end at `gXAScenes1` (`0x800EE64C`). `gXAScenes2`, `gXATrash` and
`casAnimations` follow at `0x800EE740`, `0x800EE860` and `0x800EE92C`.
Round 192 separates those five initialized objects from the archive without
changing the code denominator. This treatment does not extend to other
tables without their own scope and ownership evidence.

## Repository wiring

`config/bytematch.json` records the project, version, retail executable hash,
and main-code scope. The overlay scope files pin whole-file and region hashes.
`tools/build_progress.py` recompiles every recovered routine against the local
retail files and builds category-tagged objdiff units. `tools/bytematch.py`
validates report categories, byte totals, unit partitions, source paths, and
staged provenance. On pushes,
`.github/workflows/bytematch.yml` rebuilds the C against tracked retail
fingerprints, validates the staged report and uploads `SCUS_944.51_MAIN_report`
and `SCUS_944.51_RETAIL_report`. Each contains only `report.json`.
No game binary, map, compiler download, or upload token is committed.

ByteMatch's [getting-started guide](https://bytematch.dev/docs/getting-started)
specifies the `<VERSION>_report` artifact pattern and successful default-branch
push requirement. The badge in `README.md` uses `matched_code_percent`.
The project page may lack measures until the first report is ingested.

## Updating progress after a new exact match

With the supplied retail executable kept under ignored `analysis/` or `local/`:

```sh
python tools/build_progress.py --target-exe analysis/disc1/extracted/SCUS_944.51
python link/combined.py ALL --partial --check-status --stage-report
python link/completion.py
python tools/bytematch.py --ci
```

The [combined link](LINKING.md) sets objdiff `metadata.complete` and
`complete_units`, `complete_code` and `complete_data` with percentages
from whole units in verified fixed-address sections on both US discs.
The relocatable output, BSS, unlinked matches and partial units do not
qualify. CI checks consistency against the committed unit flags; it
does not have the private discs to repeat the link.

Commit the regenerated `config/progress/SCUS_944.51_MAIN/report.json` and
`provenance.json` with the new matching C and function manifest. CI verifies
and uploads the report. ByteMatch reads successful default-branch push
artifacts; ingestion may take a few minutes. The function total is a
**candidate-entry estimate** from 1,887 distinct in-range retail `jal`
destinations, plus known exact functions and gap prefixes. It is not a proven
complete retail function inventory; indirect-only functions and precise
boundaries remain to be resolved. Overlay target-only regions are each one
provisional function entry until their actual functions are identified. Code
byte percentages are the reliable progress measures at this stage.

### Fast local rebuilds (opt-in)

Set `SF_MATCH_JOBS=3` to rebuild each manifest with three parallel compiles, and
`SF_MATCH_CACHE=1` to reuse compiled objects from `local/build/compile_cache/` when the
preprocessed source, compiler, compiler-extra flags, assembler flags, linker symbols, address and the matcher
tool bytes are unchanged. Both are forwarded into WSL automatically. On a
cache hit the already linked whole ELF is reused, not compiled or linked again;
its function bytes are still extracted and compared with the retail bytes.
This is cached verification, not a cold rebuild. CI leaves both switches unset.

Per-row `compiler_extra_flags` reach the compiler and participate in the cache
key. The sound-tick handler uses its preserved `gcc-2.8.1-psx` recipe with
`-fno-schedule-insns2`; changing those flags cannot reuse another recipe's
compiled ELF. Forwarding and cache invalidation have focused mocked tests.

The scope and progress JSON files are pinned to LF by `.gitattributes`.
Provenance hashes their exact bytes; Windows checkout newline conversion must
not change them. This preserves the hash checks rather than normalizing or
loosening verification.

The report's `matched_code` must come from exact linked C bytes against the
retail target. A prototype map name, a raw byte scan, a behavior test, or a
fuzzy objdiff score is insufficient. The tracker will use the full scoped
code-byte denominator, including unrecovered ranges.

For short GP-relative setters, matching encoded offsets across builds
does not identify the same data owner. Establish the mapped owner and
independent caller/consumer or complete neighboring-function context
before assigning a semantic name. Round 71's callback/model correction
is documented in [the core batch](research/SF2_CORE.md).

## Library code audit

`tools/audit_library.py` keeps PsyQ library code out of game credit in every scope: MAIN
(`config/sf2_functions.json`, `config/shared_functions.json`), the four `BIN/*.OVL` overlays and
the mission/BNR modules. Locally (PsyQ 4.4 LIB files in `SF_PSYQ_LIB`,
[three 4.5 libraries](SDK_LIBRARIES.md#retail-alignment) in `SF_PSYQ45_LIB` for full reports, retail inputs under
`analysis/`) it places every whole library module `.text` of 64 bytes or more byte-level in each
target, relocation-aware (relocated words keep only their instruction bits), and fails a credited
row that overlaps a placement, equals the start of a same-named library routine, or (32 bytes or
more) equals a whole library routine of another name whose calls all reach their SDK-scope callees.
MAIN rows inside the PsyQ ranges of `config/sdk_ranges.json` are the separate `main_sdk` view and
are exempt. The placements found are recorded, as module names and offsets only, in
`config/library_placements.json`; `tests/reports/test_audit_library.py` checks every credited row against
that record and the SDK scope in CI. At its introduction (2026-12-06) it checked 2,341 rows and
found 15 library routines credited as game code (532 bytes), which were de-credited: 14 `MOVIE.OVL`
LIBMCRD routines and MAIN `GetSp` (LIBAPI); see [the SF2 core log](research/SF2_CORE.md).

## Link-time constants in overlay rows

Overlay and mission rows may name a link-time constant in `absolute_symbols` only with
per-symbol `absolute_symbol_evidence` (16 characters or more), and only as a non-zero,
word-aligned value below `0x00200000` (a size or offset, never a RAM or code address);
`tools/match_shared.py` also requires the constant to be materialised only (`la`/`li`/`lui`/
`addiu`/`ori`), never used as memory.
