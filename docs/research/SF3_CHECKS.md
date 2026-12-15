# SF3 reuse checks

> Historical notes. Paths and coverage reflect the work at the time. See the
> [source guide](../SOURCE_LAYOUT.md) for current modules and the
> [project overview](../../README.md) for verified results.

Run this after each SF2 matching round, alongside the SF1 check:

```sh
python tools/check_sf3_reuse.py --sf3-root path/to/SF3 \
  --out analysis/sf3_check.json
```

For a source-only peer worktree, pass `--sf3-exe path/to/SCUS_946.40`
explicitly to read the same hash-validated retail input from separate local
reference storage.

The script validates the SF3 retail executable and each named target's byte
fingerprint, then searches the SF2 retail main-code range for one aligned exact
occurrence. Its optional JSON output remains local and contains metadata and
hashes only. A new hit is a candidate until its source is reviewed and
independently compiled against SF2 retail at the SF2 address.

On November 30, 2026, SF3 commit `e5f2a64` had 56 named retail candidates.
The check found 53 unique SF2 main-code matches and
no remaining new matches after importing eleven SF3-derived C functions. This
counts byte-identical spans, including functions already reconstructed in SF2;
it does not imply that all 53 have been independently compiled here from SF3
source.

A later check of SF3 commit `d312350` found 56 unique SF2 spans and one new
candidate: `snd_GetRealMIDIStream`, 88 bytes at `0x800FDB48`. SF3's current
source for it is an unverified local draft, and an SF2 adaptation did not
compile to exact retail bytes. It remains outside the tracked matches.

A subsequent SF3 working tree check found 57 unique SF2 spans, including
`a_prim` and `AddPrim`. Both were independently compiled at their SF2 retail
addresses and now count as exact matches. An `iUseUpdateStringData` draft was
also investigated but did not reproduce the SF2 instructions.

SF3 commit `dca5f2a` now contains both primitive sources. The follow-up check
found 58 unique SF2 spans and no remaining new candidates.

SF3 commit `45735b7` adds `EGSGeometry_GetFuzzyDistancePoint2Point`. Its 148
bytes were independently compiled at the SF2 retail address and matched on
both discs. The follow-up check found 59 unique SF2 spans and no new candidates.

The next SF3 working tree check found a byte-identical 212-byte
`SpriteRecenterMulti` span. Its available C draft did not compile to exact SF2
retail bytes, so it remains outside the tracked match count.

After the three additional SF2 packet builders (`Poly3FT`, `Poly4F`, and
`Poly4G`), the read-only SF3 reference check at `45735b7` scanned 63 named
spans and found 60 unique SF2 hits. The only unimported span remains
`SpriteRecenterMulti`; it is not promoted without an exact SF2 C build.
The active SF3 peer also reported its independent adaptation of the
previous three SF2 packet builders in `499d762`. Those SF3 bodies have
different packet initialization instructions, not new exact SF2 matches.

The round-23 check after the translucent packet and NPC path helpers again
found 60 unique hits and only the unverified `SpriteRecenterMulti` span.
The active peer's `6e96b15` packet adaptations also require SF3-specific
initialization and do not supply a new exact SF2 body.

Round 24 checked the active SF3 worktree at `6e96b15` with its separate,
hash-validated retail executable. Its 71 named intervals yielded 60 unique
SF2 hits and one unimported lead, `iTextGetWindowOffsets` at `0x800A6AE0`
(156 bytes). The peer subsequently reported matching C in `4ac8236`;
this remains a lead until compiled independently against SF2 retail.

Round 25 independently compiled that `4ac8236` text-window source to all
156 SF2 bytes on both retail discs. The follow-up active-peer check at
`0c11ab6` scanned 74 named intervals, found 63 unique SF2 hits, and had no
new unimported spans. The helper is now counted as verified SF2 C.

After the round-26 camera midpoint match, the active SF3 tree at `6e50d16`
contained 85 named intervals. The check found 73 unique SF2 hits and six
new short-function leads: `snd_UnmuteMIDIChannel`, `snd_MuteMIDIChannel`,
`snd_RegisterXABlockWithLoc`, `EGSDisplayFlashlightFrame`,
`GameCameraGetPrimaryGobj`, and `GameCameraRequestCut`. They remain outside
the SF2 match count until independently compiled here.

Round 27 independently compiled all six short-function sources to 120 exact
SF2 retail bytes on both discs. All six full SF2 January named intervals
agree with those retail bodies. The updated peer check at `6e50d16` scanned
86 named intervals and found 74 unique SF2 hits; its six new leads were
precisely the six independently verified imports.
Their source was subsequently pinned on SF3 main in `4cc79cd`, which also
independently adapts SF2's round-26 camera midpoint helper.

After round 28's frozen-state, character-facing, and position helpers, SF3
main `d2cca54` supplied 87 named intervals and 74 unique SF2 hits, with no
new unimported spans. Its `Poly4FTrans` adaptation retains the SF3-specific
packet-word clear and relocated jump, rather than a new exact SF2 body.

Round 29 checks SF3 main `06fe46c`: 89 named intervals, 76 unique SF2 hits,
and two new collision setters. Their C independently matches all 28 retail
bytes on both discs after separately tracing SF2's actual GP initialization
and January global-symbol offsets. No SF3 absolute data address is reused.

Round 30 checks the SF3 working tree at `06fe46c`: 93 named intervals,
79 unique SF2 hits, and no new unimported spans. Eight newly reconstructed
short SF2 routines were shared with the peer for independent confirmation.

After round 31's timer import, the SF3 working tree at `1df6ade` supplied
100 named intervals and 83 unique SF2 hits, with no new unimported spans.
The peer's independently adapted frozen-state routine is 120 bytes, not
SF2's 104-byte body; no cross-game equality or new SF2 match is claimed.

Round 32 checks the active SF3 tree based on `fe54abc`: 101 named intervals,
83 unique SF2 hits, and no new unimported spans. Its published short-helper
adaptations change zoom-state and joystick-owner offsets where SF3 differs;
they do not replace the independently exact SF2 layouts. SF2's two new
collision sources are shared for independent peer confirmation.

Round 33 checks the active SF3 tree at `99790fc`: 103 named intervals,
83 unique SF2 hits, and no new unimported spans. Its independently confirmed
timer query binds SF3's own actual counter address; that relocated body is
not additional SF2 credit. The four new SF2 camera/input/matrix bodies are
shared as independent source leads.

Round 34 checks SF3 `04bf6ea`: 105 named intervals, 84 unique SF2 hits,
and no new unimported spans. Its independent collision-box import is
unchanged; its fake-face helper instead uses owner offset `0x120`, not
SF2's `0x108`. Neither result adds new SF2 credit. Five new SF2 CD-position
and NPC sources are shared for independent validation.

Round 35 checks SF3 main `904f5ac`: 114 named intervals,
89 unique SF2 hits, and no new unimported spans.
The peer's camera lookup uses head offset `0x14EC` instead of `0x14A0`,
and its strafe predicate uses owner offset `0xF4` instead of `0xDC`.
The matrix helpers transfer unchanged, without padding credit.
Its five CD-position/NPC imports also retain the same full SF2 body hashes.
Four new SF2 rotation/color/removal sources are shared for independent
confirmation; cross-game similarity alone adds no SF2 credit.

Round 36 checks SF3 main `db5d3f3`: 119 named intervals
and 94 unique SF2 hits, including the newly published point-sector query.
That query is now independently compiled against both
SF2 discs for 208 exact bytes, retaining its two-argument ABI and the
original SF1 source lead's attribution. No new unimported hit remains.
Two independently reconstructed SF2 checksum/geometry bodies are shared
as new peer leads.

Round 37 checks SF3 main `7c88a31`: 121 named intervals,
94 unique SF2 hits, and no new unimported raw spans. Its new table-hook
and system-initialization sources require independent SF2 data bindings;
SF3's 24-byte initialization is not SF2's 16-byte interval. Neither is
counted here. Three exact SF2 vector-plane and matrix-save sources are
shared as new independent leads.

Round 38 checks SF3 main `5074d35`: 123 named intervals,
95 unique SF2 hits, and no new unimported raw spans. Its `7c88a31`
table-hook C now independently compiles to all 24 SF2 bytes with
actual SF2 table/slot bindings, not SF3 byte identity. Its plane-distance
import is unchanged; its checksum payload bound differs and receives no
new SF2 credit. The separate SF2 16-byte `SYSGameInit` remains unpromoted:
its two separately named halfword globals require honest aligned symbol
bindings, not an invented combined object. A new exact 160-byte SF2
copied-vector modulus source is shared for independent checking.

Round 39 checks the active SF3 tree at `31f7fe5`: 129 named intervals,
98 unique SF2 hits, and no new unimported raw spans. This raw-interval
scan does not certify uncommitted source. Both pinned `feb4628`
retreat sources now compile independently to the distinct 88-byte SF2
bodies with actual SF2 globals and owner offset `0xDC`.
SF3 independently confirmed the earlier projection/matrix sources
unchanged in `31f7fe5`, but did not promote a reflection equivalent;
this adds no SF2 credit. The new exact turning predicate is shared
as an independent source lead.

Round 40 checks SF3 `b3e404a`: 131 named intervals, 98 unique SF2 main-code
hits, and no new unimported raw spans. Its new memory/terrain imports
retain their original SF1 `1e7c97e` attribution. The terrain helper's
PSX compiler and two empty memory barriers also reproduce SF2's
independently bound 20-byte interval exactly on both discs; this
matching adaptation is credited separately, without double-counting
the SF1-derived function. The new exact SF2 148-byte fast-walk-back
source is shared for independent checking.

Round 41 checks SF3 `5a205c5`: 136 named intervals, 99 unique SF2 main-code
hits, and no new unimported raw spans. Its independently published four
memory bodies agree with the previously shared inspection landmarks.
This round's six SF2 memory bodies were independently authored from
actual SF2 instructions, including its own data/boundary/BIOS bindings;
no SF3 C was imported and no peer build substitutes for the two-disc
SF2 comparisons. Both heap-reset entries are proved despite identical
bytes. The independently recovered SetHeap/GetHeap pair and the complete
memory-module source are shared for SF3's own validation.

Round 42 checks the active SF3 tree at `706b3b3`: 141 candidate intervals,
100 unique SF2 raw hits, and one new raw candidate; the scan alone
does not certify source edits. Its `snd_GetGlobalExcite` bytes occur
at SF2 `0x80104D30`, but that getter reads GP `+0x800`, a different
word (`0x8011F464`). It is not the independently named SF2 excitation
getter at `0x800F9238`, which reads GP `+0x730` (`0x8011F394`).
The anonymous SDK getter remains unpromoted; matching three instructions
does not establish cross-game global identity.
SF2's actual 40/12-byte excitation APIs were independently reconstructed
from their complete named January pair and actual callers, with no SF1
or SF3 C import. The new exact 156-byte SF2 list initializer is shared
for SF3's own layout and bound checks; SF3's reported following interval
is a different size and must not be assumed equivalent.

Round 43 checks the active SF3 tree at `a3ff45e`: 141 candidate intervals,
100 unique SF2 raw hits, and the same previously rejected getter candidate.
No new SF3 C import is credited. Four independently reconstructed SF2
list-operation bodies are shared with complete prototype/retail intervals,
actual GP bindings, observed unsigned halfword count behavior, and the
explicit G8 assembler profile required by the two insertion routines.
SF3 must independently check its own layouts, bounds, and variants.
During this round SF3 published `34481b9`, independently confirming its
164-byte initializer by adapting SF2's Round 42 source/profile. Its
910 nodes and `0xBADBADFF` value differ from SF2's 880 nodes and zero
value; neither those constants nor its data bindings are imported here.

Round 44 checks SF3 `34481b9`: 142 candidate intervals, 100 unique
SF2 raw hits, and the same rejected different-global getter. No
new SF3 C import is credited. The independent 212-byte SF2 bit copier
and two SF1-source-guided 32/84-byte music-wrapper variants are shared
with complete hashes and their actual SF2 callee bindings. The wrapper
updater uses a full word getter, signed comparisons, explicit wrapping
subtraction, and narrowing only at the setter; SF3 must independently
check its own complete intervals and API contracts.

Round 45 checks SF3 `a8fd167`: 143 candidate intervals, 101 unique
SF2 raw hits, and two new raw candidates. Its complete 64-byte
`iSniperGetHighestSetMode` is independently promoted unchanged from
that pinned source after actual two-disc C comparison, unique full
interval proof, named January identity, and three result-consuming
SF2 callers. SF2's caller substate offset is `+0x200`, not SF3's
`+0x218`. The other raw candidate is still the previously rejected
different-global getter at `0x80104D30`; no credit is added for it.
Two independent file-helper reconstructions are shared as new leads.
The follow-up check at SF3 `7589608` has 147 candidates, 101 unique
SF2 raw hits, and only the already rejected getter left new. SF3
independently promoted three of SF2's list bodies and a distinct
240-byte remover with an added membership-finder call. SF2's verified
172-byte remover has no such call; that SF3 behavior is not imported.

Round 46 checks the active SF3 tree at `7950957`: 152 candidate
intervals, 101 unique SF2 raw hits, and only the previously rejected
different-global getter left new. This is the active manifest, not
a claim that pending entries were already in that published commit.
The independent SF2 close and five-slot allocation source is shared
with complete intervals and per-global bindings; the pause helper
is external binding evidence only, not a C promotion or SF3 import.

Round 47 refreshes published SF3 `fa736ba`: its two file-helper
confirmations derive from already published SF2 Round 45, not new
SF2 imports. The 152-entry scan leaves only the known wrong-global
getter new. Own SF2 location-retry, rewind, and optional error-callback
C is shared next; exact stream-byte tests, four-byte location copying,
ten-attempt failure behavior, and original per-global identities
must be checked independently rather than inferred from the module order.

Round 48 checks the active 157-entry SF3 manifest at HEAD `d540581`,
not attributing its pending entries to that published commit. The
published allocator/close confirmation follows our Round 46 source;
the only new raw scanner hit is still the known different-global
getter. No new SF3 C import is credited. The own 404-byte SF2 read
body is shared with its actual calls, original error handling,
unsigned counts, and single zero-instruction common-result constraint.

Round 49 checks published SF3 `51deff3`, 157 entries: its three new
file routines independently confirm our Round 47 source rather than
adding SF2 imports. Only the known different-global getter remains new
in the raw scan. The own natural-C 400-byte SF2 opener is shared next,
with actual bindings, cleanup-before-callback behavior, five attempts,
and end-sector initialization rather than a guessed kind enum.

Round 50 rechecks the published 159-entry SF3 manifest at `ee14984`,
including its new independently authored Hog block/size sources.
The only new raw hit remains the unrelated getter. The two Hog
sources are queued for separate SF2 relocation/source verification,
without credit yet. The own 164-byte SF2 joystick variant following
SF1's new source lead is shared with its actual object/owner offsets,
additional turning predicate, original named interval and both-disc
C proof. No unchanged SF1/SF3 import is claimed.

Round 51 independently confirms both `ee14984` Hog C sources:
`EGSHogGetBlock` at `0x80026D28` (112 bytes) and
`EGSHogGetBlockSize` at `0x80026D98` (104 bytes). The complete
named January intervals start at `0x80026DB0` and `0x80026E20`.
Every non-jump byte agrees; the sole changed J26 instructions are
at offsets `0x3C` and `0x34`, preserving the original in-function
return targets at relative offsets `0x68` and `0x60`. These complete
relocation-aware intervals are unique in the actual SF2 main code.
Instruction offsets and jump destinations are distinct, not a
blanket jump-bit mask or a borrowed neighborhood.

The pinned source algorithm/profile is retained, adapting only the
project include and SF2's existing zero null-literal convention.
Both bodies compile exactly on both actual discs with default CDK.
The size helper retains SF3's local v1 carrier and two empty ties,
which emit no instructions; the block helper has no constraints.
The minimum header is 20 bytes, with word `0x0C` still unknown.
Both index checks compare against the **signed** count. Block
checks its output pointer; size deliberately does not, and reads
current then successor offsets before storing their unsigned
wrapping difference. No host-safe null guard is invented.

The genuine paired calls at `0x8002B444`/`0x8002B454` use a found
nonnegative ID and separate size/block stack outputs. Another
block call at `0x800AFDA8` requests index zero and consumes the
guest pointer written to an actual GP-relative word. No new GP
or data-object binding is needed by these two leaf bodies.
The prior 36-byte Hog count getter is not double-counted.

The round-end scan reads the active 161-entry SF3 tree at HEAD
`ee14984`; its pending additions are not attributed to that pin.
It still yields 101 raw unique hits and only the known unrelated
getter as a new raw hit. These two relocated Hog C matches are
established by the independent checks above, not that raw scan.

Round 52 checks SF3's published `42c4eed`, which independently
adapts the earlier SF2 Open/Read sources. Its new end-sector proof
supports the same field distinction; it adds no SF2 C or bytes.
SF2 now supplies its separately reconstructed full 248-byte fog-backed
search C, including the original uninitialized-buffer path, zero-sector
side effect, real BIOS string callees and separately bounded SDK
entry. SF3's external search proof remains its own evidence until
that source is independently compiled there.
The initial read-only scan sees 162 active entries at that HEAD,
not 162 published entries: pending additions are not attributed
to the pin. Its 101 unique raw hits still add only the unrelated getter.
The subsequent `3f746b9` pin publishes the prior 164-byte joystick
adaptation. A fresh scan again yields 101 unique hits and the same
unrelated getter; that peer confirmation adds no new SF2 C.

Round 53 independently reconstructs the SF2 Hog ID lookup,
not new SF3 source: the earlier block/size imports suggested
the module, but no sibling ID C was read or imported. The
236-byte complete body now matches both actual discs and
identifies header word `0x0C` as the relative name-table offset.
The adjacent 332-byte block-by-name source is still nonmatching,
private and uncredited. SF3's independently grounded FogOpen
lead also remains unpromoted; inspection or equal body lengths
do not establish matching C in either game.
The fresh `3f746b9` scan remains 162 active candidates, 101
unique raw hits and only the known unrelated getter as new.

Round 54 adds the independently authored 212-byte SF2 Hog name
accessor, not an imported SF3 body. The fresh scan sees the
published `25497df` search adaptation: 163 active candidates,
101 unique raw hits and only the known unrelated SDK getter.
That search confirmation adds no new SF2 credit. The new name
accessor's signed index, sequential terminator walk and observed
overlay caller are shared for independent checking. The peer's
136-byte Fog-open C remains unpromoted; no return-allocation
experiment or neighboring block-by-name draft is counted.

Round 55 keeps native sound-bank/MIDI discovery ownership in SF2
while SF3 retains its existing investigations. Only the 24-byte
loader reset and 56-byte full-word-ID linked lookup become SF2 C;
their sources and independently decoded heads are leads for SF3,
not automatic cross-game matches. The checked peer HEAD remains
`25497df`, so its unchanged cohort is not redundantly rescanned.
Nonmatching sibling bodies and the peer's Fog-open work stay
uncredited. Hosted CI overlaps the next investigation.
The peer subsequently publishes `ad929c5`, independently adapting
the prior SF2 Hog ID/name sources. Only that new pinned source
delta was inspected; it yields no additional SF2 credit. SF3
owns the 304-byte header-info reconstruction, avoiding duplicate
discovery work while consumers retain their own actual-image checks.

Round 56 independently reconstructs the common/directory/public
Hog-open family, 288/268/120 bytes, for 676 exact SF2 bytes.
SF3's `ad929c5` triage also listed the public 120-byte candidate,
but no sibling Open C was read or imported. Discovery ownership
keeps SF3's 304-byte header-info reconstruction separate while
these native sources, callee bindings and output distinctions are
shared for independent checking. Assertion-bearing regions must not
be credited with the assertion-free retail C by resemblance.
The checked peer HEAD remains `ad929c5`; no unchanged cohort
rescan or additional peer-credit assumption is made.

Round 57 consumes only the new SF3 `6a7291f` HeaderInfo source
delta. Its complete 304-byte C body independently matches SF2
`0x8002710C` on both actual discs using natural PSX, with only
include/declaration wiring. The full January `0x80027194` interval
differs at the genuine strcmp call `+0x58` and closed jumps
`+0xA0` to `+0x104` / `+0xE4` to `+0xFC`; all other bytes agree.
No sibling address is blindly transplanted.

Unsigned count, no null guards, cached names/table bases, boolean
result and RELATIVE BYTE output are preserved. Mutable header and
table are required because the first output can alias them; count
and current entries reload afterward. The final block uses the
runtime tail word minus current offset minus 2048 with wrapping
arithmetic, not a repaired or rounded size calculation. SF2's real
caller `0x800A3FC4` masks the result, checks unsigned byte capacity,
and shifts both output words right 11 before its sector operation.

The cohesive batch also independently reconstructs SF2's adjacent
92-byte directory reader, whose Read/CdPosToInt calls and runtime
trailer stores ground the separate 2048-byte view. SF3 retains
source credit for HeaderInfo; the producer is newly authored SF2
C, and existing callees/callers receive no duplicate credit.
The 332-byte named-block draft remains private: SF2's natural
do-loop gets the correct initial branch but not frame/register
allocation, complementary to SF3's reported one-edge residual.
Neither partial result is promoted or opcode-patched.

Round 58 follows the now independently verified HeaderInfo
dependency into five native streaming routines/624 bytes.
Actual Search/HeaderInfo/CdPosToInt bindings, both mapped Hog
globals, the absolute `tcOverlay` byte and six-word request
callback ABI are grounded against SF2 before publication.
The 164-byte asserted constructor is not equated wholesale
with its 64-byte release body; no allocator/caller credit is
added. Four functions are natural C, while the open wrapper
transparently uses one established empty result tie.
These are new pinned source leads for SF3's own validation,
not inferred cross-game matches or a rescan of unchanged C.

Round 59 reads only SF3's new `926c1c2` Common360 source delta.
Its captured pre-close sector/size and conditional trailer stamping
are absent from SF2's already confirmed 288-byte Common; they are
not imported by function-name similarity or added to SF2 credit.
SF3's independent confirmations of SF2's earlier sources are not
counted again. Seven new SF2 cancellation/flush/lock bodies add
804 bytes, with original/native marker differences, actual separate
SDK F/B/Sync entries, full-word mode/context checks and callback
return-delay side effects independently grounded before sharing.
The existing Unpause source remains unchanged and counted once.
The 88-byte swap and 332-byte named-block drafts stay uncredited.

Round 60 reads only the new `b12cadf` streaming-source delta:
its independent ports of SF2's earlier 624-byte batch add no SF2
credit. SF3 explicitly leaves initializer/allocator discovery here.
The two newly reconstructed native SF2 bodies add 396 bytes after
both actual discs confirm, including the actual thirty-slot/indexed
layout and original 340/native 308 assertion/lifetime distinction.
These pinned sources are new independent SF3 leads; no regional or
cross-game C match is inferred from shared names or field roles.

Round 61 adds three native text placement/update C bodies, 636 bytes,
as new independent SF3 leads. The triage overlap guard first excludes
the already credited shared Translate132, whose source and inherited
controls remain unchanged. Current January `0x800A3B90` and native
`0x800A58AC` complete intervals independently agree, but receive no
new source, import or alias credit. Place's signed alignment/next-glyph
read order, Move's empty-string first-glyph behavior and MaybeUpdate's
unsigned tick/external-call reloads are proved against SF2 itself.
The 64-byte getter stays private/nonmatching. Before publication,
the new actual `42b535c` delta is read: six source units containing
eight independently confirmed consumers of SF2's earlier control/pool
sources. They add no SF2 C credit. SF3's described 128-byte synchronous
variant adds a conditional call and Unpause; it is not an unchanged
import into the already complete, independently confirmed SF2
104-byte body. SF3 retains that stalled variant's discovery ownership.

Round 62 adds eight native window methods/1,316 bytes as independent SF3
source leads, leaving ActivateAllWindows460 private/nonmatching. All eight
complete C bodies match both actual SF2 executables and the complete named
January originals; the inline lookup and reused callees add no duplicate
credit. The new pinned `d177911` source delta is read: SF3-authored
open-with-buffer144 and close108, whose names are absent from both SF2 MAP
listings. Their fifth-word forwarding and post-Free handle reload remain
independent SF2 target/ABI leads, not accepted matches. SF3 retains its own
HOG-gap discovery; SF2 retains window-family reconstruction.

Round 63 independently imports the newly pinned `7d32c5d` SysIsPaused48
body into SF2 `0x8002BCF4`. Fresh C matches both actual retail executables
and the complete named January `0x8002BED8` body. The unsigned state test
returns fullword0 for0/5/6/9, otherwise1. Its scalar four-byte SDA view
binds independently to `0x8011EE90`, exactly existing gSystemState[0];
the original incomplete-array declaration remains for existing ABS code.
No new storage, blanket GP shift or alias C credit is introduced.

Four native neighboring control methods add268 separately attributed
bytes. Their whole parent bodies are checked; existing PauseTerrainStream
counts once, while child state/audio/text/title calls gain no standalone
credit. The other three `7d32c5d` text methods consume SF2's earlier
636-byte source and add no SF2 credit. All four revisited Hog helpers
are already canonical SF1/SF3 imports, including HeaderInfo304 from
`6a7291f`; their source remains unchanged and is not promoted twice.

Before publication, only the material new `a2f26e0` background source delta
is read. SF3's 168-byte form skips both builder and SH7 when packet word0
is nonzero, unlike the independently complete unconditional SF2 152-byte
body. Its regional mini exclusion is likewise not an SF2 behavior change.
These consumers add no SF2 source credit or inferred regional equivalence.

Round 64 reads only SF3's new `5d249d1` radar source delta. Its
independent 132-byte adaptation of SF1 `969baeb` agrees with the ABS
short-pair pattern already independently compiled here. SF2's new
radar retains SF1 attribution, not an SF3 import or inferred shared
address. The two newly native text-initializer/movie-status bodies
remain independent SF2 discoveries; SF3's consumption of earlier
system-state sources adds no duplicate SF2 credit.

Round 65 reads only the material new `d245f28` save-screen source
delta. SF3's 88-byte form reloads the same HOG-footer gate byte after
pause/push and selects two authored external targets. That conditional
dispatch is absent from the independently exact 56-byte SF2 parent
and is not imported. The other reported state consumers confer no
new SF2 credit. Native Push/Pop/IR recovery remains independently
grounded here, with the old assertion bodies and uncredited starter
table explicitly excluded.

Round 66 reads only the new source/header deltas pinned at `b753aa6`
and `56b00ed`, then authenticates/reads the new `e2fe5cd` state-stack/
IR source delta. SF3 independently consumes the SF2 initializer/getter,
state-stack/IR and SF1's HA-stop source; those bodies are already
canonical in SF2 and add no duplicate credit here. SF3's older 50-string original
initializer is explicitly distinct from its public 64-string body;
no SF2 image or cross-game equivalence is inferred from that report.
SF1 remains at the already-consumed `2bc0ef2` pin at this check.
The native SF2 stall family is independently reconstructed rather
than borrowed from these consumer changes.

Round 67 authenticates and reads only the new source/header delta at
SF3 `8c0b570`. Its IR-off52 and no-IR particle24 sources independently
match both actual SF2 inputs and their full named originals. SF2's
genuine packet-free entry is 80 bytes, not SF3's 108: removing the
absent state4/Push6 tail yields a natural PSX body that also independently
matches both actual inputs and the whole named 80-byte original.
This is an attributed source adaptation, not cross-game byte equivalence.
The model-register12 lead was excluded under the then-current canonical
label; round 71 corrects that label and independently proves the true entry.
The subsequent `1feae09` stall source/header delta is authenticated
and read: its mode12 starter and footer-selected 196-byte checker
do not replace SF2's separately exact mode11/176-byte variants.
Both selected SF3 address producers resolving to its existing cache
base is not new SF2 storage, alias or C credit.

Round 68 authenticates and reads only the two new C sources/header delta
at SF3 `55faadb`, after checking both peer heads. The 20-byte angle setter
independently matches SF2 `0x8006D4C0` using a minimum eight-byte SDA view:
two low-halfword stores followed by a full-word store. No angle units,
original allocation or additional no-IR companion credit are inferred.

The 124-byte HMD request is independently located at `0x8001A740` by its
complete named-original shape and genuine call to `0x8001A7BC`, not by
assuming it follows the existing model-register entry. Its public C
matches both actual inputs and the full named original. Mandatory
linked-state access, cached flags and all pointer/bit tests are retained;
the tested bits must already be clear and are not written. Root40/state44
are minimum views only. The animation callee and model12 lead
receive no extra C credit in that round. Both new bodies use natural PSX C without
assembly, constraints or matcher changes. SF1 remains at already-read
`f6cc2a3`; no unchanged source cohort is rescanned.

Round 69 authenticates only the new source/header deltas at SF3
`e095c90`, `c4b4205` and `20298a8`. The first two consume SF2's already
canonical cache/pause and close/script sources and confer no duplicate
credit. The new life/color88 independently matches both actual SF2
inputs at `0x8006D4EC` and the complete named January original at
`0x8006C910`, with the existing natural PSX/G8/SDA profile.

Its camera LHU +6 bit `0x10`, pre-store flag read, nonnegative signed
RGB sum, full non-IR color and both trailing clears are retained.
The canonical incomplete camera address and four NoIR word bindings
are reused; no sniper/weapon guard, original array layout or new storage
is inferred. SF3's source credit is distinct from SF1's public RGB-sum
lead and unconsumed private implementation. SF1's new `38635ff` model12
was excluded under the then-current model label (corrected in round 71).
Both actual peer heads are checked; unchanged
cohorts and the peers' ongoing discoveries are not rescanned.

Round 70 authenticates only the new source/header delta at SF3 `69255b9`.
The 40-byte direction reset independently matches SF2 `0x8006D68C`
and named January `0x8006CAB0`, then both complete actual-disc C checks.
The full-shape search relocates genuine GP and absolute LUI/SW operands,
not arbitrary stores or function boundaries; native identity is not
assumed from adjacency. All five stores remain full words, using two
SDA scalars and an incomplete minimum twelve-byte array view.

SF2's 328-byte color-to-direction gap is not equated with SF3's
196-byte gap. Those masked/fade helpers remain reference-only here;
no peer private source, extra C or whole-image absence is inferred.
The new native 796-byte message producer is independently authored,
not imported from SF3's previously external-only reference. SF1's
`165a2c3` region-only delta has no new C/header source to import.

Round 71 authenticates only the new Copy300/Change452 source and required
header delta at SF3 `20e211d`. Both functions are already independently
canonical SF2 C: SF3's extra context-selected fog argument and different
level thresholds do not replace SF2's exact 436-byte level routine.
No duplicate import or unchanged-cohort scan is performed.

The old SF2 `0x80019840` model label is corrected to the callback setter.
The true model12 at `0x8001A734` is independently proved using mapped
data owners and the full model/request136 context, retaining the own
round-30 assignment body and adding only 12 native bytes. Earlier model
lead exclusions above used the wrong canonical label; they did not
establish that identity. SF3's separately established model entry is
unaffected, and no new SF3 C credit is taken. SF1's actual head remains
`165a2c3`, with no new source delta.

Rounds 72-73 authenticate only the new Post796 source at `cff560c` and
corrected callback12 source at `9ebcdd3`, plus required declaration
deltas. Both functions are already canonical in SF2 and are excluded
before matching. SF3 retains a full-word Post API with byte-truncated
locals; that observation is not a new SF2 routine or silent API change.
Its callback initializer offset is independently `+0xD4`, not blindly
SF2's `+0xD8`, reinforcing the need for local role validation.
No unchanged cohort is rescanned. The new SF2 debug12, clock52 and
relocation68 bodies are own reconstructions; the private initializer712
timebox and referenced services/stubs receive zero additional credit.
Round 73 also authenticates the new sort-offset112 source/header delta
at `87c0cb5`. Its SF2 counterpart is queued for independent validation,
not credited here; the January132 reference's additional byte guard
precludes assuming whole-C equivalence from the SF3 native interval.

Round 74 independently confirms the full SF3 `87c0cb5` source body at
SF2 `0x800197D0`/112 with first natural PSX/G8/defaultG0 C on both actual
inputs. It ends immediately before the canonical callback at `0x80019840`;
the preceding return, eight main-code calls, full CFG and reused canonical
camera owner corroborate the entry. January132's additional byte guard
is explicitly non-equivalent; no public original-C match is claimed.
The bit24 early signed shift remains unadjusted, while the other two
signed offset paths retain conditional subtract20/signed16 wrap under
the global camera's bit40. No new camera alias/storage or neighbor C is
added. The newly authenticated `3d82a19` point-source160 delta is queued
for the next bounded round without automatic credit. SF1's new `f73e24b`
coordinate112 is separately attributed after independent SF2 validation.

Round 75 resolves the queued `3d82a19` point-source160 source. Both final
public bodies independently match both actual inputs and both complete
named January originals with first natural PSX/SDA. Known params and
flashlight boundaries, full call shapes, canonical native Add100/Remove172
and the mapped head owner corroborate the interval, not GP+0x40 alone.
On preserves the combined negative guard and returns one even after an
Add result of zero; Off removes before clearing the node. Separate
minimum head4/light8 access views allocate nothing or assert capacities.
The source's retained SF1 algorithm attribution is not an SF1 C import.

Only the three newly published helper-source/header deltas at `3beee39`
are authenticated next. All are already canonical SF2 routines, so they
are excluded before compiler work. SF3's genuine relocation count133
does not replace SF2's independently verified132 or establish January
whole-C equivalence; its distinct debug-call bracket/adjacency likewise
does not alter SF2's local evidence. No unchanged cohort or duplicate
helper credit is added.

Round 76 authenticates only the new coordinate source/header delta at
SF3 `88a8de7`. Its coordinate112 is already canonical in SF2 from the
direct SF1 `f73e24b` adaptation, so it is excluded before compiler work
with no duplicate import or source-attribution change. The independently
checked zero-filled file table snapshots do not establish runtime identity
contents or immutability. SF3's reported private SetDrawTPage timebox is not
a public C certificate. The new SF2 device wrappers20/48 are own
reconstructions, not SF3 reuse; the verified SF3-derived count remains 42.

Round 77 authenticates only SF3 `de8745a`'s newly published device-wrapper
source/header delta. Both functions are already canonical own SF2 work from
round76 and are excluded before compiler work, without duplicate credit.
SF3's independent data owner and genuine initializer caller do not replace
SF2's local evidence. Its private SDK coordinate/TPage timeboxes are not
imported or treated as certificates. The new SF2 callback finder136/setter168
are own native matches, while unset152/modulus132 remain private nonmatches.

Round 78 authenticates only the new source/header deltas at SF3 `a8329ff`
and `878bd4f`. The latter's finder136/setter168 are already canonical own
SF2 work and are not imported or counted again. The former's four graphics
controls132 are new source leads queued for independent SF2 owner,
whole-function and compiler validation; no automatic C credit is taken.
SF1's unverified setter-algorithm attribution in that source is not an SF1
C certificate. The new SF2 tangent100 is own work, not SF3 reuse.

Round 79 independently adapts only SF3 `a8329ff`'s pinned
`graphics_controls.c` blob `06ea686a9a7144c5f1d19aa0187cfe115849c125`.
SetColorMode44/GetColorMode20/SetResolution36/GetResolution32 match
both actual SF2 inputs at `0x80021780`/`0x800217AC`/`0x800217C0`/
`0x800217E4`, and every complete named January counterpart at
`0x800210DC`/`0x80021108`/`0x8002111C`/`0x80021140`.
All four names and intervals were excluded against both ledgers before
compilation. The initial private link omitted the already-canonical
`_gp` binding and failed before byte comparison. Correcting only that
binding gives all eight complete original/actual C compilations exact
with unchanged first source and existing default CDK/G8/SDA profile.
There is no claim of an error-free first attempt, new compiler/assembler
flags, assembly, constraints, volatile access, barrier or padding.

The complete 132-byte control group has one native relocated-shape hit,
not an unsupported tiny-getter uniqueness claim. Both named MAP orders,
six coherent accesses and full genuine `ReInit`220 at actual
`0x800215EC` / January `0x80020F48` independently establish the data
owners. Current width/height are `0x8011F50E`/`0x8011F510`, via an aligned
minimum-six-byte view at `0x8011F50C` with untouched opaque prefix.
Color is the separate full word `0x8011EDC0`. No storage, full state
type, capacity or original formal ABI is inferred.

SetColorMode passes signed16 current dimensions and the full mode;
SetResolution passes both full input words and current full color.
Both forward the genuine callee's full word. GetColorMode writes the
full color to mandatory output and returns zero. GetResolution preserves
ordered LHU/SH/LHU/SH and zero return with ordinary mutable reads.
The full ReInit reference corroborates these owners and full V0 zero;
its three genuine SDK/clear-screen calls and two absolute position
stores are binding evidence only, not additional C. `gScreenOffset`
is a halfword pair and `POSITION` is four bytes before `GsDISPENV`,
not an assumed member. No extra alias or layout is added.

All 240 previous rows/C bodies and original APIs remain unchanged;
the own 173-function ledger is untouched. Only these four add132 bytes,
taking verified SF3-derived C to 46 functions / 3,684 main bytes.
SF3 `31b82fd`'s newly authenticated frame-node32 source/header delta
is a separate queued lead, not a match. Its private ReInit attempt is
not imported, reconstructed or credited here.

Round 80 independently adapts only SF3 `31b82fd`'s public
`frame_update_node.c` blob `043dc1cbf957789e6fbe358f4f23df4592397b19`.
Its complete32 C matches both actual inputs at `0x80024470` and the
complete named January `0x800241B8` with unchanged first natural
default CDK/G8/G0 source. The name and interval were excluded against
both ledgers before compilation.

Identity is not generic JAL-wrapper matching or a fixed address shift.
The entire316 helper has one relocated-shape hit at `0x80023EC4`,
corresponding to named January `0x80023C0C`. Its three closed J targets
are +292/+292/+208, with genuine recursion and a genuine CompMatrixLV
call. The latter's byte-identical mapped592 SDK context independently
corroborates its entry; no SDK function boundary or C is inferred.
The complete wrapper is unique with that real helper operand.
Only the existing frame pointer is forwarded, including zero, and the
full returned word is preserved. No guard, status filtering, argument
or return narrowing, full frame layout, helper C or original formal
ABI is introduced.

All244 previous C bodies and byte credits remain unchanged, and all71
previous shared rows are preserved. One own tangent metadata subrecord
is explicitly corrected after independently checking SF3's boundary
lead: FIXDiv's mapped184 context is closed division148 plus separate
unnamed36, not one184-byte function. No source, binding or count changes
follow from that correction. The newly authenticated SF3 `8a29b6f`
tangent100 source/header is already canonical and is not imported,
recompiled as a new candidate or credited again. No private SDK
timebox source is consumed.

Round 81 adds no C. Round 82 authenticates only SF3 `d6705ce`'s new public
`frame_rotate_local_yxz.c`, blob
`65c0dad945e6223bde210f4e25a67b17b9ac30af`, and its required header delta.
The local36 wrapper is queued for separate native SF2 grounding, not
automatically imported or credited. The peer's held parent60 and other
private timeboxes are not read or reconstructed. No unchanged source
cohort is rescanned.

The two newly verified matrix136/184 functions are own SF2 C, not a peer
import. Genuine SDK `TransposeMatrix`64 was already canonical own source
and is reused without changing its byte-pointer API or adding credit;
`ApplyMatrixLV`'s identical mapped352 context is call/12-byte-vector
footprint evidence only, not extra SDK C. All forty-seven SF3-derived
rows, source bodies and APIs remain unchanged and counted once.

Round 83 adapts only authenticated SF3 `d6705ce`
`frame_rotate_local_yxz.c` blob
`65c0dad945e6223bde210f4e25a67b17b9ac30af` and required declarations from
authenticated header blob `08c78944c0a6b65ab9ca7be0d0d38422594005b2`.
The include is the only C-body change. The complete36-byte function
matches native `0x800248A8` on both actual inputs and whole named January
`0x800245F0` under the initial unchanged natural CDK/G8/G0 profile.
The name and interval are excluded against both ledgers before compilation.

Identity is not generic wrapper matching or an address shift.
The entire `EGSFrameRotateYXZ`224 at actual `0x800247C8` / January
`0x80024510` has one complete relocated shape. Its six genuine call
operands independently lead to full `GetRotationMatrix`500,
`SetRotationMatrix`792 and `RotationMatrixOrthonormalize`104 references
and mapped SDK `memset`16, `RotMatrixYXZ`656 and `MulMatrix0`272 contexts.
The complete wrapper has one hit only after binding that real helper.
No helper or SDK interval becomes new C or an inferred SDK function boundary.

The strict J-only preflight correctly finds no Get500 or SDK656 hit.
The complete Get500 differs only in genuine calls/jumps and nine decoded
LHU addresses into the named engine identity view, January `0x8010A300`
to actual `0x8010C3B4`, at the same halfword offsets0..16.
This is distinct from SDK `GsIDMATRIX`; no identity contents, immutability,
runtime value or allocation is inferred. SDK656 differs only in closed
relative jumps and six indexed LW table-base operands, named
`rcossin_tbl` January `0x801158F0` to actual `0x80117D98`.
Those exact instruction/data roles are checked independently on both
actual inputs; no arbitrary masking or C-matcher policy changes are made.

The existing frame pointer is passed twice without dereferencing any
fields; the full opaque rotation pointer and full returned word are
preserved. There is no guard, status filtering, units, rotation layout,
return/argument narrowing or original formal ABI claim. No new assembly,
constraints, volatile, barriers, padding or flags are introduced.
All247 prior records/C bodies/APIs and the entire own175 ledger remain
unchanged. Only36 adds credit, now48 SF3-derived routines /3,752 main bytes.
SF3 `3c569cf`'s two newly authenticated public orientation/local-Z bodies
and required header delta are queued for separate native validation, not
automatic C; held parent60/private SDK sources remain untouched.

Round 84 adapts only SF3 `3c569cf`'s public `frame_get_orientation.c`
blob `9c5deef91da2ff9850b2c46088b7432e21ac1a60` and
`frame_get_local_z.c` blob `788009fa02ffe037826ea1d2aa1975ae41db632d`,
with required authenticated header `af34cc2ca96a4a7d19f4fec8db5cc4c6b106be07`.
Source changes are the include and minimum-view type identifiers only:
the existing12-byte `SfVector3Words12` is reused, and a bounded32-byte
rotation view exposes only the observed halfwords and translation words.
The older opaque matrix view and every existing API stay unchanged.

The two complete80-byte functions are independently unique at actual
`0x80024FB4` / January `0x80024CFC` and actual `0x80025238` /
January `0x80024F80`, with both-order named map boundaries and genuine
provider500 operands verified BEFORE compilation. The previously grounded
full provider500 is rechecked on both actual inputs and the complete
original; its real SW+28 proves the32-byte local, not stack-padding guesses.
The actual readers use signed LH+4/+10/+16 and three full output
SW+0/+4/+8, supporting the existing real12-byte output rather than a
fourth vector component. Orientation forwards the FULL provider word;
local-Z ignores it and returns zero. Neither gains guards, status filtering,
units, Euler-angle semantics, original full layouts or a success guarantee.

Both first mechanically adapted public bodies match both actual inputs
and their complete named January originals under unchanged natural
CDK/G8/G0. No assembly, constraints, volatile, barriers, padding, profile
grid, flags, ABI forcing or matcher changes are introduced.
All248 previous rows/C bodies/APIs and the entire own175 ledger remain
unchanged. Provider500 remains reference-only, canonical transpose64 is
counted once, and corrected SDK148+36 metadata is retained. SF3's pinned
SF1 native ancestry is credited without reading a guest/volatile adapter
or adding duplicate SF1 credit. Only160 adds SF3 C, now50 functions /3,912 bytes.

The newer SF3 `d1db642` path/blob metadata is authenticated without reading
its matrix bodies: both complete routines are already canonical own SF2
`975e86a`, excluded BEFORE any compiler/import or duplicate count.
SF1 `e4a31f7` has no new native/header source to import. No unchanged
cohort or private parent/SDK source is consumed.

Round 85 rechecks actual SF3 `d1db642`, unchanged. Its own matrix320
imports remain canonical SF2 exclusions, not new source to consume.
The peer's stopped provider500 and X/Y-axis preflights add no public C;
their private drafts are neither read nor retried. No X/Y name is
invented from the absent SF2 map entries.

The new own SF2 point144/vector88 callers independently use DISTINCT
point-matrix324 and rotation-matrix500 providers. Their initial plain
public C matches both actual inputs and whole named originals; no peer
transform source, provider implementation or additional shared C is
imported. Existing SF3-derived50 functions /3,912 bytes remain unchanged.

SF3's SDK boundary lead is independently checked on BOTH SF2 actual
inputs and the January original: identical mapped `MulMatrix0`272
contains a closed268-byte entry (full output-pointer move+256, JR+260,
delay NOP+264) followed by an unreachable4-byte alignment NOP+268.
The old public272 metadata was already explicitly mapped SDK CONTEXT,
not inferred function-boundary or C credit; no counts or match intervals
change. The point provider's mapped SDK `CompMatrixLV`592 likewise
stays reference-only without an inferred single-function boundary.

Round 88 adds only an independently authored SF2 position getter300,
not shared C. All50 SF3-derived routines /3,912 bytes and APIs remain
unchanged. SF3's new public `87a0a93` LocalAxes176 source blob
`cfb87b0ad55f06505127232b56f60bc43d184610` and required header
`55b55d2bb3bab31e12a1fd31c95ee35979b9ab7e` are authenticated as a
future lead, not imported or counted here. Its five-argument native
call evidence and full provider context require independent SF2 checks.
Only the new public source/header delta is read; no unchanged cohort,
guest adapter or private provider/parent/SDK draft is consumed.

Round 89 adapts ONLY that public `87a0a93` LocalAxes176 source/header
delta. Include and existing minimum-view identifiers are the only
source changes. The complete named January `0x80024FD0`/176 interval
has one full retail counterpart at `0x80025288`; its genuine call binds
the independently rechecked complete500 provider at `0x80024490`.
The entire provider context, not a generic wrapper or fixed shift,
establishes the role. Its SW+28 requires a minimum32-byte local; all
existing frame/matrix/vector views remain unchanged.

The complete `iCameraScale`260 caller is independently unique at
actual `0x800310F4` / January `0x800313F4`, with the fixed
`0x4BDA12F7` literal retained, not masked. All real calls are bound:
getter176, unchanged mapped fixed-multiply context and genuine
setter136 at actual `0x80025338` / January `0x80025080`. Setter's
relocated call is explicitly tied to the independently rechecked
full792 provider, not treated as an identical-byte SDK context.
There are no arbitrary relocation masks or new matcher policies.

BEFORE C, the caller's SP+56 pointer is followed through SW at SP+16
into the actual getter: SP delta-64 and LW at SP+80 recover that same
incoming fifth FULL pointer word, then its three output stores use
offsets0/4/8. This proves native five-argument dataflow independently,
not from a guest variable named `a9`, host adaptation or guessed ABI.
Camera temporary spacing does not establish a16-byte vector or padding.

The getter ignores the provider result and writes signed halfword
groups0/6/12 THEN2/8/14 THEN4/10/16 as ordered FULL word groups
X/Y/Z to three mandatory minimum12-byte outputs, then returns zero.
No guards, success guarantee, units, normalization or original complete
layout/allocation/formal ABI is added. The existing local-Z80 stays
canonical and counted once; caller260, setter136, providers500/792
and SDK context gain no C credit.

FIRST mechanically adapted public C matches both actual inputs and
the whole named original under unchanged default CDK/G8/G0.
Only176 adds SF3 credit, now51 functions /4,088 main bytes. All253
previous rows/bodies/APIs and the entire own178 ledger stay unchanged.
No new types, assembly, qualifiers, barriers, constraints, padding,
flags, ABI forcing, private drafts or matcher changes are used.

Round 91 checks public SF3 `82b44dc`, whose new position300 source
and required header blobs are authenticated as metadata only.
That entry explicitly attributes SF2 `f6440ba`; the complete getter
is already canonical own SF2 C and is excluded before body import
or compiler work. Earlier point/vector232 and LocalAxes176 stay
canonical and counted once. The new SDK `SetDrawMove`96 is an own
SF2 reconstruction from its complete named original and actual
bytes, not an SF3 import or retry of private SDK/frame drafts.
All51 SF3-derived functions /4,088 bytes and APIs stay unchanged.

Round 92 consumes ONLY newly public SF3 `53dc410`'s complete
`src/recovered/frame_set_position.c`, Git blob
`1324a5e33de92e8fb21912162739123e412cbbee`, and required public header
blob `78dc1460cd517236462a0c82aafb686ef1522710`.
SF2 independently locates the whole204-byte entry at `0x80025130`,
named January `0x80024E78`, with exactly one complete aligned shape
hit. Only real JAL/J address fields are normalized, then every
destination is bound: two calls to canonical own point144 at actual
`0x80025620` / January `0x80025368`, and internal J116->180.
The entire144-byte callee is independently rehashed on both actuals
and the complete original before C; it receives no duplicate credit.

The three full native pointer words are frame, relative and position.
For a nonzero frame.node32, the actual call forwards input/relative/
current node.parent32 and a minimum12-byte local at SP+16. The
returned local Y is negated modulo32, then frame.node is RELOADED
before EACH word20/24/28 store and byte44=1. It is not cached or
rechecked after the call or earlier stores. For zero node, the call
uses parent0 and a distinct minimum12-byte local at SP+32, negates
Y and writes frame20/24/28. Both paths preserve the FULL point
result; writes are NOT gated on status. No null-frame guard, snapshot,
new success guarantee, flag interpretation or portable overlap claim
is added. Existing views are reused, but the node's accessed minimum
is45 bytes, not a claim that the original node type/allocation is48
bytes. The two real12-byte producer/output objects are not16-byte
vectors or initialized gap padding.

Only include, existing view identifiers and matching translation
member paths change, checked by complete source-string equality.
FIRST private and identical FIRST public C match the full actual
entry and whole named January original under unchanged default
CDK/G8/G0; the native ELF is independently compared with both
actual inputs. Only204 adds SF3 credit, now52 functions /4,292
main bytes. All255 old rows, bodies and APIs, own179 entries and
SDK draw-move96 stay unchanged. No new types, assembly, constraints,
code-generation qualifiers, barriers, padding, flags, ABI forcing,
matcher changes or private frame/SDK drafts are used.

Rounds 93-94 authenticate SF3 `ca88872`'s new draw-move source/header
metadata `383db8c4`/`cc7db576`. Its96-byte SDK routine is already
canonical own SF2 C and is excluded before body import or compilation.
The private SF3 parent60 and offset64/unnamed-helper28 nonmatches
remain reference-only; no private bodies are read or retried.
SF2's independent area128 and previously documented sound-query
nonmatches remain private and uncredited. Only own voice-pointer28
adds C, grounded through SF2's complete original/actual SDK entries
and mapped array owner, without new types or peer source. All52
SF3-derived records, bodies, APIs and byte credits stay unchanged.
New public `97ceb08` video-mode source/header metadata
`b942c1d0`/`8eed8a6e` is authenticated and queued for independent
SF2 grounding in the next round, not automatic C credit. Its reported
16-byte closed entry versus28-byte mapped span is a boundary lead,
not permission to count the trailing12 bytes or generic getter hits.

Round 95 independently verifies the newly public `97ceb08`
`video_mode.c` source/blob `b942c1d0` and required header `8eed8a6e`.
BEFORE reading that C, both original MAP orders name adjacent
`SetVideoMode`20 / `GetVideoMode`28 intervals at January
`0x800F4134` / `0x800F4148`. The setter20 plus closed getter16
form a unique whole36-byte context in January and both actual
inputs (setter `0x800F6214`, getter `0x800F6228`).
THREE real LUI+LW/SW pairs independently co-bind the anonymous
mutable word at January `0x8011AA90` / actual `0x8011CF38`;
all other words match exactly, with no matching-policy changes.
The generic getter shape alone has2 January /3 actual hits and
is NOT identity evidence. All four getter instructions are reachable:
JR8 and NOP12 close16 bytes. The next12 zero NOPs are unreachable
context, EXCLUDED from C despite each28-byte MAP span.

Only the include path changes, verified by whole-source equality;
the exact mutable extern and function declarations are reused.
FIRST private and identical FIRST public C reproduce the complete
actual16 and whole January16 under unchanged default CDK/G8/G0;
the actual ELF is independently compared with both actual inputs.
The function returns the FULL mutable32-bit word, not a normalized
mode or success status. Authored `sf_video_mode_word` is only a
minimum4 address-bound view, not an official SDK global name,
owner, original type, allocation, initial value, mode enum or host ABI.
There is no data emission, const/volatile addition, setter API/C,
private SF3 setter source, new type, flag, assembly, constraint,
barrier, padding or ABI forcing. Only16 adds SF3 credit, now53
functions /4,308 main bytes. All257 previous rows, bodies, APIs
and the complete own180 ledger /21,280 bytes stay unchanged.
New SF3 `89e55b0` voice-pointer source/header metadata
`b2c5010d`/`f52dbcad` is authenticated; this28-byte routine is already
canonical own SF2 C and is excluded before body import or compilation.

Round 96 adds only independently reconstructed own SF2
`snd_InitVoiceAllocator`72. Its whole actual/January native grounding,
eight named GP-word bindings and first-C proofs do not import SF3
source. Public `89e55b0` voice-pointer28 remains canonical and
excluded before body import or compilation; video-getter16 remains
credited once. SF3's private GetDispEnv52 nonmatch is a reference-only
report, not a source import or retry. All53 SF3-derived rows, bodies,
APIs and4,308 main bytes, and the complete shared78 ledger, stay unchanged.

Rounds 97-98 add no SF3 imports. The own lock48 timebox remains
private/nonmatching; only own `snd_GetTick`12 receives C credit
after the complete native handler496/getter12 context is independently
grounded. All53 SF3-derived records, bodies, APIs and4,308 main bytes
remain unchanged. New public `dbe5e4d` arccos80 source/header metadata
`9d1685f8`/`801d2088` is authenticated only and queued for independent
SF2 native preflight, not read or compiled as C and not automatic credit.

Round 99 independently imports public SF3 `dbe5e4d`
`math_arccos.c`/blob `9d1685f8` and the required declaration from
header `801d2088`. BEFORE reading the C, whole80 is uniquely located
at actual `0x800295D4` / named January `0x800295C8` in all three
inputs, with only genuine JAL40/52 fields relocated. An early guessed
SP-delay epilogue assertion refuses before C; actual SP68/JR72/NOP76
is re-read and strictly verified, without any matcher-policy change.
All20 native instructions are reachable.

Both real SDK targets are independently qualified as whole unique
closed entries in all three inputs. SquareRoot12 actual `0x800F6434`
/ January `0x800F4394` is148 closed bytes, not its160-byte MAP span.
Its LUI92 / indexed ADDU96 / signed LH100 binds original `SQRT`
base `0x8011B33C` to actual `0x8011D4D4`.
Ratan2 actual `0x800F02AC` / January `0x800EE2C0` is372 closed
bytes, not384; two genuine indexed signed-LH carrier chains bind
original `ratan_tbl` `0x80114EF0` to actual `0x80117088`.
Three real SDK J destinations retain their exact in-span offsets.
Each mapped span's12 following zero NOPs is unreachable and EXCLUDED.
SDK bodies, tables and their type, extent, owner, contents, allocation
and padding receive no C or data credit.

Only the source include path changes, verified by whole-source
equality. The existing identical signed-wide/low-word product macro
is reused unchanged. The two typed SDK externs already present in
the public C, plus its public-header root prototype, are made
available to SF2's selected-body extractor; no unrelated header
or private source is imported and no new type or macro is added.
FIRST private and identical FIRST public C reproduce the complete80
on both actual inputs and the whole January original under unchanged
default CDK/G8/G0.

Preserve the FULL signed input, signed MULT low32, SIGNED division
by4096 toward zero, subtraction from4096, genuine SDK sqrt call,
then ratan2 with the FULL sqrt result and original FULL input.
Negative low products require the native4095 correction before
SRA12, not a naive arithmetic shift. The existing wide product and
unsigned-low cast avoid signed-product overflow UB. There is no
invented guard, clamp, domain, angle unit, status, original formal
ABI or extra SDK/table claim. All260 previous rows, bodies, APIs
and the complete own182 ledger /21,364 bytes stay unchanged.
Only80 adds SF3 credit: now54 main functions /4,388 bytes.

Rounds 100-102 add no SF3 imports. SDK unlock80 and rate88 remain
private/nonmatching; only own `snd_GetXAPos`12 receives new C
credit after its entire native68-byte context, exact canonical
GetTick call, both original MAP orders and real startup GP/data
roles are independently qualified on all three inputs. FIRST
ordinary private and identical FIRST public C match the full12
on both actual inputs and the whole January original.

New public SF3 `b5d6e0e` source `00daeb122403e8de16fab8e20f3741663f449a11`
and header `2e014a80de01d41157952b30419e50e53ecdd9bd` are
authenticated as commit metadata only: its allocator72 is already
canonical own SF2 round96, so it is excluded before body import
or compilation. Public SF3 arccos80 is already consumed once in
round99. All54 SF3-derived rows, bodies, APIs and byte credits
remain unchanged; no private peer drafts are read or retried.

While round102's frozen full rebuild runs, public SF3 `c583c80`
adds its independent adaptation of own SF2 round98's getter12.
Source `7e67e5fd0af54dcdc88b20fe15182a1b449b68e0` and header
`ad11eb3dcd3fdbfd0fec441a891095796312c410` are authenticated
as commit metadata only; `snd_GetTick` is already canonical here
and excluded before body import or compilation. No SF3 credit
or source is added for either already canonical SDK routine.

Round 103 adds only own SF2's transfer predicate12, not an SF3 import.
Its full336-byte native entry/data context is qualified independently
before the first private and identical public C proofs on both
actual inputs and the whole January original. All54 SF3-derived
records, bodies, APIs and byte credits remain unchanged.

On the explicitly reconciled sanitized peer history, `4c1435d`
authenticates the new linear-parameter wrapper's source
`0f2f45f447d0d35f7a2846d5a2a4454c7852b09b` and header
`cf2f1ef40329be6c217f2ce76c34f2545fa9530d` as commit metadata
only. Its name is not currently canonical here; independent SF2
entry/provider/helper qualification is queued before any body
import or compilation, with no automatic C credit. The peer's
private scale-helper104 nonmatch is received as native-reference
information only and is not read or retried.

New sanitized public `ae7a531` source
`eea9e25605ed48a1626a536898d97e763bdbec1c` / header
`3a386218f3c6c793babae7ee5d9b96265041aaf8` is authenticated
as metadata only: its XA getter12 is already canonical own SF2
round102 and excluded before body import or compilation.

Round 104 resolves only the linear-wrapper lead above. The whole
native88 /1772 /104 functions are independently unique on both
actual inputs and the complete named January original, with both
MAP orders, hashes, canonical addresses and held scalar intervals
checked before reading the authenticated public4c source body.
The source is adapted only by its include path; FIRST private
and identical FIRST public C match the full88 on all three inputs
with default CDK/G8/G0 and no variants or forcing.

Four16-byte-stride records read only words0/4/8 require minimum60
input bytes; indexed accesses do not form an unused pointer past
that bound. All twelve words are transposed into local48 before
any output writes. The full output pointer is forwarded to the
native provider's six-word/minimum24 result, and the full return
is preserved. No original vector16, padding, fraction type, units,
status or formal ABI is inferred. Only88 adds shared C:55 SF3
main functions /4,476 bytes, with own184 /21,388 unchanged.
Native1772 and104 remain references. The private C bodies of the
exact round81 scale104 and adjacent limiter56 are not read or
retried. All263 prior C rows, bodies and APIs remain unchanged.

New sanitized peer `24270d0` transfer predicate12 is already
canonical own SF2 round103. Source `69c915369b453efcdee8cf1cfcc380fc99e469e8`
and header `9ad78cd2d87f0015c525eea83cbefa6673ba0829` are
authenticated as commit metadata only, excluded before body
import or compilation; no duplicate transfer-state credit is taken.

Round 105 adds only the separately scoped SF1-derived XA query32.
New SF3 `60ba764f07510b66b52dd0b7ec44d9847d4c3773` independently
publishes the same named wrapper; its source
`d5cb54ebf31605c4a581649377d5a3010f25e0b5`, header
`889fee9df6a974a3421c12654c12608b4514575a` and shared ledger
`d00a6bef14d9a9c3a36d1797b2e1709dab3afc67` are authenticated
as commit/file metadata only. Our already independently confirmed
whole32 is canonical before any SF3 definition extraction or C;
no duplicate source import or credit is taken. SF3-derived totals
stay55 main functions /4,476 bytes, and all private math, SDK,
frame and GPU holds remain stopped.

Round 106 resolves only the new MIDI-pause lead from sanitized
`5ddd0d7ae6971dbc09af1e03a58a72c562265689`. Source
`d929cdf5b94f321cd61c76188e3a6da5c96e7f50`, header
`81e4d3506d169eb9fb3740597b39c36ff8d98691` and ledger
`61bbaf32c5911cd7cc21b01e3e9cbdcc06838ee1` are authenticated.
BEFORE reading the two eligible definitions, full324 at actual
`0x800FDC54` / January `0x800FB5C8` is unique on all three inputs.
Both original MAP orders give296/16/12. Eight real GP fields,
five JAL fields, closed J88 to156 and the fresh canonical voice28
at real JAL172 are checked; other callees remain address fields,
not independent identity or ABI/C claims. The generic pair28
has two unqualified hits per input, never a unique-function claim.
Canonical and471 prior private JSON metadata interval checks
exclude the roots without reading held Lock/Unlock or other C.

Own MAP `gPauseMIDIPlayback` at `0x8011D2EC` co-binds actual
`0x8011F444` through three parent and two new full-word stores.
It is a minimum4 unsigned view, not an original SDK C type,
boolean, owner, contents, status, units or formal ABI. Real
startup GP and the BSS loop are freshly checked: the word is
before BSS, so no zero-initialization claim follows. Include and
word identifier are the only source adaptations; its extern is
mirrored for the existing extractor's proper types. FIRST ordinary
private and identical FIRST public C match both whole16/12 on
both actual inputs and the complete named original using default
CDK/G8 and the existing native SDA profile, without variants,
forcing, new types or tools. Only28 receives new C credit:
57 SF3 main functions /4,504 bytes. All265 prior C rows, bodies,
APIs and every stopped private hold remain unchanged.

New `68138047906da2c297b44708167c831e288f0eb6` event-control40,
source `27610587bfe41921f2e6beb557b3689f568ee9ac` / header
`61cd0c0d7be3b07155171cfbe28da560f42e5612`, and
`bd3dbed819e7e20efb94728e1dad7980dfafb1ef` XA-setter20,
source `e0c4eb69480a08e6ea30d1ea1c93d9967a4a555e` / header
`2b9c8882821e57016cb679302ca81fcd7f03817b`, are authenticated
as immutable commit/file metadata only. They are queued for
their own whole168/244 native-context, GP, canonical and private-
hold gates before any definition selection or compilation.
No future C or callback-ABI credit is taken here.

Round 107 resolves only the public `68138047906da2c297b44708167c831e288f0eb6`
event-control lead: source `27610587bfe41921f2e6beb557b3689f568ee9ac`,
header `61cd0c0d7be3b07155171cfbe28da560f42e5612` and ledger
`f40cbb8ff18d64235229022549fe412ee88f5b59` are Git-blob authenticated.
BEFORE selecting its three definitions, whole168 at actual `0x801050B4`
/ January `0x80102CB4` is independently unique on all three inputs.
Both original MAP orders give128/12/16/12; six GP fields, genuine
JAL84 address, all remaining words, real startup GP/BSS and canonical
plus483 prior private JSON native-function interval gates are checked.
The callee remains an address reference, not an independently verified
identity, body, type or ABI. The generic pause28 still repeats twice
per input and is not the root identity proof.

Own MAP labels `gLockoutEventProcessing` at `0x8011D324` and
`gSEventsPaused` at `0x8011D328` co-bind separate actual minimum4
words `0x8011F47C` / `0x8011F480`. Parent stores40/100 and Unlock128
bind the first; Pause144/Unpause156 bind the second; parent head32
is a third reference-only word. Both public word identifiers and the
include are the only adaptations; file externs are mirrored for the
existing extractor. These are authored unsigned word/void store
views, not original SDK types, booleans, return/status/units, owner,
storage class, initial-value or ABI claims. Both words precede BSS,
not claimed zeroed by it. FIRST ordinary private and identical FIRST
public whole12/16/12 C match all three inputs using default CDK/G8
and the existing native SDA profile/real GP, without variants,
forcing, new types, flags or tools. All ten instructions including
real return-delay NOPs are reachable; no alignment, parent128,
callee, boot or data receives extra C credit. SF3-derived totals
become60 main /4,544 bytes; all267 prior C rows, bodies and APIs
remain unchanged. XA setter20/constructor24 stay metadata-only
queued leads; private SDK/math/scalar/frame/GPU holds remain untouched.

Round 108 resolves only two standalone public XA leads: constructor24
from sanitized `abe22270b3576a35b2fd044f6cf70764d0b9ab5a` (source
`ca2e6ef0913aedb09f3ecf92870cb2a2e4b16885`, header
`f0702a092e5c3f7de172aeb486a64ea32d62ec8a`, ledger
`bd72eb7611b42f0fa2a11bd0a7f7cf04e3c488f6`) and setter20 from
`bd3dbed819e7e20efb94728e1dad7980dfafb1ef` (source
`e0c4eb69480a08e6ea30d1ea1c93d9967a4a555e`, header
`2b9c8882821e57016cb679302ca81fcd7f03817b`, ledger
`043b7d696f665282271018d92e7a98dd71700eb8`). All Git blobs are
authenticated AFTER whole244 at actual `0x800F9274` / January
`0x800F71D4` is independently unique on all three inputs. Both
MAP orders give24/200/20; two real LUI-low pairs, thirteen GP
fields, three genuine JALs, closed J176 to196, fixed JALR200
and every other word are checked. Fresh unique SDK56+canonical
XA12 context68, canonical Tick12, real GP/BSS and canonical
plus496 prior private JSON native-function interval gates precede
definition selection. A peer handler-label assumption and an
unlabelled flag were corrected in the native metadata gate, not
treated as source/compiler variants or original SDK names.

The constructor stores current raw Tick ENTRY `0x800F928C` into
a separate minimum4 handler word `0x8011F46C`, January entry
`0x800F71EC` / word `0x8011D314`. The incomplete extern byte
array is an ADDRESS-ONLY code-entry view, following the existing
clock-entry pattern; no payload, function type, callback ABI or
data is emitted. `snd_XAFunctionsNeeded` is an authored void
store API, not a boolean query. The setter preserves ONLY
ordered full raw A0/A1/A2 stores through three separate minimum4
words: callback `0x8011F3C4`, argument `0x8011FA48`, context
`0x8011FA44`; January `0x8011D26C`, `0x8011D8D0`, `0x8011D8CC`.
No narrowing, dereference, call, original SDK types, return/status,
units, owner, allocation, initial-value or ABI claim follows.
Own MAP labels the three callback words, but not the handler
or the extra Tick flag; authored aliases do not borrow peer names.

Only the include and `sf3_xa_` to `sf_xa_` prefix change.
Existing byte/SfAddress/uint32/uintptr types and file externs are
mirrored for extraction without new types or tools. FIRST ordinary
private and identical FIRST public whole24/20 C match all three
inputs with default CDK/G8: constructor uses default G0 for real
LUI, setter the existing native SDA/real GP profile. No variants,
new flags, qualifiers, barriers, asm or ABI forcing are used.
All6/5 instructions include real JR-delay NOPs, not padding.
Only44 receives new C credit; Tick200/JALR200, SDK56, getters,
boot and data remain references. All270 prior C rows, bodies and
APIs remain unchanged; SF3-derived totals become62 main /4,588.
New `5632681116c78abfaefcaade37b9d7856616b449` queued-XA24 is
authenticated commit/file metadata only: source
`073aa1eca1b376ec02ba18defb21b124c69cb195`, header
`5970341ed6b59648dd68f9195ebd6b6a693feb16`, ledger
`a5559d6f41f25d8982e7d349c9509a13dddb5c71`; no definition or C
is selected here. Private SDK/math/scalar/frame/GPU holds remain
unread and unretried.

Round 109 resolves only `SysSoundIsXAQueued`24 from sanitized
`5632681116c78abfaefcaade37b9d7856616b449`, source
`073aa1eca1b376ec02ba18defb21b124c69cb195`, header
`5970341ed6b59648dd68f9195ebd6b6a693feb16`, ledger
`a5559d6f41f25d8982e7d349c9509a13dddb5c71`, all Git-blob
authenticated AFTER whole80 is unique on all three inputs at
actual `0x8008E320` / January `0x8008C850`. Both original MAP
orders give24/56; only the real root LUI0/LW4 pair and genuine
context JAL56 vary, all other words fixed. Real startup GP/BSS,
canonical intervals and511 prior private JSON native-function
metadata files are checked before selecting the standalone C.
Reference `SysSoundSetReverbDepth`56 and its SDK target are
address/native context only, not callee identity, body, type,
ABI or extra C; no held private SetVol source is read or retried.

The root reads FULL minimum4 word `0x80134D2C`, January
`0x801362D4`, and returns full1 only for `0xFFFFFFFD`, otherwise0.
The authored int32 word/nullary predicate view is not low8,
boolean storage, original global type, queue-state machine,
domain, initial value, units, owner, allocation or SDK ABI.
The word has no own MAP label; BSS membership does not
establish a runtime initial value. Include and word identifier
are the only adaptations; its extern is mirrored for extraction.
FIRST ordinary private and identical FIRST public whole24 C
match all three inputs using default CDK/G8/G0 and native LUI,
without SDA, variants, new flags, types, qualifiers or forcing.
All6 instructions are reachable; JR16 has real SLTIU1 delay20,
not padding. Only24 receives C credit; reference56, SDK entry,
boot and data receive none. All272 prior C rows, bodies and APIs
remain unchanged; SF3-derived totals become63 main /4,612.
The public `f78f98fb584d759c30844d5b741c881e5c82a359`
signed-LB/full-index game master-volume20 lead is authenticated
commit/file metadata only: source
`e0d6c5fbeeaae3878e91c7166147af8552c1f831`, header
`0de542ae7682250d8d6bc56484bd86c0940c6efb`, ledger
`d1c58ebc8b453b2c98d256dd797e5502054f466b`. It requires its own
native60/canonical/private gates before any definition selection;
no private SDK volume124 or other held C is reopened.

Round 110 resolves only the distinct game master-volume20 and
flush-XA40 leads from the two public commits just identified:
master source `e0d6c5fbeeaae3878e91c7166147af8552c1f831`,
header `0de542ae7682250d8d6bc56484bd86c0940c6efb`, ledger
`d1c58ebc8b453b2c98d256dd797e5502054f466b`, and flush commit
`4635e8eefb0da7cac3e962ed5c15b8a3182bff09`, source
`d1f0e9003784fc74c707eb45caac9e951a5b8b78`, header
`7f643840d1371e69c7fb4ac7a9a8db7e987d96b1`, ledger
`abb4a9aee11d8b20e3ceaeaadfab9081df9eda6a`. All are
Git-blob authenticated AFTER own whole60 is unique on all
three inputs at actual `0x8008CCB8`, January `0x8008B3E8`,
with both original MAP orders20/40, independent SDK112,
fresh canonical Unpause20, startup GP/BSS, canonical intervals
and524 prior private JSON native-function metadata files.
Only the real indexed LUI0/ADDU4/SIGNED LB8 address pair
and two genuine root JAL28/36 vary; all other words are fixed.
The preceding76 is not guessed or used as identity context.

The getter loads signed8 into full32 from actual `0x8011F1A4`,
January `0x8011D05C`, with FULL unmasked A0 index. Its authored
int8 minimum1 address view, uint32 index and int32 result are
not unsigned data, clamp, low8 index, bounds, capacity, original
type, allocation, owner, units, scale, status or ABI. Both
MAPs name the base `mMstrVol`; the label does not establish a
declaration, capacity or initial value. Root20 includes all5
instructions, JR12/NOP16, not alignment.

Flush40 then calls native SDK Unprepare112 at actual
`0x800F93E8`, January `0x800F7348`, followed by unchanged
canonical `UnpauseTerrainStream`20 at actual `0x800A4A70`,
January `0x800A2D54`. Independent full112 is unique on all
three inputs with only its real GP0/16/48/84 fields, LUI88/SW92
pair and genuine JAL32/40/52/72 varying, every other word
fixed. GP0/84 co-bind one full word; its internal four callees
are address references only, not body, type or callback ABI.
The authored nullary SDK call view and void wrapper preserve
two ordered calls, not an original SDK prototype, formal return,
status or runtime/ABI guarantee. Root40 includes all10
instructions, LWra24/SP28/JR32/NOP36, not padding.

ONLY include and `sf3_` alias prefix change; file externs are
mirrored for existing extraction without new types/tools.
FIRST proper ordinary private5.4210608s and identical FIRST
public7.9122478s whole20+40 match all three inputs with their
EXISTING public PSX profiles, default G8/G0/root no GP, without
new flags, SDA, qualifiers, barriers, asm, variants or forcing.
Only60 receives C credit: SDK112, canonical Unpause20 and its
unchanged barrier C, boot and data receive none. No private
SDK volume124, Unprepare or other held C is read or retried.
All273 prior rows, bodies and APIs remain unchanged;
SF3-derived totals become65 main /4,672.

Round 111 resolves only public game `SysSoundSetReverbDepth`56
from sanitized `44681a4b06e1e940dfa668f81970358ed5b3655b`,
source `6fb2e388eb3dd2cf65d7a249c3fb86582d175284`, header
`e2fcf4a118b4b57e959dad8072d8b121ee5d365d`, ledger
`b89a6cccbecc13cffdcc483987b55e3ffa27f23b`. All Git blobs are
authenticated AFTER whole56 AND canonical query24/root56
context80 are independently unique on all three own inputs,
root actual `0x8008E338`, January `0x8008C868`. Both MAP orders
give24/56, all EXE/MAP hashes and full current query24 hashes
are checked; only real context LUI0/LW4 pair and root JAL32
vary, every other word fixed. Startup GP/BSS, current275
canonical intervals and539 prior private JSON native-function
metadata files pass before the standalone definition is selected.

The authored uint32 inputs/void wrapper and three-word
int32/int32/uint32 call view preserve signed LOW16 of FULL A0,
signed LOW16 of unsigned32-wrapped60 times FULL A1, and third
FULL word3. Unsigned multiplication avoids signed32 overflow;
this is not float, clamp, units, timing-scale, status, original
SDK type/prototype, formal return, runtime or ABI guarantee.
The genuine callee at actual `0x800FCA6C`, January `0x800FA3E0`,
is an ENTRY ADDRESS ONLY, not a certified SDK body/type/ABI.
All14 root instructions are reachable, LWra40/SP44/JR48/NOP52,
not padding. Canonical query24, callee entry, boot and data
receive zero additional C credit.

Only include and alias prefix change; file extern is mirrored
for existing extraction without new types/tools. FIRST ordinary
private5.9764981s and identical FIRST public9.9748356s whole56
match all three inputs with default CDK/G8/G0/root no GP,
without new PS1 flags, qualifiers, barriers, asm, variants or
forcing. The unchanged public C also passes81 authored
argument-word cases under host UBSan, checking both low16
sign extensions, full-input unsigned wrapping, full third3 and
one call. The host-only memset builtin is disabled because
the unchanged PS1 header's uint32 count is not host64 size_t;
neither matching profiles nor header declarations are changed
for that host check. It is not a native SDK runtime/ABI test.
Only56 receives C credit; all275 prior rows, bodies and APIs,
and every private SDK/math/frame/GPU hold remain unchanged.
No private SDK SetVol source is read or retried.
SF3-derived totals become66 main /4,728.

Round 113 contributes only two own SF2 damage-word exchanges at
actual `0x80089298`/16 and `0x800892A8`/16, January
`0x80087C04`/16 and `0x80087C14`/16. Complete60 with reference
`DamageInit`28 independently qualifies on all three inputs before
first C; only real GP fields vary and both distinct word slots
co-bind their root loads/stores and reference zero stores.
Source `src/recovered/damage_callbacks.c` models raw uint32
exchanges, not original callback prototypes/types/ABI. It is
shared as a lead requiring independent SF3 qualification.

Latest checked SF3 `a84d739bdbca9032ec0faf7e699b295cf87adeae`
changes only matcher/tests/documentation/provenance metadata,
not public C. No such tooling is imported into SF2. Previous
PUBLIC query24/master20/flush40/reverb56 are already canonical;
no duplicate source import or credit is taken. SF3-derived totals
remain66 main /4,728 and all private byte/SDK/math/frame/GPU holds
remain unread/unretried.

Round 114 adds only own SF2 `LevelGetMenuHogHeader`12 at
actual `0x8002E7FC`, January `0x8002EA8C`, after independent
whole60/native/MAP/GP/private-interval gates before first C.
Source `src/recovered/level_menu_hog_header.c` returns the FULL
raw word from a minimum4 slot, not a validated pointer or original
header type/ABI. It is shared for independent SF3 qualification.
SF3-derived66 main /4,728 and all private holds stay unchanged.

New PUBLIC SF3 `cb4e0e6def19e1c2d117eeb411ee9d8795dfaaa5`
shooting52 is authenticated as commit/file metadata ONLY:
source `80c9a1035aeef52db420f1682dd376ea341aec1c`, header
`7edcde60aaa69546a462988b89caa9c3fe3f7306`, shared ledger
`7c5becd0cd1efd7029681ff3db30297252316d17`. Its definition
has not been selected or imported; a future candidate needs
independent SF2 native qualification before source review/C.
No unverified private callback/SDK body or peer matcher change
is imported, retried or counted in this own-getter round.

Round 115 independently qualifies own native shooting52 only from
complete callback12/root52 context64, unique on all three SF2 inputs
with both MAP12/52 boundaries and real GP/BSS. It stops before
public body selection or compilation because the old validator
rejects genuine actual byte `0x8011F1A7`; this is not a C nonmatch.
Round 116 independently adapts the immutable public `a84d739`
general tooling fix to SF2's single-function worker, with explicit
reserved `_gp` alignment and13 focused guards. Tooling-only
`c9bad7279d33b371ac9fce26cf072fd62b338921` retains all279 complete
ELF hashes and all rows/C/APIs unchanged; it earns zero C credit.

Round 117 resumes this candidate through its first proper ordinary
C compilation, after immutable public `cb4e0e6` source80c9/header7edc/
ledger7c5b authentication and fresh native/MAP/caller/GP/current279/
578 private JSON metadata gates. Only include/alias prefixes change;
the existing SF2 Queue three-word caller view stays unchanged.
First private and identical first public entire52 match all three
inputs with default CDK/G8 and existing native-SDA/real GP, without
PSX retry, variants, qualifiers or forcing. The genuine one-byte
compiler declaration permits the byte address through unchanged
general tooling, not a candidate exception. Only root52 receives
C credit; native callback12, known Queue entry, canonical caller172,
boot and data receive none. No original callback/global type,
units, status, ownership or ABI is inferred. All279 prior C/rows/
APIs and unrelated private holds remain unchanged.
SF3-derived totals become67 main /4,780.

Round 118 authenticates only new public `DamageInit`28 from
`4f5644d83fb6db043086b1127cf691e0bff02e14`, source91d37/
header5f436/ledger501e, after own fresh full60 canonical-setters32/
root28 uniqueALL3, both MAP16/16/28 extents, executable/MAP hashes,
real GP/BSS, full canonical setter hashes/bindings and current280/
594 prior JSON native-interval gates. R113's initializer28 had
been native reference only, never C or a held nonmatch.
Only include/byte-alias prefixes change; existing SF2 canonical
word aliases/types and the general byte validator remain unchanged.
First ordinary private and identical first public whole28 match
all three SF2 inputs with default CDK/G8 and existing native-SDA/
real GP, without PSX retry, variants, qualifiers or forcing.
The root stores two zero words, byte0 and byte16; observed minimum
views do not infer original types, callback signatures, ownership,
initial contents, capacity, timing, status or ABI. Only root28
adds C; canonical32, boot, data and alignment add none.
All280 prior C/rows/APIs/tools/profiles and all unrelated private
holds stay unchanged. SF3-derived totals become68 main /4,808.

Round 119 qualifies only public `LevelTimerSetParameterAndDeath`32
from `16315e85bc7e958925637baac8ed22a3fc654293`, sourcec663/
header2406/ledger5d75. Before the public body, strict whole32
is uniqueALL3 with both MAP32 extents, executable/MAP hashes,
real GP/BSS and current281/607 JSON native-metadata gates.
Only two repeated LUI/LW pairs vary; the same minimum4 address
word is reloaded between low-byte stores at offsets45 and18,
the second in the JR delay slot. Foreign SF3 generic manifest
addresses are not mistaken for SF2 intervals; explicit SF2
retail/prototype and unknown/SF2 records remain checked.
Only include/alias prefixes change. First private and identical
public complete32 match all three inputs with default CDK/G8/G0,
no root GP or new flags/types/qualifiers/barriers/forcing/tools.
No original global/pointer/pointee types, bounds, capacity,
nullability, ownership, field meaning, initial values or ABI
are inferred. Only32 receives C credit; neighbor140, boot,
data and alignment add none. All281 old C/rows/APIs/tools/
profiles and private holds remain unchanged.
SF3-derived totals become69 main /4,840.

Round 120 qualifies only public `LevelDoRestart`68 from
`89cc0a772809e73ddde0fa583d28b0d24922a037`, source4036/
header9c13/ledger2cd7. Before public C, strict complete68 is
uniqueALL3 with both MAP68 extents, executable/MAP hashes,
real GP/BSS and current282/621 JSON native-metadata gates.
Only five JAL fields vary. Fresh canonical halt12 binds the
last call; full distinct pause actual240/original164 native
hashes independently co-bind third-call `InterfaceForceOff`.
The other three callees remain entry-address references only.
Only include/alias prefixes change. First CDK68 differs at32's
MOVE source in actual and original; one unchanged existing
public PSX profile matches complete68 on all three inputs,
both private and identical public. No new flags, types, qualifiers,
barriers, forcing or tools are introduced. Authored nullary/word/
void call views do not establish original SDK/game prototypes,
returns, status, runtime guarantees or ABI. Fourth entry is
address-only: no original MIDI100 name/body/type transfer,
actual16 C claim, or private held-body read/retry.
Only68 counts; canonical12, distinct pause context, entries,
boot, data and alignment add none. All282 old C/rows/APIs/
tools/profiles and private holds remain unchanged.
SF3-derived totals become70 main /4,908.

Round 121's untried own NPC getter12 plus neighboring move-mode564
has no strict whole576 hit on either actual SF2 disc. Generic12
has two hits each, not identity; it closes before C, imports or credit.

Round 122 qualifies only public `LevelGetModel`72 from
`2cd163d6d41490f9c6963577cc74c21f73f7dbad`, source9c541/
headerd81a/ledger0e3f. Before the public body, strict whole72
is uniqueALL3 with both MAP72 extents, executable/MAP hashes,
real GP/BSS and current283/638 JSON native-metadata gates.
Only LUI20/LW24 address immediates and JAL32 vary; all other
instructions, branches and delay slots stay fixed.
Only include/alias prefixes change. First private and identical
public complete72 match all three inputs with default CDK/G8/G0,
no root GP or retries/new flags/types/qualifiers/barriers/forcing/tools.
Loaded full address word actual8011F60C/January8011D4B4 is a
minimum4 view, not a validated header, model layout or original
global/pointee type. Original `gPermHogFile` is a MAP label only.
That word, unchanged full A0 and the same A1 word address go to
callee ENTRYONLY actual80026E00/January80026E88, not its body
identity, original prototype, effects, result status or ABI.
The root retains full raw V0; iff nonzero it writes full zero
at original A1, otherwise no root store, returning unchanged V0.
No boolean conversion, guard, output-only/bounds/owner/prior-value
promise or runtime guarantee is inferred.
Only72 counts; callee entry, boot, data and alignment add none.
All283 old C/rows/APIs/tools/profiles and private holds remain unchanged.
SF3-derived totals become71 main /4,980.

Round 123 reconstructs only own `LevelGetDeathLandDistance`48,
previously R114's native-only reference, never held or failed C.
Fresh complete canonical-getter12/root48 context60 is uniqueALL3,
with both MAP12/48 bounds, executable/MAP hashes, real GP/BSS,
current284/649 prior native-JSON gates and canonical getter12 full
hashes/word bindings before first C. No SF3 C body is selected.
Own CDK48 differs in branch/arm order; one unchanged existing
PSX profile matches complete48 on all three inputs, privately
and identically publicly, with no new flags/types/qualifiers/
barriers/forcing/tools. Only48 counts; getter12, boot and data
add none. Shared97 and SF3-derived71 main /4,980 remain unchanged;
all private/held SDK/math/frame/GPU/stereo bodies remain unread
and unretried, including SF3's unlinked objective-message52 hold.

Round 124 qualifies only public radio68 from
`df47c41af722cab9b25e5b0ec1c5c7c0c28863c3`, sourced273.
Before the public body, complete120 native context and independent
root68 are each uniqueALL3 with both MAP68/52 extents, hashes,
real GP/BSS and current285/663 prior native-JSON gates.
Four genuine LBU/SB fields co-bind minimum1 byte; code pair
points back72. All non-relocation instructions remain fixed.
Only include/alias prefixes change. First CDK68 has three
scheduling differences; one unchanged existing public PSX
profile matches whole68 privately and identically publicly
with native SDA/real GP and no new flags/types/qualifiers/
variants/barriers/forcing/tools. First entry-only call gets0,
then the byte is read; nonzero clears0 before queueing code
entry/full40/full0. No callback/callee body, actual callback
extent, original type/prototype/formal-return/ABI, units40,
scheduler or MeiXing runtime guarantee is inferred.
Only68 counts; adjacent52, callback/callee entries, boot,
data and alignment add none. The separate52 private UNLINKED
body stays unread/unretried; no farword data contents are read
or array/type/address/profile/tool workaround introduced.
All285 old C/rows/APIs/tools/profiles, own188 /21,480 and
all private holds remain unchanged.
SF3-derived totals become72 main /5,048.

Round 125 qualifies only public delayed72 from
`3fd24df6279f59c70626ddde08fe01720814cef5`, source10002/
headerdf7e/ledgerf0d1. Before public C, complete192 context
and independent root72 are uniqueALL3 with both MAP72/68/52
extents, hashes, real GP/BSS and current286/677 prior native-JSON
gates. Canonical radio68 full hashes, contact-byte/Queue/first-call/
callback-entry bindings independently fix self and Queue addresses.
The previously entry-only callback is now independently complete72.
Only include/alias prefixes change, reusing existing Queue view.
First ordinary private and identical public whole72 match all
three inputs with default CDK/G8/G0, no root GP or retries/new
flags/types/qualifiers/variants/barriers/forcing/tools.
Minimum1 byte actual8011F6D0/JanuaryD570 nonzero queues self
raw entry/full1/full0, otherwise another ENTRYONLY gets full0.
No direct root data store/recursive C call or original bool/XA
state/units/scheduler/callee-body/prototype-formalreturn-ABI
claim is made. Only72 counts; canonical radio68, neighbor52,
callee entries, boot, data and alignment add none. All286
old C/rows/APIs/tools/profiles, own188 /21,480 and private
holds stay unchanged; no held52 body or farword data is read.
SF3-derived totals become73 main /5,120.

Round 127 independently reconstructs only own frame-init8 from
strict unique64 context with reference request-move56 on all three
SF2 inputs, both MAP8/56 bounds, hashes, real GP and current287/
689 prior native-JSON gates. Generic JR/NOP8 alone is not identity.
First ordinary private and identical public complete8 match ALL3
with default CDK/G8/G0 and no root GP, retries or frame forcing.
The root does no data access/call/stack setup; the empty authored
void view claims no original ABI or runtime initialization.
Explicit January prototype fields check the January namespace,
not an unrelated same-number actual entry; all unknown metadata
gates remain conservative. Reference56/data/boot/alignment add
zero C; all287 old C/rows/APIs/tools/profiles and private holds stay
unchanged. No new SF3 body is selected; SF3-derived73 /5,120 remain.

Round 128 independently imports public terrain-fog28 from
`1eeb1d44`, sourcef49f/headerb762/ledger9b2d, only after complete100
and independent28 uniqueALL3/BOTHMAP16-56-28/full hashes/current288/
699 native-JSON/realGP and fresh canonical leaf hashes plus both
addresses. Foreign SF3 generic prototype fields are disc4-scoped,
not January: legacy color disc4C60 is not a stale January value.
Own fresh MAP/hash proof fixes JanuaryC30 and actualCC4; explicit
January/actual SF2 refs and unknown conservative gates remain.
Only include/alias prefixes change, first ordinary private and
identical public whole28 match ALL3 with existing CDK/G8/native
SDA/real GP, no PSX retry/new flags/types/variants/forcing/tools.
Minimum4 word actual8011EC84-Jan8011CAEC receives modulo32
`(fullA1 << 16) + signExtendedLow16A0`, not OR. MAP labels only;
no original types/units/owner/prior contents/formalreturn-ABI or
guard/normalization. Only28 counts; canonical72/boot/data/alignment
add none, all288 old rows/C/APIs/tools/profiles/private holds stay
unchanged. SF3-derived totals become74 main /5,148.

Round 129 independently imports public register-level12 from
`e6268a78`, source1c5f/headerff30/ledger38ea, only after full112/
referenceInit100 uniqueALL3/BOTHMAP12-100/full hashes/current289/
709 native-JSON/realGP gates; generic12 is not identity.
Five genuine JAL, three GP and one indexed LUI/ADDU/SW carrier
vary; same-target calls76/84 and all other words/branches/delays
are fixed. Only include/alias prefixes change. First ordinary
private7.7012294s/public4.7963643s whole12 match ALL3/existing
CDK/G8/native SDA/real GP, no retries/variants/newflags-types-
qualifiers-barriers-forcing-tools. Root fullA0 store once to min4
word8011ECA0-Jan8011CB08/no call/deref/guard/normalization or
original types/bounds-owner-priorcontents-formalreturn-ABI/runtime
guarantee. Reference100/callees/carrier/halfwords/boot/data/alignment
add zero C; all289 old C/rows/APIs/tools/profiles, own189 /21,488
and private holds remain unchanged/unread/unretried.
SF3-derived totals become75 main /5,160.

Round 132's separate SF2 tooling-only `f7bc45f4` requires consistent
compiler size2 and a direct base LH/LHU/SH for natural2 alignment, not
size-only type inference, a foreign schema or any held-candidate workaround.
All17 guards pass on both hosts and all290 prior complete ELF hashes,
C/rows/APIs/profiles/report stay unchanged; zero C credit.
Round 133 independently authors own SYSGameInit16 after fresh full68,
canonical frame64 counter co-binding, both MAP extents/full hashes/boot GP
and current290+725 recursive native-JSON gates. Seven public foreign
SYSGameInit24 entries refer explicitly to January-native16; their bodies,
headers, barriers and APIs are unread/unimported, and no24-to16 C equivalence
is claimed. First private8.0809759s and identical public5.0659743s whole16
match all three SF2 inputs with existing CDK/G8/native SDA/real GP, without
retries/variants/qualifiers/barriers/new flags. Only the two minimum2
halfword zero stores/JR/NOP receive16 own C bytes, no original type/ABI claim.
SF3 head `748a8618` is freshly checked after the tooling push; its new
public animation-init36 is queued as metadata only, not imported or credited.
SF3-derived totals and unrelated private/stopped candidates remain unchanged.

Round 134 independently qualifies the earlier native-only FogScrim20 lead
for SF2, not SF3: full52 root20/NoSort32 is uniqueALL3/BOTHMAP20-32/
full hashes/boot GP/current291+735 recursive native-JSON before first C.
Only two genuine GP data fields and one reference JAL vary; all other
words/registers/stack/delays stay fixed. No peer/private body/header/API is
read or imported. First private5.2891527s and identical public5.5932125s
whole20 match ALL3/default CDK/G8/native SDA/real GP, with real compiler
size1 byte proof and no retry/variants/new flags/qualifiers/barriers/tooling.
Raw A0 is stored to min4 word8011F4B4-Jan8011D35C, then byte1 to
min1 flag8011EC9A-Jan8011CB02; no original types/pointee-size/Boolean/
status-owner-priorcontents-prototype-ABI/runtime guarantee. Native32,
entry-only callee, boot/data/alignment add zero C. Only20 earns own SF2
credit; SF3-derived totals and unrelated private/stopped candidates stay
unchanged/unread/unretried. Both peer heads are checked after publication.

See the [shared-code batch](SHARED_CODE.md) for the seventy-five independently
verified SF2 functions. SF3 is a read-only comparison input; all imports and
tracker changes are made in this SF2 repository.

After the `EGSDisplayAddMovie` round, SF3 head `5592ece` has 292 named
candidates. The read-only scan finds 104 unique SF2 main-code hits and no
uncovered span. SF3's `snd_GetGlobalExcite` has the same address, size, and
bytes already tracked in SF2 as `snd_GetTick`. The scanner records that SF2
name so this alias does not inflate new-function counts.

After the three SF2 display-list add wrappers, the SF3 head is still
`5592ece`. The scan finds 104 unique main-code hits among 292 named candidates;
all are already covered by SF2 C. No SF3 source was changed.

After the three SF2 display-list removal wrappers, SF3 is still at `5592ece`.
The scan finds 104 unique SF2 main-code hits among 292 named candidates;
all are already covered. SF3 remains read-only.

After the SF2 `EGSDisplayInit` round, SF3 head `5592ece` still has 292 named
candidates. Its 104 unique SF2 main-code hits are already covered, with no
new shared span. No SF3 file was changed.

After the first overlay matching rounds, the active SF3 continuation at
`0a0c9f4` supplied 294 named retail candidates and 105 unique SF2 main-code
hits, with **zero new** uncovered spans. The check used the separately pinned
SF3 retail executable; no SF3 file was changed.

After the next 780-byte SF2 overlay matching batch, SF3 continuation
`f4ed737` had 294 named candidates and 105 unique SF2 main-code hits,
with **zero new** main-code hits. Separate overlay comparisons found shared
code leads for subsequent SF2 batches; no SF3 file was changed.

The later SF3 continuation at `a705626` supplied 296 named candidates and
105 unique SF2 main-code hits. All were already covered; there were zero new
main-code hits. The check was read-only.

The next read-only check at SF3 continuation `637765c` found 297 named
candidates, 105 unique SF2 main-code hits, and zero new uncovered spans.

The following read-only check at SF3 continuation `326ba44` again found
297 named candidates, 105 unique SF2 main-code hits, and no new uncovered span.

After the next 32-byte SF2 main-code match, SF3 continuation `57aa3e9`
still supplied 297 named candidates and 105 unique SF2 main-code hits, with
zero new uncovered spans. The comparison remained read-only.

The following read-only check at SF3 continuation `bf63d41` found 297 named
candidates, 105 unique SF2 main-code hits, and no new uncovered span.

After the next 16-byte SF2 main getter, SF3 continuation `a96638b` still
had 297 named candidates, 105 unique SF2 main-code hits, and zero new
uncovered spans. The comparison remained read-only.

The following read-only check at SF3 continuation `5641cf1` found 298 named
candidates, 105 unique SF2 main-code hits, and zero new uncovered spans.

After the next SF2 movement initializer match, SF3 continuation `b6f3a32`
still had 298 named candidates, 105 unique SF2 main-code hits, and zero new
uncovered spans. The comparison remained read-only.

The following read-only check at SF3 continuation `bafb330` found 300 named
candidates, 105 unique SF2 main-code hits, and zero new uncovered spans.

The corresponding SF3 check at `1135461` scanned 300 named candidates and
found 105 unique SF2 main-code hits, with zero uncovered hits. SF3 remained
read-only.

After the `CdLastPos` main match and the next overlay batch, SF3 continuation
`b9e9bff` had 318 named candidates and 108 unique SF2 main-code hits, with
zero new hits. SF3 remained read-only.

After `SpriteFootFxTextureGet` and the following overlay batch, SF3
continuation `6a79191` had 320 named candidates, 108 unique SF2 main-code
hits, and zero new hits. SF3 remained read-only.

After `NPCDisableGenerator` and the next overlay batch, SF3 continuation
`e655273` had 322 named candidates, 108 unique SF2 main-code hits, and zero
new hits. SF3 remained read-only.

Before the mission-category handoff report, SF3 continuation `9f4b5f0`
had 323 named candidates, 108 unique SF2 main-code hits, and zero new hits.
SF3 remained read-only.

SF3 continuation `2154517` had 301 named candidates, 105 unique SF2
main-code hits, and zero uncovered hits after the same overlay batch. SF3
stayed read-only.

SF3 continuation `04fc16f` had 305 named candidates and 105 unique SF2
main-code hits, with zero uncovered hits in the same round. SF3 was read-only.

SF3 continuation `4daff75` had 307 named candidates, 105 unique SF2
main-code hits, and zero uncovered hits in the same round. SF3 remained
read-only.

SF3 continuation `ff6620b` had 308 named candidates, 105 unique SF2
main-code hits, and zero uncovered hits in the same round. SF3 remained
read-only.

SF3 continuation `b52a680` had 310 named candidates and 107 unique SF2
main-code hits, with zero uncovered hits after the two main matches. SF3
remained read-only.

The corresponding SF3 continuation `b52a680` check again found 310 named
candidates, 107 unique SF2 main-code hits, and zero uncovered hits. SF3
stayed read-only.

SF3 continuation `ab4e82d` had 314 named candidates, 107 unique SF2
main-code hits, and zero uncovered hits in the same round. SF3 remained
read-only.

Resumed round 137 independently qualifies only public
`EGSDisplayTextOverMovies` from immutable SF3 `5592ece7da9148521b5c44f5e2e42e4fa07d5ff7`,
source blob `c0b4f992052bb439e10a541fd9824532d89a5006`.
Full 108-byte root/reference context is unique on both actual SF2 discs
and January before the source is selected; both MAP orders, input hashes,
boot GP and current/old metadata exclude new overlap. Include-only first
private and identical first public C each reproduce whole 44 at actual
`0x800178C0` / January `0x80017830`. This contributes only 44 main bytes;
the adjacent 64-byte reference's new first 68-byte private nonmatch is
stopped and earns zero. See [bounded views and attribution](SHARED_CODE.md#resumed-round-137-text-over-movies-flag).

SF3 public `657f589c16a9165aaffa4c951af1e6644b04ba40` independently ports SF2's
already canonical NoSort32, ReverseTransformPoint32 and GameCameraDisplay32.
These are not new SF2 imports or duplicate credit. Its exact-head CI success
is SF3 evidence only, not a substitute for SF2's own compilation or CI.
No sibling checkout is modified or used to run validation.

Resumed round 151 imports only public `npcCrouchRelease`140 from immutable
SF3 `25d8365138aa51b504137e318290c54269eab3d9`, blob
`a38fdf44ba2ca8f6b82a6e24c70155c1b2c79281`, after independent SF2
whole-image/MAP/MAX/closed-boundary/callee qualification and 1,920 native
effect cases on both retail discs and January. Only the include changes;
the complete function body and external calling-view alias are unchanged.
First ordinary private and public C each reproduce all 140 bytes at retail
`0x80087758` / January `0x80086168`, with existing CDK/default G0 and no GP
or source/compiler/type/qualifier/flag variants. This adds only 140 SF3-attributed
main bytes; the external native212 and adjacent stub8 gain no C credit.
No private peer body is read, imported or retried. See the
[core qualification](SF2_CORE.md#resumed-round-151-sf3-crouch-release-source-reuse).

Resumed round 152 independently qualifies and imports public
`SysSoundSetExciteConstant`12 from SF3
`494d12c2c6eed2f0bb9320f44c92ba6bc344cfb3`, blob
`2c1fa1984a7e30692c17dc4b581597633de031f3`.
Own complete canonical shooting52 pins retail `0x8008E86C` / January
`0x8008CD7C`; this is not a generic three-word identity. All 2,071 prior
JSONs, scalar lists and conservative extents are clear before candidate
words. Full input/GP/MAP/unique closed roots/context and 1,296 original
instruction cases precede the public C read. Include-only first private
and public C each match whole12 on all three inputs with the existing
native-GP-selected SDA recipe. Only 12 main bytes are added; the aligned
word and old52 earn no data or duplicate credit. See the
[core qualification](SF2_CORE.md#resumed-round-152-sf3-sound-excite-word-store).

Resumed round 153 independently qualifies and reuses public
`iSndExciteShootCB`12 from SF3
`ea2191e27d38c40ca93efd285b6c1112d78ff6eb`, blob
`65e42792f7da9fd9c3a8ff226baa69f939128995`.
Own retail `0x8008E82C` / January `0x8008CD3C` require unique whole12/
canonical52/context64, the genuine code-entry back12 and same-byte SB1/SB0
co-binding, not a generic three-word shape. All 2,100 JSONs, 1,097 linked-ELF
header/section/symbol inventories and every scalar/text/extra-range/C-path role
are resolved before new words. Full own inputs/GP/MAP/CFG/incoming checks and
9,216 native cases precede the new public source/API read. Only include and
the existing byte-alias spelling change; one exact void prototype is present
before first C. First private and public controls each reproduce whole12 on
all three inputs with the preselected existing parent SDA recipe. The old
unaligned minimum-byte view is unchanged; no types/tools/flags/variants or
held retry are introduced. Only 12 main bytes gain SF3-attributed credit;
the old52, aliases, Queue reference and byte data gain none. See the
[core qualification](SF2_CORE.md#resumed-round-153-sf3-shooting-excite-byte-clear).

Resumed round 155 independently qualifies and reuses public `FriendlyInit`12
from SF3 `25a2bd10c310f5d9ad7fe59a370947a260e3b361`, blob
`cbf8cd210bc67b47f42aa5f4e01ec6861acba425`. Own retail `0x800B8E80` /
January `0x800B6FD8` require the complete identical canonical152 and unique
context164, full own-image/MAP/GP/CFG/incoming evidence and all prior MAX
roles, not generic12 identity. All 2,135 owned JSONs / 1,102 ELF metadata
inventories, 14,408 conservative possibilities traced to 548 exact origin
nodes, one scalar, five texts and 19 C-path stats precede candidate words.
The 3,264 original-instruction cases precede peer source/API. Only the include
changes; the exact public uint32 extern and void prototype precede first C.
First private/public each match all three whole12 images with the existing
native-preselected CDK GP-word-store recipe, not neighboring PSX152.
Only 12 main bytes gain SF3-attributed credit; the canonical152, word, GP
and scopes gain none. All actual emitted16 MAX and prior adjacent8 holds
remain intact. See the [core qualification](SF2_CORE.md#resumed-round-155-sf3-friendlyinit-word-clear).

Resumed round 157 reuses public `NPCSetDeactivateCallback`16 from SF3
`3c68dd3e1b3dab9a6a1473643da28efe33214efc`, blob
`942bff1dc161adaeb1e574f6b7b714e8fd9fbcaf`, after independent **retail-only**
qualification at `0x800875D4`. All 2,174 JSONs, 1,107 ELF metadata inventories,
466,095 observations traced to 979 exact roles, five scalars, ten texts,
16 C-path stats and two zero-size ABS external aliases precede context words.
Full actual inputs/GP, separate canonical140, unique strict full40 context
and 36,992 original-instruction/load-delay cases precede peer source/API.
Only the include changes; the exact public extern/prototype and existing
uint32 `SfAddress` precede first C. Own same-native16 canonical word-exchange
recipe is preselected, not SF3 flags. Both first private and unchanged first
public reproduce whole16 on both actual discs; each emitted MAX is16.
Only 16 main bytes gain SF3-attributed credit, totaling 81 reused routines /
5,396 bytes. January16 stays unqualified/uncompiled because its reported
raw interior J is unresolved; no new January context words or caller body,
MAP-interval dismissal, original C target, held8/context148 or gap372 expansion
is permitted. Xref probes exclude held8 and make no global absence claim
across it. Siblings, data and scopes gain no credit. See the
[core qualification](SF2_CORE.md#resumed-round-157-sf3-npc-deactivation-word-exchange).

Round161 imports only `npcReturnFirstEnemyNPCID`36 from immutable SF3
`7fd9fa7215171c341ba9fb80ff4da25e8102a6a0`/blob
`537cf07961d1d2e1af561f4154abfeae1cef90d2`. Independent original MAP224+36,
unique strict full260, both real startup GPs and3,840 original caller-only
cases precede peer source/API; a native-grounded **own** CDK recipe is fixed
first. Only the include changes. Raw A0 is explicitly passed to the opaque
provider that actually reads the object; this is not a no-argument thunk.
First private/public selected36 match both retail inputs at77EFC and January
at77048. All real full48 allocations are retained with separately checked
nonfunctional zero12 tails outside STT_FUNC36: **nonexclusive isolated
symbol matching**, not an in-place48-byte patch or neighboring212
certification. No native next12 reconstruction, reference224 execution/C,
data credit or independent hold waiver occurs. The first-public actual
console loss and metadata-only placement correction are disclosed in the
[core qualification](SF2_CORE.md#resumed-round-161-first-enemy-query-reset);
the actual first public compiler is not replayed. SF3-attributed main reuse
is now82 routines/5,432 bytes. All R154/R158/R112 and other reservations remain.

Round162 independently confirms `PlayerClearNoFallFlag`16 from SF3
`56af94a6`/blob `8913ac7e`, include-only, on both retail inputs and own January.
Mapped parent96+clear16/strict112, original data labels and960 original native
cases precede peer C/API; an existing **own** PSX/defaultG0 recipe is fixed first.
All first private/public real `.text16` extents are retained without variants
or padding credit. SF3 reuse is83 routines/5,448 bytes. Reference96, provider796,
data, old R161 full48 tails and every independent hold gain no credit or waiver.
See the [core qualification](SF2_CORE.md#resumed-round-162-clearing-the-player-no-fall-byte).

Round164 independently reconstructs `NPCSetGeneratorMaxActive`48 after the
source-free SF3 `4dd2552` lead. No peer C/API/profile/vector is imported.
Original MAP48, complete all-input native identity, existing own generator
pointer binding and4,896 original wrap/alias/real-delay cases precede C.
The existing own generator-family CDK/defaultG0 recipe matches first private
and unchanged first public on both retail discs and January; every actual
full allocation is48, with no tail or extra credit. These48 bytes enter the
own-SF2 ledger, not SF3-source reuse: the latter stays83/5,448. The separate
first `ParachuteCAS96` C nonmatch stays held without variants or replay, and
all other full-emission/native/unknown reservations remain. See the
[core qualification](SF2_CORE.md#resumed-rounds-163-164-generator-maximum-active-field).

Round165 follows the own mapped generator family with independently
reconstructed `NPCSetGeneratorForceFlag`48, retail80080364/January8007F020.
No new peer C/API/profile/vector is read. Fresh whole-allocation metadata
qualification and4,896 own original native cases precede the existing own
CDK/defaultG0 recipe; first private/public match all three required inputs
with complete real48-byte allocations. These48 bytes are own reconstruction;
SF3-source reuse remains83/5,448 and all independent holds remain. See the
[core qualification](SF2_CORE.md#resumed-round-165-generator-force-flag).

Round166 adds own `UseSetLevSpecObjCallback`16 at retail800AC6A4/
January800AAA4C from independent MAP/native qualification. The existing
own native16 GP-exchange recipe, not peer C or a new callback typedef,
matches first private/public on all three required images. It returns the
prior fullword before replacing it with raw input; no callback is invoked.
SF3-source reuse remains83/5,448. Only16 own bytes receive credit; neighbor84,
data and all independent holds remain unchanged. See the
[core qualification](SF2_CORE.md#resumed-round-166-level-specific-object-callback-word).

Round169 independently admits `getClosestEquivalentAngle`56 from immutable
SF3 `35051590`/blob `ceba7360`, after own complete-input/native/full64 MAX/
6,144-case qualification and own fixed CDK profile. Only the include changes;
first private/public source matches both SF2 retail images and January.
SF3 reuse becomes84 routines/5,504 bytes. Each entire64-byte emission remains
protected with its8-byte nonfunctional source tail, but only56 bytes count:
no native next8, exclusive allocation, original formal/numeric-return ABI,
data or private-source permission. See the
[core qualification](SF2_CORE.md#resumed-rounds-167-169-closest-equivalent-angle).

Round170 follows only SF3 `d385be9` source-free `ssTHISIsEqual`20 metadata.
Own full32 MAX/native/12,288-case qualification and own CDK/G8 profile precede
an independent C reconstruction; no peer C/API/profile/vector is imported.
ONLY THIS20 matches all3 inputs with each complete32-byte emission retained.
The native next12 remain unread; ssDATA20 and paired40/module48 are not
compiled or credited. This is own SF2 source, so SF3 C reuse stays84/5,504.
See the [core qualification](SF2_CORE.md#resumed-round-170-script-this-identity-predicate).

Round172 follows only SF3 `4a3f529` source-free activation-distance32
metadata. Own full32 MAX/native/12,288-case qualification independently
binds existing `gGobjArray`, signed-low16 indexing and a single byte store
at+37 before own CDK/defaultG0 C reconstruction. First private/public match
both retail images and January with every entire32-byte emission retained.
No peer C/API/profile/vector is imported, so SF3-source reuse stays84/5,504.
No new global/native4record/table/object allocation, original formal ABI
or data credit is inferred; all independent holds remain. See the
[core qualification](SF2_CORE.md#resumed-round-172-script-object-activation-distance).

Round175 follows only SF3 `a3bc200` source-free `SysXASetFrameCB`44
metadata. Own full48 MAX/native/6,144-case qualification independently
binds the already-admitted raw3word/void receiver20 on both retail images
and January before own ordinary CDK wrapper reconstruction. A peer's
missing actual75 receiver admission supplies no waiver; SF2's own old
canonical row and entire ELF/native20 independently provide that scope.
First private/public match all3, retaining every entire48-byte emission
while crediting only44. Native next4 and the reference callback72 stay
unread/uncompiled/uncredited. No peer C/API/profile/vector is imported, so
SF3-source reuse stays84/5,504; no original callback ABI/data/owner credit
or private/fullspan hold changes. See the
[core qualification](SF2_CORE.md#resumed-round-175-xa-frame-callback-wrapper).

A later SF3 check of commit `e3b596a` found one new byte-identical span, the
36-byte `EGSMiscWordCopy`. A masked comparison of SF3's 62 hand-written-assembly
sources found seven more same-size SF2 units. All eight assemble exactly at
their SF2 addresses as assembly-only credit (2,196 bytes). SF3 C reuse stays at
84/5,504. See the
[core section](SF2_CORE.md#sf3-hand-written-assembly-ports-assembly-only).

A masked comparison of all 1,801 matched SF3 functions against the remaining
SF2 gaps then found 74 relocation-only hits. After the held families, private
holds and the whole linked-allocation gate (16-byte padded `.text` against
neighbouring rows in both directions) are applied, eight C functions remain.
Their SF3 bodies, with SF2 relocations decoded from the SF2 bytes and three
SF2 field offsets, rebuild exactly at their SF2 addresses (3,680 C bytes).
SF3-source reuse is now 92/9,184. See the
[core section](SF2_CORE.md#sf3-c-ports-relocation-masked).

One more relocation-only hit, `HotboxIDMatchToObjectID` (592 bytes at SF2
`0x800A541C`), passes the same gate and rebuilds exactly. SF3-source reuse is
now 93/9,776. See the
[core section](SF2_CORE.md#sf3-c-port-hotboxidmatchtoobjectid).

SF3 commit `28d85c1` added twelve matched `TITLE2.OVL` routines. A masked
comparison against SF2's `TITLE.OVL` gaps found three new relocation-only hits:
`AnimateMemCardScreen`, `iQuery` and `iInitializeMpMain`. With two SF2 constant
changes, they rebuild exactly at their SF2 file offsets (1,332 overlay C
bytes). SF3-source reuse is now 96/11,108. See the
[core section](SF2_CORE.md#sf3-title2-overlay-ports).