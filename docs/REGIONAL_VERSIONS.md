# Regional SF2 builds

> **Regional CI paused (2026-12-13).** By the owner's decision the nine regional jobs in
> `.github/workflows/bytematch.yml` run only on manual dispatch (`workflow_dispatch`) while
> matching focuses on the US version. Regional code, configs and committed reports are
> unchanged; re-enable by restoring the push trigger (remove the job's `if:`).

The US retail build (`SCUS_944.51_MAIN`, see [BYTEMATCH.md](BYTEMATCH.md)) remains
the matching target for new work. Every other retail release is tracked as its
own ByteMatch version under `regional/`, kept outside the US report's source
digest so regional bookkeeping never invalidates the US provenance.

All builds use the same authored C under `src/`. A routine counts for a
regional build only after that same C is compiled with the pinned toolchain,
linked at **that build's** address with **that build's** linker-symbol values,
and its bytes equal that build's executable or overlay. A relocation-masked
byte match, an address shift or a shared name earns no credit by itself.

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
code-end anchor) differ from US in pointer words only. Bytes outside the
reviewed intervals are otherwise unclassified:
a changed file hash does not, by itself, prove a code, data or padding change.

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
bytes and 94,280 BNR bytes. Of 11,852 reviewed overlay data bytes,
5,704 mission bytes and 2,080 standalone bytes match C. The remaining
4,068 bytes of MOVIE stay target-only.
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

`python regional/regional.py sdk --build <version>` places each of the 217 US PsyQ routines
(`config/sdk_functions.json`) in the regional build with the `tools/match_sdk.py` rules: the
routine's `.text` from the original LIB object must equal the build's bytes outside relocation
fields, relocated words keep their instruction bits, and calls between listed routines reach
their regional addresses. Results are tracked in `regional/sdk/<version>.json` (addresses,
sizes, SHA-256 of the build's bytes) and credited in the `main_sdk` view of each regional report;
the LIB files stay local and are never committed.

Release check (all nine builds identical): PsyQ **4.4** matches **217/217** routines (64,652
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