# Mission overlay ByteMatch scopes

SF2 retail stores mission-specific `.OVL` files inside `.FOG` archives.
The tracker has one category per distinct overlay, with reviewed complete native
MIPS routines and its four-byte mission ID. These are **partial**
scopes: only explicitly registered, independently rebuilt routines get credit;
all unreviewed code/data, zero-filled
header bytes, and `0xCD` sector slack are excluded. The 20 arena archives share
`ARENA1.OVL`; three FOG archives share `GULAG.OVL`. Each is counted once.

| Overlay category | Canonical retail FOG | Code interval | Code bytes | Matched code | Instances |
| --- | --- | --- | ---: | ---: | ---: |
| `overlay_airbase` | `FOG/AIRBASE.FOG` | `[0x28, 0xD0)` | 168 | 168 | 1 |
| `overlay_airbasex` | `FOG/AIRBASEX.FOG` | `[0x48, 0x2E8)` | 672 | 672 | 1 |
| `overlay_arena1` | `FOG/ARENA01.FOG` | `[0x90, 0xFE8)` | 3928 | 3928 | 20 |
| `overlay_bridge` | `FOG/BRIDGE.FOG` | `[0x28, 0xC0)` | 152 | 152 | 1 |
| `overlay_chinboss` | `FOG/CHINBOSS.FOG` | `[0x28, 0xBC)` | 148 | 148 | 1 |
| `overlay_colo` | `FOG/COLO.FOG` | `[0x38, 0xFA0)` (five separate ranges) | 3944 | 3944 | 1 |
| `overlay_darkmuse` | `FOG/DARKMUSE.FOG` | `[0x28, 0x30)` | 8 | 8 | 1 |
| `overlay_disco` | `FOG/DISCO.FOG` | `[0x58, 0x1004)` | 4012 | 4012 | 1 |
| `overlay_garage` | `FOG/GARAGE.FOG` | `[0x40, 0xFB0)` | 3952 | 3952 | 1 |
| `overlay_gulag` | `FOG/MOVIE1.FOG` | `[0x28, 0x30)` | 8 | 8 | 3 |
| `overlay_gulag2` | `FOG/GULAG2.FOG` | `[0x28, 0x30)` | 8 | 8 | 1 |
| `overlay_hway` | `FOG/HWAY.FOG` | `[0x30, 0x18F0)` | 6336 | 6336 | 1 |
| `overlay_labs1` | `FOG/LABS1.FOG` | `[0x28, 0x258)` | 560 | 560 | 1 |
| `overlay_labs2` | `FOG/LABS2.FOG` | `[0x28, 0x30)` | 8 | 8 | 1 |
| `overlay_moscow` | `FOG/MOSCOW.FOG` | `[0x28, 0xCC)` | 164 | 164 | 1 |
| `overlay_moscow2` | `FOG/MOSCOW2.FOG` | `[0x28, 0x50)` | 40 | 40 | 1 |
| `overlay_moscow3` | `FOG/MOSCOW3.FOG` | `[0x28, 0x72C)` | 1796 | 1796 | 1 |
| `overlay_slums` | `FOG/SLUMS.FOG` | `[0x28, 0x308)` | 736 | 736 | 1 |
| `overlay_slums2` | `FOG/SLUMS2.FOG` | `[0x28, 0x4F8)` | 1232 | 1232 | 1 |
| `overlay_train` | `FOG/TRAIN.FOG` | `[0x58, 0x1BB0)` | 7000 | 7000 | 1 |
| `overlay_train2` | `FOG/TRAIN2.FOG` | `[0x38, 0x2B4)` | 636 | 636 | 1 |
| `overlay_wreck` | `FOG/WRECK.FOG` | `[0x28, 0x194)` | 364 | 364 | 1 |

**Total:** 35,872 reviewed code bytes and 88 ID bytes across 22 categories;
35,872 source-matched code bytes and 88 matched ID bytes. Three more
initialized sections contribute 5,216 matched bytes. ARENA1 has 28 signed
voice indices at +0xFE8. MOSCOW2 and MOSCOW3 share the C definition of
a 121-vertex, 136-face fog mesh. Each complete 0x9F8-byte section has
six independently linked pointers. The two prototype maps agree on all
five symbol offsets. The mesh descriptor is referenced at +0x30 in
MOSCOW2 and +0x6F8 in MOSCOW3. BSS and alignment remain excluded.
 Each category has
one four-byte identity word. Reviewed routines are partitioned separately;
the remaining portions of these files are not included in the denominator.

Round 140 closes the 2,872-byte gap in HWAY between +0x8E0 and
+0x1418 and adds the 728-byte door dispatcher in SLUMS.

Round 139 fills both ARENA1 gaps with MultiPlayerDoDeath and
MultiPlayerDamageRadius (2,100 bytes). The ten contiguous routines
end at +0xFE8, immediately before the voice data.

Round 138 adds five HWAY routines (1,856 bytes). The two groups
are bounded by local calls and callback registrations.

Round 137 adds seven ARENA1 routines (1,768 bytes) and four DISCO
routines (2,424 bytes). The 20 identical ARENA1 copies count once.
The 80-byte jump table at +0x40 comes from the linked read-only section
of MultiPlayerWpnSnd. The build checks all 20 destinations against the
function extent and compares the complete table to the retail bytes.
This data unit has the same C owner as the code.

Round 129 adds 18 individually verified TRAIN routines. Seven follow the path
logic also seen in OBJ_HELI, two read motion state and four apply periodic
offsets. Five handle helicopter movement and dispatch. MAIN class 106 binds
the dispatcher at +0x954. Direct calls in TRAIN reach the other entries.

Round 128 closes the last gap in the reviewed MOSCOW3 code. At +0x6EC,
Moscow3Init registers the +0x600 callback that installs two NPC hooks and
records light positions. Its 236 bytes exclude four bytes of assembler fill.

The full file and interval SHA-256 hashes, sector positions, and all repeated
instances are pinned in [`config/mission_overlay_scope.json`](../../config/mission_overlay_scope.json).
Run `python tools/extract_mission_overlays.py` from the SF2 repository root to
extract and verify every embedded instance from the supplied Disc 1 and Disc 2
ZIP images. `tools/build_progress.py` runs this check before generating the
ByteMatch report. No retail binary is committed.

Both tools accept paired `--disc1-archive` and `--disc2-archive` paths when
the supplied images are not beside the checkout. Without these options, the
existing parent-directory lookup is unchanged. Explicit paths still run the
same sector, directory, complete-file and scope checks; already extracted
files or a transfer receipt do not replace archive verification.

The verifier walks each scoped FOG's `DLF.RFF` BNR HOG directory. It checks all
219 BNR placements, including repeats on either disc, against the pinned full
payload hashes and occurrence counts. The canonical copy must also be found at
its pinned FOG offset. A repeated BNR contributes no extra linked units, and its
presence in a FOG does not qualify the mission callbacks it may call.

The 40-byte mission header begins with a nonzero identity word. Each reviewed
code interval fully disassembles as MIPS and ends with `jr $ra` and its delay
slot; its branch targets remain inside the selected routine. Wider code/data
boundaries need separate review before their bytes enter the denominator.

## Module-separated C matching

`config/mission_overlay_functions.json` is the C ledger for these modules. The
first source match was independently authored `SF2Mission_GarageSetFlagIfZero`,
the complete 40-byte routine at GARAGE `[0x58C, 0x5B4)`. It extends that module's
reviewed code scope by exactly 40 bytes. Later rounds matched the preceding 1,356 bytes as well.

The four-byte identity at offset zero is registered separately in
`config/overlay_data_objects.json`. Both prototype maps order the
`$SN_OVL_title` sections identically. The retail TITLE word anchors
`src/data/overlay/mission_ids.h` at 10. Each mission builds one enum-based
word, checked against its canonical file and all repeated placements.
The nominal link anchor does not establish a runtime address.

A future row uses `scope: "mission_overlay"`, the canonical `MISSION/<ID>.OVL`
`target_file`, complete `target_file_sha256`, file offset, size, target hash,
source path, link address and explicit `address_role`. These are separate module
identities even when their link addresses overlap. The address is only a linker
copy view unless independently supported by static runtime evidence; this
interface does not establish a load lifecycle, original ABI or callback dispatch.
Rows must fit the corresponding reviewed code interval and must not overlap
within a module. Repeated archive placements do not create additional units.

Run `python tools/match_shared.py --manifest config/mission_overlay_functions.json`
against actual local inputs, or append `--verify` for a fingerprint-only rebuild
without game inputs. The latter is not original-input certification. The ordinary
pinned compiler, exact linked entry, external-symbol alignment, full function
bytes and target hash checks remain unchanged. Actual-input matching additionally
checks the complete module size/hash at its canonical extracted input path.
`build_progress.py` still verifies both archives and all placements before matching
and report generation. Only an exact source-built unit gets report credit; gaps
remain target-only. Missions are never passed off as TITLE.

After the ordinary matching build, run `python link/embedded.py --disc1-archive
<disc1.zip> --disc2-archive <disc2.zip>` to link the dependency-closed subset of
each mission and BNR independently. Use `--module MISSION/MOSCOW2.OVL` to check
one module. The audit and final ELF, when a module has a closed subset, stay in
ignored `local/build/embedded`. MAIN and INIT imports must have real linked
sections, verified against their own retail bytes; imports, linker padding
and repeated FOG placements earn no additional module credit. A BNR's nominal
address is not a retail heap address; its local PC-relative calls and GP-relative
references must still reproduce the original bytes. Each ELF uses one GP domain.
When both the MAIN and module-local domains are available, the audit selects
the larger closed subset. PARA and RAIN each have a separate proof for a
disjoint routine under the other GP, with no duplicated support credit.

DISCO's emitter pointer and GARAGE's one-byte flag are linked as private
zero-initialized storage with no data credit. The link checks the retail
initializer's load and store of its own finish callback and the active HI16/LO16
relocations for both the callback and the storage accesses. A different mission
at the same nominal load address cannot supply either callback.

MOSCOW3's four eight-byte light records and five adjacent scratch fields use
the same check. Its finish initializer loads both NPC hook pointers from its
own text. The linked storage ends at +0x1155; remaining zero padding is not
claimed or counted.

LABS1's mode-gated initializer installs its own finish callback. The smoke
action uses a private tick word and four halfwords; the trailing four zero
bytes before sector padding are excluded.

OBJ_RAIN's sway helper owns two private halfword phase counters at +0xF80
and +0xF88. Both loads and both stores have live module-relative relocations.
Only those two slots are defined; surrounding zeros earn no data credit.

OBJ_SCEN's two module-relative halfwords are views into the already tracked
initialized data, not separate zero-initialized slots. Their link preserves
the complete original data allocation and counts it once.

TRAIN's helicopter initializer and drop handler share one private retry
counter. Its checked four-byte storage is excluded from progress credit.

COLO's smoke effect uses a private state word and a 68-byte camera shake
slot, sized by the camera shake provider's record stride. Neither slot
adds initialized-data credit or establishes closure for the COLO dispatcher.

All twenty retail arena placements share the same `Arena1Init` code and
three private initialization words. The linked initializer counts once;
the words and the larger arena callback graphs do not receive credit from it.

HWAY's polygon removal helper and initializer use checked private
zero-initialized storage. The standalone light and player-frame names are
views into the fifth light record, not separate allocations. The polygon
array ends at the DLF-declared overlay boundary (`+0x35C0`), before sector
padding. The removal helper and initializer contribute 848 linked code bytes,
with no data credit.

### OBJ_EFX bank-specific calls

The two `R_MIPS_26` calls in `OBJ_EFX_0000` target the same virtual address
(`0x8014B978`), but select different providers. The case is gated on message
type 9, an active object of variant 79, and an individual current-level check.
The MAIN level-name table and the INIT loader's overlay-name table agree on
both US discs. INIT's `iLevelLoadDatFile` reads the same level index and
passes the resulting `%s.OVL` name and `0x8014B950` destination to
`SysLoadOverlay`.

| BNR call offset | Level index | Retail FOG | Closed mission function at OVL `+0x28` |
|---|---:|---|---|
| `0x1F4` | 16 | `LABS1.FOG` | `LABS1DelouseSmokeAction` (468 bytes) |
| `0x20C` | 19 | `SLUMS2.FOG` | `iSlums2ParticleTimerCallback` (388 bytes) |

Both relevant FOGs are on the second physical US disc. Each contains the
authenticated EFX member and a DLF-embedded copy of its named mission;
the DLF-declared mission bytes agree with the corresponding FOG directory
entry. The world model records also place variant 79 in both banks. EFX's
other ten authenticated placements do not select either guarded call.
Do not use either function as a global provider for the slot. The two
mission functions close independently. Three word loads, two stores and
two clears with active HI16/LO16 pairs establish the four-byte shared MAIN
counter at `0x8011F70C`. It adds no initialized data credit.
The embedded linker keeps separate LABS1 and SLUMS2 audits and ELFs under
`BNR/OBJ_EFX.BNR`. It credits the BNR's text once, and only if both links
verify with their named mission provider and the checked MAIN counter.

`OBJ_SND` (`+0x204`) and `OBJ_SNKF` (`+0x1AC`) instead call the resident
INIT overlay: the US relocation targets correspond to `SOUNDObjInit` and
`SNEAKFAILObjInit` respectively. Both INIT bodies themselves require
`SysPostMessage`, so identifying these providers does not close either BNR.

## Additional initialized objects in round 146

Fifteen source-built objects add 320 bytes across AIRBASEX, ARENA1,
COLO, DISCO, GARAGE, HWAY, TRAIN and TRAIN2. The scope pins each range,
its retail references and the matching prototype evidence. The two COLO
shake vectors have separate names and extents in both maps. Both complete
prototype pairs match the 32 retail bytes. The first has a prototype
reference but no known surviving retail reference. Retail +0xB88 selects
the second vector. HWAY's index is read at +0x15F4 before increment or
reset. Its four-byte successor and the trailing words after both wind
vectors remain unclaimed. The GARAGE path has two 12-byte records with
internal padding. ARENA1 format strings end at their terminators.

## GARAGE zero-gated flag setter

The complete 6,144-byte module hash is
`33b590737b908911fdd3adea7620a90fa1696dccb02d54265f0a749c15f3da62`;
the complete routine hash is
`1b8a6c89198550ef45ac785f883ff624162c214b4b9343d4ad581ea500b4d34b`.
The independently qualified actual INIT load destination gives the copy view
`0x8014B950 + 0x58C = 0x8014BEDC`. In the same module, instructions at
`0x730/0x734` form this exact entry in A2 before the genuine call at `0x744`
to `0x80077658`. GARAGE's level-indexed entry is instead file `0xF64`; the
address reference does not establish an original registration/callback ABI or
runtime invocation of this helper.

The routine reads an address word at input offset 28, then its pointee's
unsigned byte 18. Only zero stores byte one to `0x8014C948`, module offset
`0xFF8`. Minimum views are 32 bytes/natural alignment four for the input,
19 bytes/natural alignment one for the pointee, and one destination byte.
These are not original type, layout, capacity, ownership, return-ABI, lifetime
or null-safety claims. The tail, its separate zeroing reference, native caller
and data receive no additional credit.

Before C, the complete root, preceding 1,356-byte routine and 1,496-byte native
reference caller each had closed control flow, all words reachable, and one
complete hit across all 22 authenticated modules/43 placements. A conservative
1,971-JSON candidate audit resolved every initial 11 and expanded 84 numeric
observation by exact image/module/field/extent role. Same-numbered INIT/MENU
file offsets are not GARAGE source; FOG sectors and bounded list-pool fields
are not code intervals. No prior same-module C/hold was found. Whole
GARAGE/main/INIT raw direct-transfer/address-word scans found only the real
internal branch; the nearby hi/lo scan found only the exact entry reference.
This is finite static evidence, not proof about dynamic indirect control.

The SF3 JUNGLE3 native operation metadata was a research lead; no peer C body
was read or imported. The first ordinary private and unchanged public sources
each reproduce all 40 bytes with the pinned CDK compiler/default adapter and
no GP, variants, new flags or instruction forcing. Original ZIP extraction,
Mode2/directory/full-file/interval checks and all existing report/compiler
guards remain mandatory. No bytes from SF2's distinct native 140-byte
gated-vector routine or its callee enter this scope or matched credit.

## Sweep rounds 63–64

Sweep round 63 adds 608 exact bytes for `SF2Mission_Moscow3ChooseLight`,
`MOSCOW3.OVL` `[0x3A0,0x600)`. The same-module finish-init code constructs
its address at offsets `0x618` and `0x61C` before calling `npcSetupHooks`
at `0x634`. This is a static hook reference, not a recovered original
symbol or ABI. The routine compares XZ distances to the four light records
and conditionally retargets the actor and updates its flags. This does not
change the mission scope or credit surrounding code or data.

Round 64 adds `SF2Mission_Moscow3RestoreLightTarget`, MOSCOW3
`[0x118,0x3A0)`. Finish-init loads its address into A1 at `0x610` and
`0x614` for the same `npcSetupHooks` call. It handles timed actor-state
updates, registers the light-destroyed callback, and restores the saved XZ
target when the nearest-light hook moved it. The isolated object has eight
zero alignment bytes after the routine; only the 648 retail bytes count.

## December 4 handoff integration

Only `iMoscow3DamageDestroyedCallback`, MOSCOW3 `[0x28,0x118)`, adds mission
credit in this integration: 240 native bytes and a complete 240-byte text
emission, linked at the nominal `0x8014B978` anchor. The full module and
routine hashes are pinned in the function ledger and checked against the
authenticated archive extraction. The routine's minimum pointer views are
matching interfaces, not an original type, ownership, or callback-ABI claim.

At that December 4 snapshot, six GARAGE routines remained unregistered and
uncredited because their per-function linked `.text` extended into the next
retail allocation. Their source was published by `7aedd467` but its presence
in `src/recovered/` did not confer coverage. Subsequent verification under
the December 6 unowned alignment-fill rule is recorded below.

## December 10 TRAIN2 verification

`iTrain2DamageDestroyedCallback` is now credited for the complete
`TRAIN2.OVL` interval `[0x7C,0x1D4)` (344 bytes). The authored source from
`7aedd467` emits exactly 344 bytes and matches every retail byte with the
pinned `gcc-2.7.2-psx` profile. The earlier 352-byte trial emission reached
into `Train2Init`; the verified PSX profile has no overlap. The matcher's
default CDK profile also differs at one instruction. `Train2Init` references
the callback at its nominal
`0x8014B9CC` link anchor. The module hash and exact interval hash are pinned
in the function ledger; the anchor remains an inferred address, not a runtime
invocation claim.

## December 10 SLUMS2 verification

`iSlums2ParticleTimerCallback` is credited for the complete `SLUMS2.OVL`
interval `[0x28,0x1AC)` (388 bytes). The unchanged authored source emits
exactly 388 bytes with `gcc-2.7.2-psx` and matches every retail byte. The
following `iSlums2FinishInit` begins exactly at `0x1AC`; no emitted bytes
overlap it. The nominal link anchor is `0x8014B978`, qualified by the pinned
module and interval hashes rather than a runtime callback-ABI claim.

## December 10 GARAGE verification

The six previously held GARAGE routines now reproduce all 3,836 retail bytes
in their six complete code intervals. Together with the previously credited
flag setter and initializer, this completes the reviewed `[0x40,0xFB0)` code
scope at 3,952/3,952 bytes. Five isolated routine builds have 4, 8, 8, 12,
and 4 bytes of zero-only GNU assembler alignment fill after their owned
function sizes; the sixth has none. Each formerly held row carries an explicit
`unowned_alignment_pad` declaration, verified by the matcher and audit per
[`docs/BYTEMATCH.md`](../BYTEMATCH.md). The fill bytes are not credited, and the
native intervals, module hash, compiler profile, and link anchors are pinned
in `config/mission_overlay_functions.json`. GARAGE's four-byte header ID
is tracked separately as data.

### US mission dispatch evidence

The bank audit reads all 43 authenticated FOGs. For each level it checks
the MAIN filename, the INIT bank name, the assembled script and placement,
the actual DLF mission payload, and the initializer selected by the INIT
relocation table. Twenty two-player worlds at indices 23 through 42 use
ARENA1. GARAGE is index 20. GULAG also supplies both movie levels.

The world model records are 20 bytes each. The first word in each 76-byte
placement selects a model, whose leading halfword supplies the class that
AllocateGOBJ stores at object offset 42. SysPostMessage indexes the live
132-pointer table with this byte. All 52 model choices in the generator
lists resolve to class 1 or 3. The verifier checks original object
relocations and US instructions for the load and dispatch paths.

Ten slots have placed objects in their selected mission. Three further
slots have static identities only. Neither their classes nor their models
occur in any US world. These slots add no placements.

| Class | Mission | Evidence for the static identity |
| --- | --- | --- |
| 104 | COLO | Shares the exact provider with placed class 109 |
| 105 | DISCO | Unique relocated FLOOR body in the 22-bank search |
| 111 | SLUMS2 | Empty callback between the selected initializer and the placed class 115 handler |

The December 1999 and January 2000 symbol maps, executable dispatch tables
and corresponding mission payloads independently identify these slots as
EFFECTCOLOObjDispatch, FLOORDISCOObjDispatch and RATSObjDispatch. The
release verifier needs only US inputs. It checks unique instruction
signatures excluding relocation fields for this identity comparison.
The empty function alone is ambiguous, so the entire contiguous run must
match uniquely. These signatures never replace the full US section hashes
or the native link check.

Class 113 uses MAIN's resident RELOC_OBJ_SCEN. Its six TRAIN placements and
six TRAIN2 placements do not establish a native OBJ_SCEN.BNR provider.
