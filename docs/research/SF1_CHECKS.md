# SF1 reuse checks

> Historical notes. Paths and coverage reflect the work at the time. See the
> [source guide](../SOURCE_LAYOUT.md) for current modules and the
> [project overview](../../README.md) for verified results.

Run the cross-project check after each SF2 matching round:

```sh
python tools/check_sf1_reuse.py --sf1-root path/to/Syphon-Filter-Decompilation \
  --out analysis/sf1_check.json
```

The script validates SF1's retail executable and exact-build fingerprints,
then searches the SF2 retail payload for one aligned occurrence of each
function's bytes. It marks matches already imported into SF2. Its local JSON
contains metadata and hashes only. A new hit remains a candidate until the
SF1 source and SF2 retail function are checked and compiled here.

| Check | SF1 commit | Exact SF1 functions scanned | Unique SF2 hits | New hits | Source ledger status |
| --- | --- | ---: | ---: | ---: | --- |
| After first SF2-specific batch, Nov. 30, 2026 | `179a45a` | 153 | 9 | 0 | Current SF1 working tree changed since the build ledger |
| After second SF2-specific batch, Nov. 30, 2026 | `179a45a` | 153 | 9 | 0 | Current SF1 working tree changed since the build ledger |
| During ByteMatch setup, before SF1 import, Nov. 30, 2026 | `179a45a` | 166 | 13 | 4 | SF1 ledger matched its source at discovery |
| After importing and rebuilding the four, Nov. 30, 2026 | `179a45a` | 166 | 13 | 0 | SF1 working tree changed again; all four rebuilt against SF2 retail |
| After third SF2-specific batch, Nov. 30, 2026 | `179a45a` | 166 | 13 | 0 | SF1 ledger source current at check time |
| After retail call-target inventory correction, Nov. 30, 2026 | `179a45a` | 166 | 13 | 0 | SF1 ledger source current at check time |
| After fourth SF2-specific batch, Nov. 30, 2026 | `179a45a` | 166 | 13 | 0 | SF1 ledger source current at check time |
| After fifth SF2-specific batch, Nov. 30, 2026 | `179a45a` | 166 | 13 | 0 | SF1 ledger source current at check time |
| After sixth SF2-specific batch, Nov. 30, 2026 | `179a45a` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After seventh SF2-specific batch, Nov. 30, 2026 | `1b22859` | 166 | 13 | 0 | SF1 ledger source current at check time |
| After eighth SF2-specific batch, Nov. 30, 2026 | `1b22859` | 166 | 13 | 0 | SF1 ledger source current at check time |
| After ninth SF2-specific batch, Nov. 30, 2026 | `1b22859` | 166 | 13 | 0 | SF1 ledger source current at check time |
| After SF3 shared-code import, Nov. 30, 2026 | `1b22859` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After shadow projection shared-code import, Nov. 30, 2026 | `1b22859` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After two SF2 core functions and SF3 string translation, Nov. 30, 2026 | `1b22859` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After three shared movement functions, Nov. 30, 2026 | `1b22859` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; the three functions match SF1 prototype bytes but are not in its exact C ledger |
| After highest-state and movement-stop functions, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 ledger source current; no new exact C hits |
| After camera, text, movement, and joystick functions, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After strafe and memset functions, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After two primitive link functions, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After fuzzy-distance function, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After three display packet functions, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 working tree changed since its exact-build ledger; no new ledger hits |
| After three more display packet functions, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 peer worktree ledger source current; no new exact C hits |
| After translucent packet and NPC path helpers, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 peer worktree ledger source current; no new exact C hits |
| After movement accumulation and NPC path-point helpers, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1 peer source changed since its ledger; five newly reported display helpers remain leads pending independent SF2 builds |
| After independently importing five peer display helpers, Nov. 30, 2026 | `100209b` | 166 | 13 | 0 | SF1's staged ledger still predates its peer-reported batch; all five adapted bodies independently match both SF2 discs for 88 bytes |
| After the scripted-camera midpoint helper, Nov. 30, 2026 | `100209b` | 171 | 17 | 0 | SF1 peer ledger source current; four unique display hits imported, duplicate flashlight body attributed separately |
| After six short SF3 imports, Nov. 30, 2026 | `100209b` | 171 | 17 | 0 | SF1 peer ledger source current; no new unique hits |
| After the frozen-state, character-facing, and position helpers, Nov. 30, 2026 | `163ce1d` | 171 | 17 | 0 | SF1 source changed since its ledger; no new unique ledger hits |
| During the GP setter batch, Nov. 30, 2026 | `163ce1d` | 178 | 20 | 1 | SF1 ledger source current; new point-source frame setter independently compiled here for 8 exact bytes on both discs |
| After eight short SF2-specific routines, Nov. 30, 2026 | `163ce1d` | 178 | 20 | 0 | SF1 ledger source current; all unique hits already imported |
| After the timer helper, Nov. 30, 2026 | `d0c6638` | 178 | 20 | 0 | SF1 ledger source current; relocated timer global independently bound and compiled, rather than counted as a raw cross-game byte hit |

The nine existing hits were independently rebuilt against SF2 retail in the
[shared-code batch](SHARED_CODE.md). Changes elsewhere in SF1 make its global
source digest stale, so future new hits need direct source review and an SF2
build before import.

The new SF1 hits were `EGSDisplaySetFogColor`, `EGSDisplayGetHAWithType`,
`EndFlash`, and `AddFaceToFaceList` (220 main-code bytes). Each was adapted
from SF1 source and independently compiled to exact SF2 retail bytes on both
discs before it was added to the shared-code manifest. The follow-up check
found no remaining new hits.

The round-25 peer check supplied `EGSDisplayDeleteMovie`, `EGSDisplayFogOn`,
`EGSDisplayPointSourceInit`, `EGSDisplayPointSourceParams`, and
`EGSDisplayFlashlightParams` from SF1's authored upstream-reuse source.
All five were separately located with SF2 prototype symbols and rebuilt
against both actual SF2 retail executables, independently of the older SF1
staged ledger. Their 88 bytes now count as verified SF2 C. The flashlight
function's duplicate suffix and target disambiguation are documented in
[the shared-code batch](SHARED_CODE.md).

Round 31 independently imports SF1's `GameSysIsTime` after locating its full
SF2 January mapped body and retail entry with the global-address relocation
accounted for. The actual retail load names `gExeTick` at `0x8011F604`; both
disc builds reproduce all 28 bytes. SF1's `getShift` and `_spu_getInTransfer`
did not yield confirmed SF2 bodies, and its 24-byte joystick helper remains
distinct from SF2's independently recovered 28-byte version.

After round 32's two collision routines, SF1 main `d0c6638` still supplied
178 verified functions and 20 unique SF2 hits, with no new unimported spans.
The independently reconstructed SF2 collision sources are shared as leads,
not evidence of an SF1 match.

Round 33 again checks SF1 `d0c6638`: 178 functions, 20 unique SF2 hits,
and no new unimported spans. The four new SF2 camera/input/matrix sources
are supplied as leads for independent upstream-aware peer confirmation.

Round 34 checks the active SF1 tree at `906068a`: 178 verified functions,
20 unique SF2 hits, and no new unimported spans. The CD-position and NPC
sources are shared as independently confirmed SF2 leads.

Round 35 checks the active SF1 tree at `906068a` again: 178 ledger functions,
20 unique SF2 hits, and no new unimported spans. The ledger reports that
current SF1 sources have changed since its recorded build, so this scan
does not certify those edits. Four independently exact SF2 rotation,
color, and parallel-array helpers are shared as new source leads.

Round 36 checks SF1 main `47e3348`: its current-source ledger
contains 182 exact functions, with 20 unique SF2 hits and no new
unimported raw spans. The point-sector source reaches SF2 through SF3's
independently verified adaptation, while retaining the original SF1 lead's
attribution. SF1 separately certified its different 212-byte ABI/global
variant at that commit; it is not claimed equivalent.
Two new SF2 checksum/geometry sources are shared for independent checking.

Round 37 checks SF1 main `47e3348` again: 182 exact ledger functions,
20 unique SF2 hits, and no new unimported spans; its source ledger is
current. Three independently exact SF2 vector-plane and matrix-save
sources are shared for independent confirmation.

Round 38 checks the SF1 tree at `47e3348`: 182 ledger functions,
20 unique SF2 hits, and no new unimported spans. Current SF1 source
differs from that ledger's build, so the scan does not certify its edits.
The independently exact SF2 copied-vector modulus helper and
SF2-bound SF3 table-hook adaptation are shared as new leads.

Round 39 checks SF1 `1e7c97e`: 185 exact ledger functions,
20 unique SF2 hits, and no new unimported raw spans; the source ledger
is current. The exact SF2 turning predicate and independently adapted
retreat pair are shared for independent upstream-aware checking.

Round 40 checks the SF1 tree at `1e7c97e`: 185 ledger functions,
20 unique SF2 hits, and no new unimported raw spans. Its current sources
differ from the ledger's recorded build, so this scan does not certify
those edits. The pinned memory-query and terrain-resume sources from
that commit independently compile to 36 exact SF2 bytes with actual
SF2 bindings; relocated bodies need not appear as raw byte hits.
The terrain scheduling adaptation is separately credited to SF3
`b3e404a`. The MIDI-clear lead remains unpromoted without an independently
established SF2 interval. The new exact SF2 148-byte fast-walk-back
source is shared for independent peer checking.

Round 41 checks SF1 `cf2d4cd`: its current-source ledger has 187 exact
functions, 20 unique SF2 raw hits, and no new unimported spans.
Its new 36-byte excitation setter and 12-byte getter remain source
leads pending independent SF2 location and binding; the raw scan is
not proof that relocated variants are absent. Six independently
reconstructed SF2 memory routines are shared with their own retail
GP/boundary/BIOS bindings and explicit January assertion/allocator
differences. Identical Free/SetHeap bodies retain separate entry proof.

Round 42 checks the SF1 tree at `cf2d4cd`: 187 ledger functions,
20 unique SF2 raw hits, and no new unimported spans. Current source
differs from the recorded ledger build, so this scan does not certify
those edits. Its excitation source lead now identifies independently
reconstructed SF2 APIs, not SF1 C imports: SF2 clamps a full signed
argument to 0..127 with a store-only setter and reads the full word,
whereas SF1 uses a low-byte argument, returned value, and unsigned-byte
getter. Complete SF2 prototype intervals, actual data and callers,
and two-disc exact C comparisons establish the distinct 40/12-byte pair.
The new independently exact 156-byte list initializer is also shared
as a source lead with its measured pool layout and bounds.

Round 43 checks the active SF1 tree at `cf2d4cd`: 189 current-source
ledger entries, 20 unique SF2 raw hits, and no new unimported spans.
This describes the active ledger, not a claim that additional entries
are already in that published commit. The four newly reconstructed
SF2 list operations are shared as independent source leads, including
their actual node fields, range gates, wrapping halfword count, and
explicit G8 assembler profile. No SF1 C import is credited this round.

Round 44 checks the published SF1 `c62bcad` tree: 189 current-source
ledger entries, 20 unique SF2 raw hits, and no new raw spans. Its two
new calling-body source leads independently resolve SF2's named
32/84-byte music wrappers. These are source-guided SF2 core variants,
not unchanged SF1 C imports: the updater consumes SF2's full word
getter before signed comparisons, and both use the actual store-only
SF2 setter view rather than inferring SF1's returned-value contract.
The signed decrement preserves arbitrary 32-bit wrapping explicitly.
All actual call targets, complete intervals, and two-disc C results
are recorded; the independent 212-byte bit copier is also shared as
a source lead.

Round 45 checks SF1 `c62bcad`: 189 current-source ledger entries,
20 unique SF2 raw hits, and no new spans. No SF1 C is imported this
round. Two independently reconstructed SF2 file helpers and SF3's
independently confirmed 64-byte sniper source transfer are shared
with complete intervals, source attribution, and actual SF2 bindings.

Round 46 checks SF1 `c62bcad`: 189 current-source ledger entries,
20 unique SF2 raw hits, and no new spans. Its ledger/source drift
warning is not treated as fresh C-match evidence. No SF1 C import is credited.
The independently reconstructed file-close and five-slot allocator
are shared with complete source, actual stream/global bindings,
marker semantics, and both-disc exact comparisons.

Round 47 refreshes the active SF1 ledger at HEAD `c62bcad`: 191
entries, now source-current, still 20 unique SF2 raw hits and no
new spans. Pending ledger entries are not attributed to the old
published commit, and this scan grants no new SF2 C credit.
The independently reconstructed location-retry, rewind, and error
dispatcher are shared as new source leads with their actual bindings.

Round 48 again checks the source-current active 191-entry SF1 ledger
at HEAD `c62bcad`: 20 unique SF2 raw hits, none new. The complete
404-byte own SF2 read reconstruction is shared for independent checking,
including its original invalid-output write and full pause-status use.

Round 49 again finds no new span in the active source-current
191-entry SF1 ledger at HEAD `c62bcad` (20 unique raw hits).
The own 400-byte SF2 opener is shared with exact five-attempt cleanup
behavior and newly grounded end-sector field identity, not an assumed
cross-game API or original structure.
The final recheck after SF1 published `5227ab2` still finds 20 raw
hits and none new. Its memory initializer is already independently
reconstructed here; the new 104-byte joystick source lead is queued
for an independent SF2 relocation/source check, with no credit yet.

Round 50 independently resolves that `5227ab2` lead: the named SF2
counterpart is 164 bytes, not SF1's 104, with an object argument,
per-object input state, and an additional inverse-low-byte turning
predicate. Natural C reconstructed from the complete SF2 body is exact
on both actual discs; the SF1 pinned common-result source form is
attributed, but no unchanged SF1 import or ABI match is credited.
Its actual three callers, one relocated call, and state fields are
recorded in the core manifest. The source-current 191-entry SF1 raw
scan still has 20 hits and none new; the existing initializer is not
double-counted.

Round 51 rechecks the source-current SF1 `5227ab2` manifest after
the two SF3 Hog imports. Its 191 functions still yield 20 unique
raw SF2 hits and none new. The independently confirmed Hog sources,
their actual SF2 addresses and signed-count/output-pointer distinctions
are shared with SF1 as new leads, not as SF1 match claims.

Round 52 checks both peers again after the full 248-byte SF2 fog-backed
file-search reconstruction. No SF1 source is borrowed for this body;
its original named interval, guest global and actual callees are
independently bound. The active 191-entry `5227ab2` cohort still
gives 20 unique raw hits and none new, but its source ledger reports
unrebuilt local changes. Those changes are not treated as pinned
or newly verified C.

Round 53 checks both peers after the independently authored
236-byte SF2 Hog ID lookup. Its signed result, no-null-check
contract, live header reloads and relative name-table field are
shared as concrete source leads, not an SF1 match claim. The
larger block-by-name draft is not published as matching C.
The fresh scan reads 193 active functions at HEAD `5227ab2`,
with a current local ledger, 20 unique raw hits and none new.
The two active additions are not attributed to that published pin.

Round 54's independently authored 212-byte SF2 Hog name accessor
matches both actual discs and is another concrete source lead.
The fresh SF1 scan now sees the published 193-function `e035e85`
pin, with a current local ledger, 20 unique raw hits and none new.
Its new 72-byte ID/number sound-bank array lookups are concrete
leads for the next independently bounded SF2 check, not imports.
The signed index/null-output contract, sequential name walk and
overlay caller are independently grounded in SF2; no SF1 match
or new peer attribution follows from this result.

Round 55 checks the newly pinned `e035e85` sound-bank source and
then triages SF2's related native audio family. Only the 24-byte
loader reset and 56-byte linked MIDI lookup become exact SF2 C.
The native bank variants and larger MIDI bodies remain private
nonmatches, not unchanged imports. SF1's sixteen-slot bank arrays,
six-slot halfword-key MIDI index lookup and first-empty descriptor
array are distinct APIs; no shared credit is inferred from names.
The checked SF1 HEAD remains `e035e85`, so its unchanged cohort is
not redundantly rescanned. The new SF1 MIDI work is still unpinned.

Round 56 switches from the timeboxed audio residuals to the related
Hog-open family, independently confirming three native bodies/676
bytes. These are new SF2 C leads, not imported SF1 APIs. The actual
handle-versus-raw-header outputs, assertion-free retail variants and
original allocation/error behavior are grounded before sharing.
The checked SF1 HEAD remains `e035e85`; no unchanged cohort rescan
or unpinned MIDI-source attribution is performed.

Round 57 checks only SF1's newly published `227e852` MIDI-source
delta. Its 72-byte signed-halfword six-slot/index API and 76-byte
first-empty descriptor-array API are not SF2's independently
verified linked-node word-ID/guest-result search. Neither is
promoted by naming similarity or peer success. SF1's private
event residual is not imported. The round instead confirms a
396-byte Hog sector producer/consumer family, with the new
SF2-authored 92-byte producer shared for independent checking.

Round 58 continues the native file/streaming family rather than
duplicating SF1's newly owned existing-source geometry work.
Five full streaming sources/624 bytes independently match both
SF2 discs. HeaderInfo dependency reuse unlocks the real sector
consumer and completion callback; no additional SF1 source
credit follows from these names. The checked `227e852` MIDI
delta remains distinct from SF2's linked-node ABI.

Round 59 checks personal main `227e852` unchanged, without another
whole-source scan. SF1 retains geometry discovery ownership.
Seven native cancellation/flush/lock C bodies add 804 independently
confirmed bytes on both SF2 discs. The existing shared 20-byte
Unpause source is reused unchanged, including its barriers and
same pause-byte binding; it receives no duplicate source credit.
New map-address triage results remain leads until complete actual
boundary/callee/data proof and compiled-C comparison.

Round 60 continues the owned native queue family, adding 396
independently confirmed SF2 bytes. Indexed pool relocations,
marker lifecycle, duplicate word-key checks and the assertion-stripped
308-byte variant are native proofs, not an SF1 import. Before
publication, the new actual `80f8873` movement/Fuzzy source delta is
read. Its 228-byte movement API is not the already credited 132-byte
SF2 `iMovementGobjUpdateMovement` helper; another actual target/ABI
proof is required, not a name-based port. Fuzzy148 is already known
peer material and receives no duplicate credit. SF1 retains its
existing-source movement/current/particle discovery ownership.

Round 61 continues native SF2 text placement/update discovery without
duplicating SF1's existing-source geometry/current/particle work. The
new 636 bytes are complete C matches on both actual SF2 executables,
not inferred from SF1 names. The latest read `80f8873` movement lead
has no unchanged full 228-byte signature at any aligned main-code
position in either actual SF2 image. This is only a conservative
prefilter, not an exclusion of adapted/relocated variants or a C match.
The same scan finds the known Fuzzy148 at `0x800273DC` in both images
and flags its existing source credit. No additional SF1 source or
Fuzzy credit is introduced.

Round 62 reads only the new pinned `ca6f92d` Current136 source delta.
Its four 16-byte copies, including each fourth word, agree with the
already credited SF2 `MovementBasicInfoUpdateCurrent` at `0x80066588`,
SHA256 `9430a60cbcbe22c72c11e46a5e5682f35402d14545f9d2565ef12d5f05c6d58d`.
The existing SF2 source and metadata remain canonical; this is not a new
port or another 136-byte credit. SF1 retains existing-source display/backlog
discovery. The eight new native SF2 window methods are independent
1,316-byte source leads, not inferred SF1 matches.

Round 63 reads only the new `969baeb` display/radar source delta.
GetHA68 is already canonical SF2 core C at `0x80015D84`, with the same
`2d118b57...` full fingerprint; it receives no additional import credit.
The reported full-word selector and signed payload halfword agree, unlike
the separate word-at40 GetHAWithType API. Radar124 remains a lead: the
132-byte January-shaped name-only prefilter initially finds no candidate.
Explicitly reviewing its two unnamed absolute SH address pairs then
finds a complete 132-byte native-shape lead at `0x80057DF8`. The two
absolute stores account for eight bytes beyond SF1's GP-store form;
this is still not an SF2 C match or credited import.
SF1 retains existing-source display/backlog discovery. The new native
system-control family is independently grounded in SF2, not borrowed
from either display lead.

Round 64 independently adapts the pinned `969baeb` radar C into a
132-byte SF2 body at `0x80057DF8`. Six fresh public-source comparisons
against the two actual discs and three complete named-original checks
cover the radar plus the native text initializer and movie getter.
The radar's actual signed-halfword pair at `0x8011470C/+2` uses an
aligned minimum view, not SF1's SDA addresses or an original-array
claim. Both quotients precede both SH stores; the returned second
quotient remains a full word. Existing native divide expansion
preserves the zero-divisor trap without a success-shaped fallback.
SF1 retains source credit, while GetHA stays canonical and counted once.

Round 65 reads only the new `2bc0ef2` source additions. Hip76 is the
existing canonical SF3-sourced SF2 body at `0x80015E0C`, not a new
import. HAStop160 is independently located at `0x80015FF0`; its
adapted public C matches both actual discs and the full named SF2
original. Full selector, negative signed state gate, three-word
callback, post-callback node reload and exact clear/mask ordering are
preserved through a minimum mutable payload view. Existing native
GetHA68/ListRemove172 keep their own provenance; no SF1 child-body
equivalence, callback implementation or duplicate Hip credit is added.

Round 67 checks the new SF1 `f6cc2a3` source/header delta with Git-blob
authentication. Its 72-byte color method uses seven 20-byte slots and
returns the selected guest address. SF2 already has a separately exact
68-byte method over eight 24-byte slots, so this is not imported or
counted again. The SF2 loader/pause and independently verified new SF3
SDK sources remain separately attributed.

Round 68 checks the actual SF1 remote head, still `f6cc2a3`.
There is no new source delta to authenticate or import; unchanged
sources and the non-equivalent color72 body are not rescanned.
The new native system wrappers and SF3 SDK ports retain their separate
source attribution and independently verified SF2 boundaries.

Round 69 authenticates and reads only SF1 `38635ff`'s new C/header
and retained-source/dispatch delta. Its model-register12 was excluded
under the then-current SF2 canonical label (corrected in round 71), so
no additional function or SDK-neighbor credit was added in that round.
The new native queue/level routines are independently authored;
the life/color88 port uses SF3's pinned `20298a8` body. SF1's public
RGB-sum idea is not a claim to its private136 or whole-C equivalence.
Both actual peer heads are checked at round end without rescanning
unchanged sources.

Round 70 compares SF1 `165a2c3` with already-read `38635ff`.
The region-only commit changes no C/header source and adds no unique
main C, so unchanged main sources are not rescanned or imported.
The independently reconstructed SF2 Post796 and new pinned SF3
direction-zero40 retain their separate provenance.

Round 71 checks actual SF1 main still at `165a2c3`, without rescanning
unchanged sources. The old SF2 model label at `0x80019840` was wrong:
it is the animation-finished callback setter. That 12-byte credit is
renamed once, while the true model setter at `0x8001A734` independently
adds 12 bytes using the own retained assignment body, correct mapped
data owner and unique full model/request136 context. Earlier exclusions
under the old label did not prove its identity. No SF1 implementation,
SDK neighbor or regional-only source receives additional credit here;
SF1's separately validated model entry is unaffected.

Rounds 72-73 authenticate SF1's new sniffer-setter source/header delta at
`1c2717d`. Its independently established model/sniffer/HMD260 context is
a lead, not an automatic SF2 match. January SF2 maps `gSnifferAnim` at
`0x8011CC10` but no exact named setter, while the known SF2 model12 is
immediately followed by canonical request124. This excludes only that
adjacent context, not an unnamed function elsewhere. No source is
imported or credited. Native initializer712 remains timeboxed without C;
the three independently reconstructed SF2 helpers12/52/68 add 132 own
bytes, not SF1 reuse or neighboring/callee credit.

Round 74 authenticates only the new coordinate-initializer source and
required minimum-view delta at SF1 `f73e24b`. Its native aggregate branch,
adapted with ordinary SF2 address casts, independently matches actual
`0x800F3FF0`/112 on both discs and complete named January `0x800F1F10`.
The unique whole function and named map establish the SDK `GsIDMATRIX`
owner at actual `0x8013CC10` / January `0x8013E180`, not an assumed engine
matrix alias. The matching 32-byte on-file snapshots are zero-filled, not
proof of runtime identity contents or immutability. Minimum32/80 views preserve three/three/two copy order,
full parent/output words, flags clear, unsigned >=2 and the parent reload.
The authored void API does not claim scratch V0, an original full type,
portable overlap semantics or SF1's separate host/guest compatibility
contract. Only 112 new SF1-derived bytes are added; the separately
imported SF3 sort112 and previous native helpers retain their attribution.

Round 75 checks SF1 still at `f73e24b`; the coordinate112 is already
canonical and not imported twice. The new SF3 point-On source attributes
an algorithm idea to an unverified retained SF1 draft. That is not an
SF1 C certificate or extra SF1 reuse: both independently validated SF2
point controls are pinned to SF3 `3d82a19`, with the SF1 count unchanged.

Round 76 checks SF1 still at `f73e24b`; no new SF1 source is imported.
SF3's later `88a8de7` coordinate port does not replace the direct SF1
attribution or count the already canonical SF2 coordinate112 twice.
The two newly reconstructed SF2 device wrappers are own work, not SF1 reuse.

Round 77 authenticates only the new source/header delta through SF1
`837a8b8`, including `fc049c8`'s independently reconstructed clock52.
That function is already canonical in SF2, so no compiler rescan, new import
or attribution change is made. SF1's retained body and host adapter are not
silently substituted for SF2's native callback producer. The newly verified
SF2 finder136/setter168 are own reconstructions; unset/modulus nonmatches
remain private and receive no reuse credit.

Round 78 checks SF1 still at `837a8b8`. The independently byte-matching
vector conversion56 candidate was caught by the final ledger duplicate
guard as already canonical SF1-derived `position.c`; the temporary own
copy and duplicate declaration were removed before promotion. The original
row, body, declaration and SF1 attribution remain unchanged and counted
once, with no before-compiler-exclusion claim. The only new C is own
tangent100, not an SF1 import.

Round 79 checks SF1 still at `837a8b8` and imports only SF3 `a8329ff`'s
four independently verified graphics controls. The upstream SF1 getter
and unverified setter-algorithm attribution remain ancestry, not a new
SF1 C certificate or import. All twenty-five canonical SF1-derived
functions, source bodies and APIs remain unchanged and counted once.

Round 80 authenticates only the new affected SF1 `dfe9c8a`
`point_source_control.c` blob. On92/Off76 have canonical SF2 counterparts
On88/Off72 already, so no additional import, compiler search or duplicate
credit is taken. Their different absolute-address materialization is
not asserted equivalent. No unchanged SF1 source cohort or private draft
is reread. The separately corrected own SF2 tangent SDK reference is
mapped184 context / closed148 division / separate unnamed36, not a new
SF1 implementation or extra SDK C.

Round 81's two scalar timeboxes add no C or public changes. Round 82
checks the actual SF1 main still at `dfe9c8a`; the distinct point92/76
pair remains excluded as already represented by canonical SF2 point
controls. Neither source nor an unchanged cohort is reread. The new
matrix136/184 callers are own SF2 reconstructions, not SF1 imports.
The existing SF1-derived solver at `0x80023508` corroborates inverse's
boundary but keeps its original source, API, row and sole credit.
All twenty-five SF1-derived routines remain unchanged and counted once.

Round 83 checks SF1 still at `dfe9c8a` and imports only the independently
verified SF3 `d6705ce` local-rotation36 source. No SF1 source cohort,
point92/76 variant, private SDK draft or unverified frame parent is
imported or rescanned. The new SF3 orientation/local-Z report remains a
separate queued lead; it is not an SF1 or SF2 C certificate by similarity.

Round 84 checks actual SF1 `e4a31f7`: its new regional On92/Off76 proofs
add no unique native C or header/API. Commit path metadata confirms no
native/header changes and the exact `b89358d` point-source blob unchanged;
no source body or unchanged cohort is reread. SF1's held callback
nonmatches remain private and unconsumed.

The two new80-byte frame readers are adapted directly from authenticated
SF3 `3c569cf`, which credits pinned SF1 `dfe9c8a` native ancestry.
No SF1 source or guest/volatile adapter is read, imported or independently
certified here; each complete reader is independently compiled against
SF2 and counted once as SF3-derived, not again in the SF1 or own totals.

Round 85 rechecks actual SF1 `e4a31f7`, unchanged from the regional-only
proof update. There is no new native/header source to import, and no
unchanged cohort or held callback draft is reread. The new complete
point144/vector88 transforms are own SF2 reconstructions from actual
code and named originals, using earlier own matrix C as prior art.
The25 SF1-derived records, source bodies and APIs remain unchanged.

Round 88 rechecks SF1 `e4a31f7`, still with no new native/header source
delta. The complete300-byte position getter is reconstructed directly
from SF2's actual code and named original, using canonical own inverse
and SDK context, not a new SF1 import. All SF1-derived credits and APIs
remain unchanged. The new SF3 LocalAxes176 public algorithm credits
an unverified SF1 lead; it is only queued for separate SF2 validation,
not an SF1 or SF2 C certificate.

Round 89 rechecks SF1 `e4a31f7`, with no new native/header source delta.
Only authenticated SF3 `87a0a93` LocalAxes176 C and its required
header delta are adapted. SF3 credits the public UNVERIFIED SF1
`game_batch32`/`e7879855` algorithm; no SF1 source, guest adapter or
native C certificate is read or imported here. SF2 independently proves
the native fifth full pointer word through the genuine complete caller
and callee before compiling. The new176 is counted only as SF3-derived;
all25 SF1-derived records, bodies, APIs and credits remain unchanged.

Round 91 checks public SF1 `ce88e75`, whose new device wrapper source
and header blobs are authenticated as metadata only. Its drawing-
environment20 and CD-init48 names are already canonical own SF2 C
from the earlier SDK-helper batch, so they are excluded before any
body import or compiler work. The native/host CD-control distinction,
unproven inventory tail and regional proof metadata add no SF2 C.
The new complete96-byte `SetDrawMove` is reconstructed directly from
SF2's named original and both actual inputs, not imported SF1 source.
All25 SF1-derived entries, bodies, APIs and byte credits stay unchanged.

Round 92 retains the public SF1 `ce88e75` canonical-wrapper exclusion.
Only newly public SF3 `53dc410` position-setter204 C and its required
prototype delta are consumed. SF2 independently establishes the
complete native entry, both genuine calls and mutable node reloads
before compiling. No SF1 file, guest adapter or retained/private
setter source is read or imported; all25 SF1-derived entries and
byte credits remain unchanged.

Rounds 93-94 add no SF1 imports. The new SF1 `65db222` Tan100
source/header blobs `c5296d99`/`653bdcee` are authenticated as metadata;
`EGSMath_ValueTan`100 is already canonical own SF2 C and is excluded
before body import or compilation. The corrected engine-division
184-byte mapped context remains148 closed bytes plus a separate
36-byte entry, not an extra C claim or automatic SDK identity.
The new SDK voice-pointer28 is reconstructed from SF2's own
original/actual getter and initializer references, not peer source.
All25 SF1-derived records, bodies, APIs and byte credits stay unchanged.

Round 95 imports only newly public SF3 video-getter16 after complete
independent SF2 setter/getter context and mutable-word grounding.
The canonical SF1 `65db222` Tan100 exclusion remains metadata-only;
all25 SF1-derived records, bodies, APIs and byte credits stay unchanged.

Round 96 adds only own SF2 `snd_InitVoiceAllocator`72 after complete
actual/January native and first-C proofs, not imported SF1 source.
The public `65db222` Tan100 cohort remains canonical and excluded
before body import or compilation. All25 SF1-derived rows, bodies,
APIs and byte credits remain unchanged.

Rounds 97-98 add no SF1 imports. The allocator-lock48 timebox remains
private/nonmatching; only independently reconstructed own SF2
`snd_GetTick`12 receives new C credit after whole native producer/getter
grounding and both actual/January C proofs. Public SF1 `65db222`
remains canonically excluded; all25 SF1-derived records, bodies,
APIs and byte credits stay unchanged.

Round 99 imports only public SF3 `dbe5e4d` arccos80 after whole
independent SF2 original/actual and SDK-target qualification.
Public SF1 `65db222` remains canonically excluded before body import
or compilation. All25 SF1-derived records, bodies, APIs and byte
credits remain unchanged.

Rounds 100-102 add no SF1 imports. The SDK unlock80 and rate88
timeboxes remain private/nonmatching; only own `snd_GetXAPos`12
receives new C credit after whole native68-byte context qualification
and both actual/whole January C proofs. Public SF1 `5ec864b` is
authenticated as a regional-verification/metadata change with no
new recovered C body; its existing Tan100 is already canonical
and excluded before body import or compilation. All25 SF1-derived
records, bodies, APIs and byte credits remain unchanged.

Round 103 adds no SF1 imports. Only own SF2's complete transfer
predicate12 receives new C credit after independently qualifying
its full336-byte native entry/data context and matching both actual
inputs and the whole January original. It reuses the existing
full-word `gTransfering` view without inferring an underlying
boolean type or a hardware-status contract. All25 SF1-derived
records, bodies, APIs and byte credits remain unchanged.

Round 104 adds only the separately validated SF3-derived linear
wrapper88; no SF1 source or duplicate canonical solver is imported.
The existing SF1-derived two-equation solver148 is unchanged.
The new three-equation provider1772 and held scale104 remain
native references only, not additional imported C. All25
SF1-derived records, bodies, APIs and byte credits remain unchanged.

Round 105 authenticates SF1 `396f375740b9417a064bd22ea0272f44d1b57e93`,
mixed source `7dbedbe6d4c0f380dc469751d64a4499d9bf119d`,
API `d465c1884ab8db3964687c8fd179d949448b0432` and batch48
`37a27e3d37176eee576e4ac9b13cbdfa3d172393`. Only the eligible
`SysSoundIsXAPlaying` definition is selected. Before that selection,
its whole32 at actual `0x8008D804` / January `0x8008BEC8` is
independently unique on all three inputs, with both MAP orders,
original hashes, canonical intervals and458 prior private JSON
native-function metadata intervals checked. No held C is read.
The other voice80 lead has no exact or case-insensitive voice/field
name in the original MAP; it is excluded before definition
extraction, analysis, import or compilation, not declared absent
from the entire executable.

The genuine JAL8 is bound to SF2's independently qualified
PlayingXA56, not SF1's different12-byte provider. The full56,
adjacent canonical XA getter12, three separately decoded GP
fields, real canonical GetTick call and startup GP are freshly
checked on all three inputs. Existing integer aliases replace
SF1's aliases; its host ownership marker is omitted and its
version bridge becomes the verified SF2 native call. The full
call result is narrowed only to low8, never normalized to boolean.
The provider declaration is an authored full-word call view,
not an original SDK type, status, units or formal ABI claim.
FIRST ordinary private and identical FIRST public C reproduce
the whole32 on both actual inputs and the complete named original
with default CDK/G8/G0 and no variants or forcing. JR24 and real
SP-delay28 are reachable; no alignment, SDK56, getter, boot or data
receives extra C credit. SF1-derived totals are26 functions:
25 main /1,416 bytes plus one overlay /52. All264 prior C rows,
bodies and APIs remain intact.

Round 106 adds only the separately validated SF3-derived MIDI
pause/unpause pair28. SF1's new `484184f8fa8e462d20127dd1612a28d7a673e247`
round reports regional-only verification of existing drawing/CD
wrappers, with no new US C body or source/header API change.
No drawing/CD body, SDK callee identity or private draft is
imported or retried here. SF1-derived totals stay26 functions:
25 main /1,416 bytes plus one overlay /52; all existing bodies,
APIs and credits remain unchanged.

Round 107 adds only the separately validated SF3-derived event
controls40. The actual SF1 `484184f8fa8e462d20127dd1612a28d7a673e247`
source/header tree hashes remain the reported unchanged
`7f02fbebbe4522edd543f3807a052b3804f95524` /
`653bdcee84ff3e8ed9512f779f9ccfa3ef5169cb`; no body import,
regional-only duplicate credit or private SDK retry is taken.
SF1-derived totals remain25 main /1,416 bytes plus one overlay /52.

Round 108 adds only separately attributed SF3-derived XA24/20.
SF1's latest checked `484184f8fa8e462d20127dd1612a28d7a673e247`
is still regional verification only; its source/header tree hashes
are authenticated, with no new eligible US body imported here.
All existing SF1 C, APIs and25 main /1,416 plus overlay52 credits
remain unchanged; no private draft or SDK hold is read or retried.

Round 109 adds only the separately validated SF3-derived queued-XA24.
The latest checked SF1 `484184f8fa8e462d20127dd1612a28d7a673e247`
remains regional-only metadata, not a new source lead or duplicate
US C credit. SF1-derived totals stay25 main /1,416 plus overlay52;
no private SDK or other body is imported or retried.

Round 110 adds only two separately validated SF3-derived game
sound routines,20+40 bytes. Existing SF1-derived
`UnpauseTerrainStream`20 is freshly native-hash/MAP bound at
the second genuine call, but its source and existing barriers
are neither read, changed nor imported again. Latest SF1
`484184f8fa8e462d20127dd1612a28d7a673e247` remains regional
metadata only; SF1 main25 /1,416 plus overlay52 is unchanged.

Round 111 adds only the separately validated SF3-derived game
reverb56. New SF1 `44ec202b1fa87f518aed368b7e39087455cee64c`
publishes its own independently authored queued24, already
canonical here from Round109 and excluded BEFORE source body
selection/import/credit. Commit/file metadata is authenticated:
source `3e8203a44a284e5f2f4543104cc9170d288b60f0`, header
`5d6fc31be17e3cfc7cd309f53c8b0ee6596a7843`, batch50
`6152b0bc1d2c9691ef2023164d72e9c0fc570e7f`. No SF1 body or
private math88/SDK/stereo/master draft is read or retried.
SF1 main25 /1,416 plus overlay52 remains unchanged.

Round 113 contributes two independently authored SF2 damage-word
exchanges,16+16 bytes, not peer imports. Latest SF1 public
`44ec202b1fa87f518aed368b7e39087455cee64c` remains its own
queued24, already canonical here and excluded before body import.
New own source `src/recovered/damage_callbacks.c` and the complete60
native pair/initializer context are supplied as leads for independent
SF1 qualification, not evidence of cross-game matches or callback
types. SF1-derived25 main /1,416 plus overlay52 remains unchanged;
all private math/SDK/stereo/master holds remain unread/unretried.

Round 114 adds only own SF2 `LevelGetMenuHogHeader`12 at
`0x8002E7FC`, January `0x8002EA8C`, independently identified
from full60 with reference `LevelGetDeathLandDistance`48 before C.
The first private and identical public C return a FULL raw word,
not a validated header pointer or inferred original type/ABI.
Latest SF1 `44ec202b1fa87f518aed368b7e39087455cee64c` remains
already-canonical queued24 metadata, with no body reimport or
duplicate credit. Source `src/recovered/level_menu_hog_header.c`
is a public lead requiring separate SF1 qualification. SF1-derived
25 main /1,416 plus overlay52 and all private holds are unchanged.

Round 116 publishes only the general compiler-byte-extern tooling
adaptation, with explicit reserved `_gp` alignment and zero C credit.
Round 117 separately validates only public SF3-derived shooting52
after own complete64 native identity and all three SF2 input gates.
Latest checked SF1 `44ec202b1fa87f518aed368b7e39087455cee64c`
still supplies already-canonical queued24, excluded before body
selection, reimport or duplicate credit. SF1-derived25 main /1,416
plus overlay52 is unchanged; private math/SDK/stereo/master bodies
remain unread and unretried.

Round 118 separately validates only public SF3-derived `DamageInit`28
after fresh full60 native context/current280/594 metadata gates.
Existing SF2 callback32 supplies native full-hash/data-binding
corroboration, not another source import or credit. Latest checked
SF1 `44ec202b1fa87f518aed368b7e39087455cee64c` remains
already-canonical queued24, excluded before body selection.
SF1-derived25 main /1,416 plus overlay52 and all private
math/SDK/stereo/master bodies remain unchanged and unretried.

Round 119 separately validates only public SF3-derived timer32
after strict complete native32/current281/607 metadata gates.
No SF1 source is selected, reimported or credited. The previously
checked SF1 `44ec202b1fa87f518aed368b7e39087455cee64c`
queued24 remains canonical here and excluded before body selection.
SF1-derived25 main /1,416 plus overlay52 and all private
math/SDK/stereo/master bodies remain unchanged and unretried.

New public SF1 `7e7550940d54604260fe777badc907217dda0a3a`
supplies its own linear-parameter88 wrapper. Immutable commit/source
metadata authenticates `src/recovered/math_linear3.c`, blob
`4fce9d0dae55d77454835595c833dbe630a70b7d`. The named root is
already canonical here from Round104 at `0x80023E34`/88,
so no new body, header or guest source is read, imported or credited.
No provider body, extent, type or ABI is transferred from that lead.

Round 120 separately validates only public SF3-derived restart68
after strict complete native68/current282/621 metadata gates
and independent canonical halt12/pause actual240-vs-original164
full native hashes. No SF1 source is selected, reimported or credited.
Public `7e755094`'s linear88 remains already canonical here;
its body/header/guest source stays unread. SF1-derived25 main
/1,416 plus overlay52 and all private math/SDK/stereo bodies
remain unchanged and unretried.

Round 121 closes an own NPC12+564 native lead before C;
generic getter hits do not establish identity. Round 122
separately validates only public SF3-derived model72 after
strict complete native72/current283/638 metadata gates.
No SF1 source is selected, reimported or credited. Public
`7e755094`'s linear88 remains already canonical here, with
body/header/guest source unread. SF1-derived25 main /1,416
plus overlay52 and all private bodies remain unchanged and unretried.

Round 123 separately reconstructs own death-distance48 after
fresh full canonical-getter12/root48 native context60, both MAP
bounds, executable/MAP hashes, real GP/BSS and current284/649
prior JSON metadata gates. No SF1 body is selected or credited.
Own first ordinary CDK48 differs in branch/arm order; one unchanged
existing PSX profile matches whole48 on all three inputs privately
and identically publicly. SF1-derived25 main /1,416 plus overlay52
and all private bodies remain unchanged and unretried.

Round 124 separately validates only public SF3-derived radio68
after strict complete native120 and independent68/current285/663
metadata gates. No SF1 body is selected or credited.
First CDK68's three scheduling differences are resolved by one
unchanged existing public PSX profile, whole68 on all three inputs.
No adjoining held52 body is read/imported/retried, no farword
data contents are read, and no new types/flags/barriers/tools
are introduced. SF1-derived25 main /1,416 plus overlay52 and
all private bodies remain unchanged and unretried.

Round 125 separately validates only public SF3-derived delayed72
after fresh full192/independent72/current286/677 native gates,
including canonical radio68 hashes and Queue/self-entry bindings.
New public SF1 `60591f29473c90232a5bcb7a5f60c73a795b88d8`
square-root caller-pair source-file metadata is checked only;
names are not assumed to be aliases or matches. No math/SDK
body, guest C or header definition is read/imported/retried in
this round. SF1-derived25 main /1,416 plus overlay52 and all
private holds remain unchanged.

Round 126 independently closes the public SF1 square-root pair
before any C/header/guest-body read. Immutable60591 sourceed3d1bd/
ledgera4ba14e8 metadata, full US/prototype executable hashes,
four root48 hashes and prototypeMAPb9a37cd5 are authenticated.
Complete five-wrapper240 is unique on both native SF1 inputs;
only genuine JAL12/60/108/156/204 vary. Pair96 has two SF1 hits
(square-root and Sin/Cos pairs), generic48 four, not identities.
Full240, pair96 and generic48 each have zero hits on both actual
SF2 inputs and January, with exact names absent from SF2 MAP
and current287/prior JSON metadata. This is not a global function
absence or SDK numerical/type/ABI claim. An initial unjustified
pair96-uniqueness assertion is corrected only in the native proof
helper; masks/native bytes stay unchanged. No compiler, import,
C credit, public edit or held math/SDK retry occurs in that round.

Round 127 first reconstructs own native frame-init8 from complete64
with request-move56, strict uniqueALL3/BOTHMAP8+56/hashes/realGP/
current287/689 native metadata gates. Generic empty8 is not identity.
First ordinary private and identical public whole8 match all three
inputs with default CDK/G8/G0 and no root GP or forcing.
The authored empty void view makes no original ABI or runtime
initialization claim. No SF1 body is selected or credited;
SF1-derived totals and all private holds remain unchanged.

Round 128 imports only independently qualified public SF3
terrain-fog28 after full100/independent28 uniqueALL3/both MAP
bounds/hashes/current288/699 native-JSON/realGP/canonical fog16
and color56 whole-hash/address gates. First ordinary private
and identical public whole28 match ALL3 with existing CDK/G8/
native SDA/real GP. No SF1 body/tooling is selected or credited;
the new public SF1 access-width tooling is metadata-only,
not permission to retry mixed-GP/farword/math/SDK holds.
SF1-derived totals and all private bodies stay unchanged.

Round 129 independently qualifies only public SF3 register-level12
from full112/referenceInit100 uniqueALL3/BOTHMAP12-100/hashes/
current289/709 native-JSON/realGP gates before public body/C.
Generic12 is not identity. First ordinary private and identical
public complete12 match ALL3/existing CDK/G8/native SDA/realGP,
no retries/variants/new flags/types/qualifiers/forcing/tools.
Only full raw A0 is stored to min4 word, no original pointee/
argument/global type/bounds/ABI/runtime guarantee. No SF1
source/tooling is imported; SF1 totals and private holds stay fixed.

Round 132 independently implements SF2 compiler-size2 plus direct base
LH/LHU/SH evidence for natural halfword alignment, not SF1's `access_width`
schema. Its separate `f7bc45f4` tooling publication earns zero C;17 guards
on both hosts and all290 prior complete ELF hashes/rows/APIs/profiles/report
remain unchanged. Round 133 then first ordinarily compiles own SYSGameInit16
after full68/canonical frame64/MAP/hashes/boot/current290+725 recursive
native-JSON gates, without SF1 source or any unrelated held retry.
Private8.0809759s and identical public5.0659743s match whole16 on all three
inputs with existing CDK/native SDA/real GP. Two distinct minimum2 halfwords
are cleared; no original type/layout/count-unit/prototype/ABI promise.
After the tooling push, actual SF1 `3b9a8757` and SF3 `748a8618` heads were
checked; SF1-derived totals and all unrelated private holds remain fixed.

Round 134 resumes native-only fog-scrim20 from the deferred round131 lead.
Own full52 with NoSort32 is unique on all three SF2 inputs; both MAP20/32,
full hashes, boot GP and current291/735 recursive native-JSON gates pass
before first C. First private5.2891527s and identical public5.5932125s
whole20 match with existing CDK/G8/native SDA/real GP and size1 byte proof,
no retries/variants/new flags/types/qualifiers/barriers/tooling. Full input
word is stored, then byte1; no original type/ABI or callee-source promise.
No SF1 source is selected; its totals and all unrelated private holds stay
fixed. Both actual peer heads are refreshed after the source publication.

After the `EGSDisplayAddMovie` round, SF1 head `0351fc6` has 221 exact ledger
functions. The read-only scan finds 24 unique SF2 payload hits and no uncovered
span. Its `EGSDisplayGetHA` hit is already tracked as an SF2 core function.
The scanner now checks address, size, and bytes across both SF2 manifests, so
an existing function with a different provenance is not counted as new work.

After the three SF2 display-list add wrappers, the SF1 head is still `0351fc6`.
Its current exact ledger has 221 functions and the scan finds 24 unique SF2
payload hits, all already covered by SF2 C. No SF1 source was changed.

After the three SF2 display-list removal wrappers, SF1 is still at `0351fc6`.
Its current ledger has 221 exact functions; 24 unique SF2 payload hits are
already covered, with no uncovered match. SF1 remains read-only.

After the SF2 `EGSDisplayInit` round, SF1 head `0351fc6` still has 221 exact
ledger functions. Its 24 unique SF2 payload hits are already covered, so the
scan finds no new shared span. No SF1 file was changed.

After the first overlay matching rounds, the active SF1 continuation at
`72b4339` yielded 222 exact functions, 24 unique SF2 main-code hits, and
**zero new** hits; its source ledger was current. The separate SF1 main
checkout at `100209b` yielded 13 unique hits and zero new hits, but its
ledger source had changed since its build, so it supplies no new credit.
Both SF1 checkouts remained read-only.

After the next 780-byte SF2 overlay matching batch, SF1 continuation
`72b4339` still had 222 exact functions and 24 unique SF2 main-code hits,
with **zero new** hits. Its ledger source was current; no SF1 file was changed.

After the main sound-getter and overlay snapshot, the same SF1 checkout again
showed 222 exact functions, 24 unique SF2 main-code hits, and zero new hits.
Its ledger source had changed since its last build, so this is a read-only lead
check rather than new matching credit.

In the following retail main-code round, SF1 continuation `72b4339` again
reported 222 exact functions, 24 unique SF2 hits, and zero new hits. Its
source ledger was current; the SF1 checkout remained read-only.

One new SF2 direct-JAL target at `0x8005689C` was matched from natural C.
The January SF2 map and adjacent `SpriteSetMultiXY` identify it as
`SpriteDestroyMulti`; SF1's recovered routine has the same eight-byte target
hash and writes the `SfSpriteMulti.count` word. This confirms a shared-engine
body and informs the SF2 type view. It was already covered by the new SF2 C
when the automated SF1 scan reported zero *uncovered* hits.

The subsequent `SYSMovementInit` and signed-halfword getter round checked
SF1 continuation `27f2207` read-only: 222 exact functions, 24 unique SF2
main-code hits, and zero new uncovered hits. Its source ledger had changed
since its last build, so this check supplies no additional C credit.

After `SetNextTickAllowMsgLongText`, the same SF1 continuation still had
222 exact functions, 24 unique SF2 main-code hits, and zero uncovered hits.
Its ledger source had changed since build; no SF1 file was modified.

The new SF2 32-byte target at `0x80017E8C` aligns with the January prototype
map's `EGSAnimGetFrame` interval at `0x80017E6C`. SF1's recovered
`EGSAnimGetFrame` uses the same `SfAnim.frame` field at offset `+12`; a typed
SF2 C probe compiles exactly on retail. Its jump address relocates between
prototype and retail. This identifies another shared-engine source pattern.

After the `SpriteDestroyMulti` name and overlay batch update, SF1 continuation
`27f2207` still had 222 exact functions and 24 unique SF2 main-code hits,
with zero uncovered hits. Its source ledger was current; SF1 remained read-only.

After the `EGSAnimGetFrame` name update, the same SF1 checkout still had
222 exact functions, 24 unique SF2 main-code hits, and zero uncovered hits.
Its ledger source had changed since build; the SF1 checkout remained read-only.

After the `SetNextTickAllowMsgLongText` and current overlay source batch, SF1
continuation `27f2207` yielded 222 exact functions, 24 unique SF2 main-code
hits, and zero uncovered hits. Its source ledger had changed since its last
build. The SF1 checkout was read-only.

After the next 640-byte SF2 overlay code batch, SF1 continuation `27f2207`
still had 222 exact functions and 24 unique SF2 main-code hits, with zero
uncovered hits. Its source ledger had changed since build; SF1 stayed read-only.

After the `CheckCallback` main match and subsequent overlay batch, SF1
continuation `27f2207` had 223 exact functions and 24 unique SF2 main-code
hits, with zero uncovered hits. Its source ledger was current; SF1 was read-only.

After the adjacent `GameCameraSetScrimFlag` and `GameCameraSetScrimFR` main
matches, SF1 continuation `622fe0a` had 223 exact functions, 24 unique SF2
main-code hits, and zero uncovered hits. Its source ledger was current. SF1
remained read-only.

After the next 820-byte SF2 overlay code batch, SF1 continuation `d2801a2`
had 223 exact functions, 24 unique SF2 main-code hits, and zero uncovered
hits. Its source ledger was current; SF1 remained read-only.

After the two 28-byte SF2 main matches, SF1 continuation `d2801a2` had
223 exact functions and 24 unique SF2 main-code hits, with zero uncovered
hits. Its source ledger had changed since build; SF1 remained read-only.

After the following 820-byte SF2 overlay code batch, the SF1 continuation
`d2801a2` check again found 223 exact functions, 24 unique SF2 main-code
hits, and zero uncovered hits. SF1 stayed read-only.

After the `ResetProbTimers` main match and 1,088-byte overlay code batch,
SF1 continuation `d2801a2` had 223 exact functions, 24 unique SF2
main-code hits, and zero uncovered hits. Its source ledger had changed since
build; SF1 remained read-only.

After the `CdLastPos` main match and the next overlay batch, SF1 continuation
`d2801a2` had 226 exact functions and 24 unique SF2 main-code hits, with
zero new hits. Its source ledger was current; SF1 remained read-only.

After `SpriteFootFxTextureGet` and the following overlay batch, SF1
continuation `d2801a2` still had 226 exact functions, 24 unique SF2 main-code
hits, and zero new hits. Its source ledger was current; SF1 remained read-only.

After `NPCDisableGenerator` and the next overlay batch, SF1 continuation
`d2801a2` again had 226 exact functions, 24 unique SF2 main-code hits, and
zero new hits. Its source ledger was current; SF1 remained read-only.

Before the mission-category handoff report, SF1 continuation `4ed5220` had
226 exact functions, 24 unique SF2 main-code hits, and zero new hits. Its
source ledger was current; SF1 remained read-only.

## December 3 shared assembly round

The following are the incoming publisher's historical selected-byte/reuse
observations. The December 4 complete-allocation reconciliation retains the
six eligible assembly entries, but unregisters eight mission entries
without deleting their source. Its current mission coverage is
8,600/15,128, not full reviewed GARAGE/TRAIN2/SLUMS2 coverage.

At SF1 `d7f36da`, the reuse check found 898 exact SF1 functions, 40 unique
raw-byte hits in SF2 retail main code, and six hits not yet registered here.
The six are GTE display routines totaling 2,528 bytes. Their SF1 sources are
labeled hand-written assembly reconstructions, themselves derived from SF3,
and were independently assembled and linked at the SF2 retail addresses.
They are recorded as `main_asm`, not C decompilation. The subsequent check
against SF1 `1ec3e0a` found the same 40 unique hits and zero unregistered
hits. SF1 was read-only throughout.

After the TRAIN2, MOSCOW3, SLUMS2 and GARAGE mission-overlay C rounds,
the check against SF1 `db42044` still found 898 exact SF1 functions,
40 unique SF2 retail main-code hits and zero unregistered hits. The
per-round metadata is under ignored `local/investigation/sf1_after_*.json`.
After full reviewed GARAGE code was matched, SF1 `fbc141f` still had 898 exact
functions, 40 unique SF2 retail main-code hits and zero unregistered hits.

The check against SF1 `d30acaf` found 984 exact SF1 functions, 43 unique
SF2 retail main-code hits and zero new byte-identical hits. A masked
comparison of SF1's 60 hand-written-assembly sources then found three SF2
units that differ only in relocations. All three assemble exactly at their
SF2 addresses as assembly-only credit (1,748 bytes); see the
[core section](SF2_CORE.md#sf1-hand-written-assembly-ports-assembly-only).
The same masked comparison over all 1,045 matched SF1 functions found six
SF1 C functions in SF2 gaps (`EGSDisplayDeleteAnim`, `EGSDisplayHASetCurrentFrame`,
`EGSFrameSetRotationMatrix`, `EGSFrameSetMatrix`, `EGSGeometry_GetBoxPoints` and
`_LOSPointAlongAngleDirectionYXZ`) plus the held `VectorModulus` (R191). Their SF1
bodies compile to the exact SF2 function bytes, but none is credited: each whole
linked `.text` allocation (padded to 16 bytes) intersects a neighbouring row's
range, or a neighbour's allocation intersects it. That is not waived.
