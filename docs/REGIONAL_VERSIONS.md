# Regional SF2 builds

> **Regional CI paused (2026-12-13).** By the owner's decision the nine regional jobs in
> `.github/workflows/bytematch.yml` run only on manual dispatch (`workflow_dispatch`) while
> local work continues. The publication runs leave that setting in place.

Each regional release has its own ByteMatch version under `regional/`, outside
the [US report](BYTEMATCH.md)'s source digest. Regional builds share the US C
and assembly under `src/` and use `regional/src/` for regional differences.
A routine counts only when the pinned toolchain reproduces its retail bytes
at that build's address using that build's symbols. Masked comparisons help
locate candidates and earn no credit by themselves.

## French, German, Italian and Spanish PAL

All seven releases match 100% of the tracked code, initialized data and
level scripts. Each report has 80 categories. The checks cover both discs
and count a repeated placement once. Full linking is tracked separately.

| Release | Code bytes | Data bytes | Script bytes included in data | Functions |
| --- | ---: | ---: | ---: | ---: |
| [French v1.0](../regional/progress/SCES_022.86_MAIN/report.json) | 1,122,048 | 226,178 | 97,436 | 3,133 |
| [French v1.1](../regional/progress/SCES_022.86_REV1_MAIN/report.json) | 1,122,124 | 226,178 | 97,436 | 3,134 |
| [German](../regional/progress/SCES_022.87_MAIN/report.json) | 1,121,708 | 226,322 | 97,584 | 3,133 |
| [Italian v1.0](../regional/progress/SCES_022.88_MAIN/report.json) | 1,122,048 | 226,318 | 97,576 | 3,133 |
| [Italian v1.1](../regional/progress/SCES_022.88_REV1_MAIN/report.json) | 1,122,124 | 226,318 | 97,576 | 3,134 |
| [Spanish v1.0](../regional/progress/SCES_022.89_MAIN/report.json) | 1,122,048 | 225,906 | 97,164 | 3,133 |
| [Spanish v1.1](../regional/progress/SCES_022.89_REV1_MAIN/report.json) | 1,122,124 | 225,906 | 97,164 | 3,134 |

The English PAL source provides the starting point. The [interface definitions](../regional/localized.py)
set each language's label capacities, offsets and instruction IDs.
The [text routines](../regional/src/pal_text.c) use a single eight-pixel font
and accented glyphs. The [MAIN layout](../regional/localized_main.py)
uses the compiler's two switch tables for glyph and button selection.
All 40 compiler tables are checked against the data build.

The German [NPC routine](../regional/src/pal_german.c) omits a shadow
color effect. The US routine `sf_shadow_set_color` stays in the German
manifest's `not_verified` list for comparison. It has no German code slot.
`ShadowCalculateProjectionMatrixTranslation` ends at `0x800AF6C4`,
where `ShadowRequestDraw` starts. The associated four-byte table is
also absent. German MAIN has 106,494 initialized bytes. The other six
releases have 106,498 each.

All seven builds include 22,244 overlay data bytes. The TITLE save IDs
and XA stream tables follow the selected language. Each language uses
23 localized scripts and three unchanged arena scripts. The [script ledger](../regional/localized_scripts.json)
binds all 26 scripts to each build. The verifier reassembles them and
checks all 43 placements. Revisions within each language share script
bytes even when MENU and MAIN differ.

## English PAL code matching

The first English pass kept all 1,047 previously verified game routines in
each revision and added 1,503 more. Each report gained 709,956 code bytes
from a baseline of 386,788. Both discs of each revision have identical
executable, INIT, MENU, MOVIE and TITLE contents.

Both English revisions now match 100% of their tracked code and data.
The reports include original assembly and verified PsyQ library routines.
Both reports include MAIN data, all reviewed overlays and level scripts.
These totals measure byte matches for individual units. Full linking is
tracked separately.

| English release | Matched code bytes | Matched data bytes | Matched functions including SDK and missions |
| --- | ---: | ---: | ---: |
| [v1.0](../regional/progress/SCES_022.85_MAIN/report.json) | 1,122,612 / 1,122,612 | 226,214 / 226,214 | 3,133 / 3,133 |
| [v1.1](../regional/progress/SCES_022.85_REV1_MAIN/report.json) | 1,122,688 / 1,122,688 | 226,214 / 226,214 | 3,134 / 3,134 |

| First pass additions | v1.0 | v1.1 |
| --- | ---: | ---: |
| Identical US and PAL bytes | 77 | 77 |
| Shared US source linked with PAL symbols | 1,392 | 1,391 |
| US assembly with literal addresses converted to relocations | 23 | 23 |
| English PAL C variants | 11 | 12 |

The [assembly bindings](../regional/english.py) also reproduce the original
US bytes when linked with US addresses. The [English C variants](../regional/src/pal_english.c)
cover video setup and display geometry, menu animation, map markers and a
GP-relative stream flag. In v1.1 a 64-byte local label buffer reproduces the
larger stack frame in `iInterfaceDoScope`. The declaration is inferred.

### Final English pass

All 2,550 existing game entries remain unchanged. The [final C variants](../regional/src/pal_english_game.c)
cover `EGSDeviceGraphicsInit`, `EGSDisplaySort`, `MainLoop`, `iSubtitle`,
`iDrawInstructions`, `menu_04AC4` and `iSetupTally`. The original assembly
for `ParticleUpdateGlass` relocates four GP offsets. The linker verifies all
192 bytes including the storage symbol before the report joins the 80-byte
body and 16-byte return path. This completes the 2,558 US game entries.

The [PAL helpers](../regional/src/pal_timing.c) pace the display using
counter 1 and, in v1.1 only, select the disc if it is unknown. Their names
are descriptive. The additional MOVIE owners are nine SDK C functions, one
assembly routine and 48 PsyQ exports. MAIN now verifies 227 SDK allocations,
including the private CDREAD and PADIF code. The PADIF reference to
`setRC2wait` identifies the two WAITRC2 exports previously labeled MCXMAIN.
Their addresses, sizes and bytes are unchanged.

The earlier 97.63% reports counted 1,123,348 and 1,123,420 bytes as code.
New code matches added 25,868 and 25,944 bytes respectively. The US
[exclusion evidence](../config/main_code_exclusions.json) also applies to
704 bytes in each English MAIN. These comprise 548 bytes of storage and
tables, 132 alignment bytes and 24 SDK signature bytes. MOVIE has 28 bytes
of zero alignment after returns. MENU v1.0 has four more. The scope files
pin these ranges separately. None earns code credit.

The [MOVIE data check](../regional/english_data.py) compiles the full US
4,076-byte object at PAL offset `0x45D0` and verifies every symbol. Its
first eight bytes match the separately owned frame limits. Only the
remaining 4,068 bytes enter the report as new data. The carryover ledger
below is separate from these report totals.

With the local retail inputs, matching toolchain and `SF_PSYQ_LIB` set to the
PsyQ 4.4 library directory, run the following from the repository root.
Place both BINs per revision in `local/build/pal-overlay-images/` or point
`regional/verify.py --retail --images` at the directory containing them.
`--remaining` tries only US routines absent from the verified set and retains
existing matches. Omit the derive command to check the published set alone.

```sh
for build in pal-e-1.0 pal-e-1.1; do
    python3 regional/regional.py sdk --build "$build" --verify-existing
    python3 regional/regional.py derive --build "$build" --remaining
    python3 regional/verify.py --retail --build "$build"
    python3 regional/regional.py report --build "$build"
done
python3 regional/regional.py --ci --build pal-e-1.0 --build pal-e-1.1
```

## PAL joint links

All nine PAL releases link every tracked native data allocation and all
but four inherited `OBJ_SCEN` functions (3,000 bytes per release). The
[English linker](../link/english_pal.py) and [localized entry point](../link/localized_pal.py)
check each release against its own disc pair. The audits run locally.
Manual regional CI publishes their [verified link results](BYTEMATCH.md#native-link-scope)
without requiring disc images. Use the matching compiler setup,
PsyQ 4.4 libraries, the three PsyQ 4.5 libraries for SDK tags (`LIBC.LIB`,
`LIBGTE.LIB`, `LIBAPI.LIB` under `local/inputs/psyq45/LIB` or
`SF_PSYQ45_LIB`) and both original BIN images per revision as above.
Use Clang and LLD 18.1.6 or set `SF_LINK_ZIG` as in the
[US link instructions](LINKING.md#reproduce-the-audit).

```sh
python3 link/english_pal.py --build pal-e-1.0
python3 link/english_pal.py --build pal-e-1.1
python3 link/localized_pal.py --build pal-g
for lang in f i s; do
    for rev in 1.0 1.1; do
        python3 link/localized_pal.py --build "pal-$lang-$rev"
    done
done
```

Omit `--build` to run both English releases or all seven localized releases.
`--images` selects another directory for the BINs. Each run reads both
discs, checks every module copy and writes private ELFs, maps and
`audit.json` under `local/build/english-link/<version>/` or
`local/build/localized-link/<version>/`. This is not a whole-disc check:
it does not verify the truncated `MOVIE2.HOG` on Spanish v1.0 disc 2.
In addition to the bank-local links,
`shared/closed.elf` links MAIN, INIT, MENU, MOVIE, TITLE and 22 mission
banks together. Overlays keep their execution addresses but have separate
physical load ranges. The linker checks each load segment, the startup
calls and all 43 INIT callback slots against the selected banks. A module
that uses a different global pointer (GP) cannot import GP-relative resident
code directly. The linker replays ten modules with their own GP while
keeping resident code fixed. It checks the `OBJ_EFX` callback separately
in LABS1 and SLUMS2 and counts the function once.

Only complete allocations in verified ELFs count. The linker packs
adjacent inputs, checks each output address and byte, and leaves callers
out when a definition is missing or ambiguous. A repeated disc placement,
a support object in another bank, uninitialized storage and assembler
padding add no credit. Scripts and the four inherited scenery functions
remain outside the linked totals.

| Two-disc subset | Functions | MAIN code bytes | Overlay code bytes | Native data bytes |
| --- | ---: | ---: | ---: | ---: |
| English v1.0 | 3,129 / 3,133 | 834,916 / 834,916 | 284,696 / 287,696 | 128,850 / 128,850 |
| English v1.1 | 3,130 / 3,134 | 834,916 / 834,916 | 284,772 / 287,772 | 128,850 / 128,850 |
| French, Italian, Spanish v1.0 (each) | 3,129 / 3,133 | 834,352 / 834,352 | 284,696 / 287,696 | 128,742 / 128,742 |
| French, Italian, Spanish v1.1 (each) | 3,130 / 3,134 | 834,352 / 834,352 | 284,772 / 287,772 | 128,742 / 128,742 |
| German | 3,129 / 3,133 | 833,936 / 833,936 | 284,772 / 287,772 | 128,738 / 128,738 |

The extra 76 bytes in v1.1 are `palSelectDisc` in MENU. German includes
that function but omits `sf_shadow_set_color` in MAIN. The two English
releases have 266 native allocations each and the seven localized releases
have 267 each. All include 22,244 overlay data bytes.

### English PAL joint links

Both English revisions verify 106,606 MAIN data bytes. Only the SCEN and
SNKF data objects (1,664 bytes) rely on single-object links. All linked
functions belong to multi-object ELFs. Three eight-byte SDK tags come
from the verified libraries, not C. Three terminal switch elements
complete the 1,104-byte MENU read-only allocation.
`DrawSync` and `CdControl` link with their interrupt callbacks and the
complete GPU and CD driver tables. Independently compiled fragments of
blocked data objects can supply dependencies, but only complete tracked
allocations count. MAIN links all 2,356 functions, including 227 SDK
functions and the `SysPostMessage` cycle. MOVIE links all 48 SDK functions,
including its own `MemCardCallback` rather than MAIN's. The VLC routines
link to their compiled table and saved registers. `MoviePlayNextFrame`
now links to `SysStopMovie` in MAIN. The linker checks
all 192 bytes of `ParticleUpdateGlass` but counts only 96 as code. The two
TITLE border tables use the English `iTitleStart` clear size (`0x510`
instead of `0x570`). TITLE starts `0x97fc` bytes after the cache base;
the transfer size rounds up to `0x9800`. Archive boundaries provide
loader symbols but no data credit. Nine mission overlays and `OBJ_RAIN`
use compiled storage checked against the local instructions and relocations.
The shared link also checks 20 BNR calls into INIT. The ten `OBJ_INTR`
placements are single-player, so the guarded ARENA1 call is dormant.

## English PAL MAIN data and scripts

The [English data verifier](../regional/english_main.py) builds each
revision separately. The [PAL hashes](../regional/english_main.json) cover
changed objects. Unchanged objects keep the hashes in the US manifests.
The retail pass compares both discs and generates objdiff units. The
disc-free pass rebuilds against the same hashes. A change to the layout,
source or hashes invalidates the receipt for that build.

| Data category | Units | Matched bytes per English revision |
| --- | ---: | ---: |
| MAIN initialized data including embedded tables | 183 | 106,582 |
| MAIN SDK signatures | 3 | 24 |
| Level scripts | 26 | 97,364 |
| Overlay data | 80 | 22,244 |
| Total | 292 | 226,214 |

### MAIN

The initialized range starts at `0x801088A0`. The first writable object
starts at `0x8010C2A8`, GP is `0x8011ED28` and startup clears BSS from
`0x8011F558`. The verifier excludes six alignment bytes after level-name
strings and checks that embedded data fits the MAIN code exclusions.
The linked C objects agree with 41 compiler-generated read-only blocks.
The last 56 bytes of the 80-byte MainLoop block supply its switch table.
Separate objects already cover its first 24 bytes.

The English layout moves eight counter words from after `_ramsize` to
`0x8011CFFC`, before the video mode word. Two additional GP words at
`0x8011EEE0` and `0x8011EF3C` shift references to the matrix pointer
and the default player name. The PAL C variants also adjust display
dimensions and the program lengths. Runtime references use the corresponding
storage and overlay addresses. SDK signatures are verified separately from C.

### Level scripts

The verifier assembles 26 distinct scripts and checks their logical lengths
and bytes at all 43 placements on each disc pair. Sector slack and duplicate
copies receive no credit. The [English script sources](../regional/scripts/english)
replace only the containers that differ from US.

| Script | Revisions | Source changes |
| --- | --- | --- |
| AIRBASEX | Both | HANGAR moves teleport and checkpoint commands from event 34 to event 5. |
| CHINBOSS | Both | PORKCHOP_EXPRESS waits for climbing to end. LEVEL adds an invulnerability command. The container grows by 32 bytes. |
| TRAIN | v1.1 | Changes XA references and an event filter. |
| TRAIN2 | v1.1 | Changes an XA reference. |

The other 24 scripts in v1.0 and 22 in v1.1 use the US sources unchanged.
This comparison verifies script bytes without testing gameplay.

## English PAL overlay coverage

Each English report has 80 ByteMatch categories. The MAIN and combined
overlay headings name the selected revision. The 64 file categories cover
four standalone overlays, 22 missions and 38 BNR modules. They use the US
file labels with counts calculated from that revision's own units. A unit
can appear under several headings and counts once toward the report total.
All nine PAL builds use the same category structure. The live site shows
the last uploaded report for each version.

| Logical overlay bytes | v1.0 | v1.1 |
| --- | ---: | ---: |
| Matched code | 287,696 | 287,772 |
| Matched data | 22,244 | 22,244 |
| Verified zero fill outside code | 27,044 | 27,044 |
| Alignment inside code ranges | 32 | 28 |
| Unclassified | 0 | 0 |
| Total | 337,016 | 337,088 |

The [English overlay verifier](../regional/english_overlays.py) adds 8,400
standalone bytes and 1,992 BNR bytes to the previous 11,852 data bytes.
It builds 14 C objects per revision, checks their linked bytes against
[retail hashes](../regional/english_overlays.json) and compares the switch
tables with the code builds. MENU v1.1 includes a pointer to `palSelectDisc`
where v1.0 has a zero word.

The retail check verifies both discs, including repeated placements. It
checks that every remaining range in each logical file matches the recorded
boundaries and contains only zeros. This includes runtime storage such as
the OBJ_RAIN buffer. Zero fill and alignment earn no match credit. Physical
sector slack and duplicate copies are excluded from the logical totals.

## Unchanged US data in PAL retail

The [carryover ledger](../regional/data_carryover.json) lists the exact US
source units that can be reused byte for byte. Each row below describes one
release, even where several share the same totals. All **93,046 bytes** in
the last row are common to every build.

| PAL retail | MAIN | Overlay and BNR | Level scripts | Total bytes | Share of tracked US data |
| --- | ---: | ---: | ---: | ---: | ---: |
| English v1.0 | 83,094 | 6,784 | 85,444 | 175,322 | 77.53% |
| English v1.1 | 83,094 | 6,784 | 83,804 | 173,682 | 76.81% |
| French, German, Italian and Spanish, each revision | 81,986 | 6,784 | 4,276 | 93,046 | 41.15% |

The denominator is the US report's 226,127 tracked data bytes. MAIN covers
106,574 C bytes plus 24 SDK signature bytes. Overlays cover 22,117 C bytes
plus an 80-byte ARENA1 switch table. Scripts cover 97,332 bytes. The
signatures and switch table stay outside the numerator. These are lower
bounds for reuse. The regional ByteMatch reports have their own scopes and
already include some of these objects. Do not add the totals together.

* MAIN shares 123 complete section units across all builds, including
  animation sequences, camera tables and the sine/cosine lookup table.
  English shares six more. The other languages leave a 32-byte zero run
  at US `0x8010AC10` unresolved because its neighboring offsets disagree.
* Each release shares 52 overlay units. These include 4,160 MOVIE data
  bytes, 12 overlay ID bytes, 100 TITLE bytes, 520 mission bytes and
  1,992 BNR bytes. MOVIE's 4,076-byte US tail includes the eight frame
  limit bytes already verified by the regional standalone check.
* The existing assembler reproduces 24 of 26 distinct US script containers
  in English v1.0. AIRBASEX and CHINBOSS differ. English v1.1 also differs
  in TRAIN and TRAIN2. All other languages share ARENA01, ARENA03 and
  ARENA14. The audit checks all 43 placements and counts each container once.

### Reproducing the data comparison

Use Linux or WSL with the pinned matching tools. Supply one retail BIN per
folder under `local/images/`. US uses `disc1` and `disc3`. PAL folder names
follow the input directories in [versions.json](../regional/versions.json)
with both `-d1` and `-d2` for each set, including German EDC and No EDC.
Pass `--root` to point to a separate checkout containing `local/images/`.

```sh
python3 regional/data_carryover.py
python3 -m unittest discover -s tests -p 'test_regional*.py'
```

The default command verifies the ledger. Use `--write` to regenerate it.
It checks both executable copies and the standalone and embedded module
hashes. It reads each disc's own FOG directory and compares the assembled
scripts through their final word, excluding sector fill.

MAIN sections are bounded by the reviewed code end, HMD lighting table,
startup GP and BSS clear. Unique whole objects of at least 16 bytes anchor
the layout. Short or repeated units need matching shifts on both sides.
Embedded globals require unique surrounding context. The animation
directory's last offset locates the subsequent CAS and XA data.
Overlay positions use the build's existing load bases and reviewed offsets.
BNR addresses are module-relative. C owners are compiled once and linked
at each distinct placement. Only complete, unpadded sections identical to
both the US and PAL inputs enter the ledger. A moved pointer, partial match
or ambiguous placement gets no credit. The tool leaves source code, CI and
published reports unchanged.

## Supplied releases and identity

| Release (archive) | Tracked as | Notes |
| --- | --- | --- |
| NTSC-U retail (SCUS-94451/94492) | `SCUS_944.51_MAIN` | existing US version |
| NTSC-U Greatest Hits (SCUS-94451) | alias of `SCUS_944.51_MAIN` | executable, 4 overlays and every file of both disc inventories byte-identical to US retail |
| PAL English v1.0 (SCES-02285/12285) | `SCES_022.85_MAIN` | |
| PAL English v1.1 | `SCES_022.85_REV1_MAIN` | see v1.1 below |
| PAL French v1.0 (SCES-02286/12286) | `SCES_022.86_MAIN` | |
| PAL French v1.1 | `SCES_022.86_REV1_MAIN` | |
| PAL German (SCES-02287/12287), EDC and No EDC dumps | `SCES_022.87_MAIN` | the two dumps differ only in sector EDC; every extracted file is identical |
| PAL Italian v1.0 (SCES-02288/12288) | `SCES_022.88_MAIN` | |
| PAL Italian v1.1 | `SCES_022.88_REV1_MAIN` | |
| PAL Spanish v1.0, *Conspiracion Mortal* (SCES-02289/12289) | `SCES_022.89_MAIN` | disc-2 image of this dump is truncated (MOVIE2.HOG short); its executable and overlays still equal disc 1 |
| PAL Spanish v1.1 | `SCES_022.89_REV1_MAIN` | |

In every release the disc-1 and disc-2 executables (`SCES_0228x` / `SCES_1228x`)
are byte-identical, so one version per release covers both discs.
Identity aliases are recorded in `regional/versions.json` and get no report of
their own.

**v1.0 vs v1.1** (E/F/I/S): `MENU.OVL` v1.1 inserts 76 bytes of code at file
offset `0x34D4` (later code and data pointers move by 0x48), and the main
executable changes one `jal` in `MainLoop` to call the moved MENU routine.
PAL English v1.1 additionally grows one interface routine's stack frame
(`0x80060F8C`, 0x38 to 0x68 bytes) and three data words. INIT, MOVIE and TITLE
are unchanged between v1.0 and v1.1. `MOVIE.OVL` is identical in PAL F/I/S.

## Overlay scope and inventory

Round 148 relinked INIT, MENU, TITLE and MOVIE at each build's own
addresses. The English releases gain 89,576 matched bytes each, reaching
355,492. All other releases gain 86,580 each, reaching 352,104 in Spanish
and 351,988 in French, German and Italian. Matched function counts rise
by 196 and 193 respectively. Replacing coarse unknown ranges with full
allocations also changes the total function count by 147 and 145.
No code or data denominator changes.

The standalone verifier compares the full function symbol and its linked
text, including the size and contents of any alignment fill. Among the
new routines 1,144 assembler fill bytes in English and 1,132 elsewhere
are outside the allocations. They contribute no matches. The 744-byte
iMenuSetMenu remains held because the literal at +0x64 differs.
All 217 existing SDK entries per release were independently relinked.

Round 150 adds another 22 functions and 11,660 matched code bytes in
each release. The totals are 367,152 in English, 363,764 in Spanish and
363,648 in French, German and Italian. The linker checks all 13 associated
read-only tables against the retail prefixes, including jump destinations,
separator words and the five TIM name pointers. The 840 table bytes and
132 bytes of assembler alignment per build receive no credit.

Round 152 adds 27 MENU functions and 12,588 code bytes to each PAL build.
The language header selects the sprite list sizes and text layout for
26 shared variants. The verifier binds the language to the executable,
and records the header digest in provenance. This resolves iMenuSetMenu's
literal at +0x64. The unchanged iChangeVertCentering stub also requires
a unique callback pointer and matching neighbors. Neither the 32-byte
menu_0852C table nor 164 bytes of assembler fill count toward progress.

Round 154 adds 11 TITLE functions in English (+7,048 code bytes) and
13 elsewhere (+8,044). English already matched AnimateMemCardScreen and
AnimateLevel using their US bodies. The other locales use different line
offsets. The two player setup routines calculate a 50-byte stride for
the handicap strings. Their linked addresses also corroborate the
existing TITLE data bindings. iSetupTally remains uncredited.

The [overlay inventory](../regional/overlay_inventory.json) tracks both discs
of each of the nine registered PAL releases, with US retail as the baseline.
Every PAL standalone OVL differs from the US counterpart, including within
the existing reviewed code interval. Identical retail copies share a SHA-256
record:

| Standalone OVL | Distinct PAL files | Revision differences |
| --- | ---: | --- |
| `INIT.OVL` | 5 | None within a language |
| `MENU.OVL` | 9 | Different in all four v1.0/v1.1 pairs |
| `MOVIE.OVL` | 3 | None; French, Italian and Spanish share one copy |
| `TITLE.OVL` | 5 | None within a language |

All four standalone files are identical between discs within a release.
The independently bounded 4,160-byte `MOVIE.OVL` initialized-data interval
is identical in US and all nine PAL releases even though their code hashes
differ. The first 64 initialized-data bytes of `TITLE.OVL` (the existing
code-end anchor) differ from US in pointer words only. The shared inventory
leaves bytes outside the reviewed intervals unclassified. The PAL checks
above account for the remaining ranges in all nine releases.

The mission inventory follows each disc's ISO9660 FOG directory, records every
nonempty `.OVL` allocation, and inventories the overlay and `.BNR` blocks
inside each `DLF.RFF`. Disc references point to deduplicated layouts, FOG
member lists and payloads. A FOG allocation is not the same as a logical
overlay: a matching standalone or DLF copy establishes the logical prefix;
only uniform zero or `0xCD` slack within its final sector is verified padding.

Each release has 43 FOGs across both discs. Compared with US, each PAL release
changes 37 of 43 embedded mission OVL placements and 217 of 219 BNR placements.
Across PAL there are 58 unique logical mission OVL payloads and 112 unique
BNR blocks. The complete mission and BNR inventories group as English,
German, and French/Italian/Spanish; they are unchanged within each language's
v1.0/v1.1 pair. The embedded standalone MENU copies do change with the revision.

The `reviewed_ranges` field is limited to already bounded US slices with
byte-identical contents or code differences confined to direct MIPS jump/call
targets or the address fields masked by `regional/mips_align.py`. Masked equality
locates the code window; it does not prove the changed values are relocations,
nor grant source credit. Missing range evidence means the payload remains
unclassified, not that it contains no code. For example, disc 2 `SLUMS.OVL`
has a different whole-file hash in all PAL builds but identical reviewed code,
mission ID and verified sector padding. The remaining difference is unclassified.
The following inventory history describes target-only additions before
round 145. The compiler verification below supersedes that credit status.

COLO's reviewed code covers `[0x38,0xFA0)` in five independently
fingerprinted ranges. The trigger callback, two object dispatchers and
smoke helper each have a unique structurally matching window at the same
offset in all three distinct PAL COLO payloads. These are target-only;
neither the trailing bytes nor any other unclassified ranges earn credit.

TRAIN adds 18 individually fingerprinted windows covering `[0x528,0x1BB0)`. All three distinct PAL payloads have a unique
structural match for each at the same offset. The additional 5,768 bytes
per PAL build are target-only.

The seven ARENA1 and four DISCO windows added in round 137 each
have one structural match at the same offset in all three distinct
PAL payloads per overlay. They add 4,192 target-only bytes per build.

Round 138 adds five HWAY windows at the same offsets across all
three distinct PAL payloads, adding 1,856 target-only bytes per build.

Round 139 adds the last two ARENA1 windows (2,100 target-only bytes
per build). All 20 copies per build have the same payload.

Round 140 adds 3,600 target-only bytes per build. The HWAY update
and SLUMS door dispatcher each have a unique match at the US offset
in all PAL payloads after masking address fields.

Reproduce the inventory from the same authorized retail BIN images (keeping
their archive member names) and pinned standalone files (`--write` regenerates
the JSON instead):

```sh
python regional/overlay_inventory.py --verify --images local/build/pal-overlay-images
```

Keep disc images and extracted data local and ignored. Neither inventory hashes
nor their range comparisons add or alter any regional ByteMatch credit.

## Matched regional missions and BNR code

Each PAL build now has 289 exact routines covering 35,872 mission OVL
bytes and 94,280 BNR bytes. Across all builds, 5,704 mission data bytes and
2,080 standalone data bytes match C. The English revisions also match the
4,068-byte MOVIE tail and 10,392 additional bytes described above.
The mission ledger in `regional/mission_matches.json` pins
the US source body and manifest row, regional module hashes, link symbols
and allocation hashes. Three sets of bindings cover the nine builds.
Every build is relinked separately. Each reviewed code byte must have
one owner, even when a payload occurs more than once.

The retail run reads all 18 disc inputs, verifies complete module copies
and compares each linked allocation against its own regional bytes.
ARENA1 also requires its linked switch table, with all 20 targets inside
the owning routine. OBJ_RAIN verifies the whole 2,116-byte allocation,
including the 96-byte runtime buffer, before projecting 2,020 instruction
bytes. The verifier also checks external relocations, entry addresses,
function sizes and any declared assembler alignment. The report accepts
only a matching compiler receipt and the corresponding objdiff units.

`regional/mission_data.py` verifies 40 initialized objects and one switch
table per release. It compiles each distinct C source once per invocation
and links each object at every distinct regional address. This resolves
the six pointers in each MOSCOW mesh through the linker. The ARENA1 switch
table comes from the same linked ELF as `MultiPlayerWpnSnd`. Every payload
is checked against its own hashes and, in retail mode, its own bytes.
The report excludes alignment tails and counts repeated placements once.

The PAL standalone verifier checks the identity words of MENU, MOVIE and
TITLE. It rebuilds 84 bytes of MOVIE globals and the two four-byte frame
bounds used by movieGetFrameFromStream. It excludes the following alignment
and library data from source credit. TITLE now owns all 28 filename pointers
and 18 other complete objects. The PAL layout adds one startup descriptor
and pointer, and iSetupMpPlayer at +0xA03C uses a 50-byte handicap string
stride. The 15 directory pointers target successive 40-byte records in BSS
at +0xB858. Neither the storage nor the card icons receive data credit.

The two TITLE mode tables resolve callback addresses using regional routine
entries and ten independently checked code ranges in regional/standalone_data.py.
The ranges give linker destinations only. Both discs must have identical
standalone payloads. Every object is linked at its regional address and
compared with its own reviewed range.

Per-build provenance binds the reviewed ranges to the inventory and records
the unclassified byte counts by standalone OVL, mission OVL and BNR.

## Regional code differences (research, not credit)

`regional/compare.py` aligns each executable with US retail at span level
(spans split at `jal` targets and after `jr ra`), masking J/JAL targets, LUI/low
pairs and GP offsets. Main `.text`, US 1,017,820 bytes in 2,528 spans:

| Build | identical | relocated only | immediate only | changed | US only | region only | code end |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| PAL-E | 22 / 3,520 B | 2,444 / 791,996 B | 9 / 7,736 B | 51 / 214,088 B | 2 / 480 B | 3 / 248 B | `0x801088A0` |
| PAL-F, PAL-I | 22 / 3,520 B | 2,382-2,383 / ~749.7 KB | 64 / 45,660 B | 57-58 / ~218.5 KB | 2 / 480 B | 3-4 / 248-352 B | `0x8010866C` |
| PAL-G | 22 / 3,520 B | 2,381 / 749,916 B | 63 / 45,456 B | 58 / 218,316 B | 4 / 612 B | 4 / 296 B | `0x801084CC` |
| PAL-S | 22 / 3,520 B | 2,382 / 748,872 B | 63 / 45,456 B | 59 / 219,492 B | 2 / 480 B | 5 / 720 B | `0x8010866C` |

About 182 KB of "changed" is a single block at US `0x800C3490` with no call
entries whose masked content is the same apart from 140 added bytes; the real
code changes are roughly 30 KB: PAL video and display setup (`main`,
`MainLoop`, `EGSDisplaySort*`, `EGSDisplayAddMovie/DeleteMovie`,
`EGSDeviceGraphicsInit`, `EGSFrameSetMatrix`), CAS/player equipment setup
(`CASInit`, `CASReset`, `iCASProcessAnim`, `IRModeCB`, goggles/knife-taser CAS),
targeting (`TargetCalcProb`, `ValidateTarget`, `iTargetCameraUpdate`), NPC AI
(`NPCIQEveryFrame`, `NPCStrafe*`, `NPCCreateGenerator`, `NPCGenerate`), XA and
sound (`SysPlayXA`, `SysStopXA`, `iSndRegisterXA`, `SysSoundSetStereoFlag`),
subtitles (`iSubtitle`) and the SDK tail (`MulMatrix`, `MulMatrix2`, `_padSioRW`).
F/G/I/S additionally change immediates in about 64 menu/interface/text layout
routines. Region-only code is a handful of small routines. Names come from the
January prototype SYPHON.MAP via the same alignment and are leads only.

## Main-code exclusions

Each build's `regional/scopes/<version>.json` lists `main.exclusions`: the embedded
player-animation HOG (stamp `0x3888AF5B`, 166 blocks, 182,396 bytes with alignment), the
same archive the US build excludes (`config/main_code_exclusions.json`, see
[ByteMatch](BYTEMATCH.md)). `regional.py report` checks its size and SHA-256 against the
build and emits no unit for it.

| Build | Range | Main code before -> after |
| --- | --- | --- |
| `SCES_022.85_MAIN` | `0x800C347C`-`0x800EFCF8` | 1,175,592 -> 993,196 |
| `SCES_022.85_REV1_MAIN` | `0x800C347C`-`0x800EFCF8` | 1,175,664 -> 993,268 |
| `SCES_022.86_MAIN`, `SCES_022.88_MAIN`, `SCES_022.89_MAIN` | `0x800C3248`-`0x800EFAC4` | 1,175,028 -> 992,632 |
| `SCES_022.86_REV1_MAIN`, `SCES_022.88_REV1_MAIN`, `SCES_022.89_REV1_MAIN` | `0x800C3248`-`0x800EFAC4` | 1,175,100 -> 992,704 |
| `SCES_022.87_MAIN` | `0x800C30A8`-`0x800EF924` | 1,174,684 -> 992,288 |

(These totals include the four standalone overlays, but not the separately
listed mission OVL and BNR scope.)

## SDK library routines per build

`python regional/regional.py sdk --build <version> --verify-existing` relinks the
registered routines without modifying the regional SDK manifest. English
versions always verify their pinned MAIN and MOVIE library placements.
For the other builds, omitting `--verify-existing` searches for current US PsyQ routines
(`config/sdk_functions.json`) in the regional build with the `tools/match_sdk.py` rules: the
routine's `.text` from the original LIB object must equal the build's bytes outside relocation
fields, relocated words keep their instruction bits, and calls between listed routines reach
their regional addresses. Results are tracked in `regional/sdk/<version>.json` (addresses,
sizes, SHA-256 of the build's bytes) and credited in the `main_sdk` view of each regional report;
the LIB files stay local and are never committed.

The initial release check across all nine builds found that PsyQ **4.4** matches **217/217** routines (64,652
bytes); PsyQ 4.3 matches only 193 (54,752 bytes; it lacks the 4.4 forms of `_GPU_ResetCallback`,
`SetDrawMode`, the `Pad*`/`_pad*` controller library, `CdRead`/`CdReadSync` and `_mcxSetRC2wait`/
`_mcxChkRC2wait`). So the PAL builds use the same 4.4 libraries as US.

Differences from US: none in routine bytes. The only layout difference is the LIBAPI `COUNTER`
module (`SetRCnt`, `StartRCnt`, `ResetRCnt`), which the PAL link places earlier (SCES_022.85 at
`0x800F62A0`; US `0x801051DC`); its bytes still match the 4.4 object. The other routines sit at
constant per-run shifts from US (SCES_022.85: +0x8C, +0x1C8, +0xC4).

## Files

- `regional/versions.json` - registry: build id, version id, executable name and
  SHA-256, default local input folder, startup GP, identity aliases.
- `regional/scopes/<VERSION>.json` - main `.text` interval (US end mapped by the
  final relocation-masked span), its SHA-256 and in-scope `jal` targets; the four
  overlay code intervals mapped from the reviewed US intervals.
- `regional/<VERSION>.json` - verified rows (`functions`, same schema as the US
  manifests plus `us_address`/`us_manifest`) and `not_verified` rows with the
  reason (`not_found_relocation_masked`, `same_c_not_exact_at_regional_address`,
  `ambiguous_location_overlaps_another_routine`, `symbol_not_derived`).
- `regional/progress/<VERSION>/report.json` + `provenance.json` - objdiff report
  and its binding to the manifest, scope and every credited source body.

Reviewed mission and BNR code is rebuilt by `regional/mission_matches.py`.
The same command checks the reviewed mission and standalone data.
Ranges without adequate boundary evidence remain outside the denominators.

## Commands

Extract a release with `tools/inspect_psx_disc.py IMAGE.bin --out analysis/<build>-d1`
(inputs stay under ignored `analysis/` and `local/`), then:

```sh
python regional/regional.py register --build pal-e-1.0 --version SCES_022.85_MAIN \
    --label "PAL English v1.0" --executable SCES_022.85 --input analysis/pal-e-1.0-d1/extracted
python regional/regional.py derive --build pal-e-1.0     # locate + link + byte-compare every US row
python regional/regional.py derive --build pal-e-1.0 --only NewFunction   # incremental
# Run from Linux with the pinned toolchain and both disc images for each release.
python3 regional/mission_matches.py --retail --images local/build/pal-overlay-images
python3 regional/derive_missions.py  # reproduce the ledger from US and PAL inputs and the compiled objects
python regional/regional.py report --build pal-e-1.0     # objdiff report + provenance
python regional/regional.py report --build pal-e-1.0 --extend-scope  # reapply locally verified inventory to proven report
python regional/verify.py --build SCES_022.85_MAIN       # ROM-free relink vs tracked hashes
python regional/regional.py --ci --build SCES_022.85_MAIN # check the rebuilt version
```

`derive` locates each US routine by relocation-masked search (main code uses the
span alignment to choose among duplicates; overlays use nearby unique anchors and
a per-file load base recovered from intra-routine `j`/`jal` targets), recovers each
linker symbol's regional value from the same instruction references, then links
and byte-compares. `verify.py` compiles each routine once and links it per build.

CI (`.github/workflows/bytematch.yml`, job `regional`) rebuilds each version from C
against its tracked hashes, validates the report and provenance, and uploads one
`<VERSION>_report` and one `<VERSION>_overlay_scope` provenance artifact per
version. That job is `continue-on-error`: a US push
that makes a regional report stale is not blocked, the version's artifact is simply
withheld until the regional report is regenerated.
