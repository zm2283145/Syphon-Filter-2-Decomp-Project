# Shared C batches from SF1 and SF3

> Historical notes. Paths and coverage reflect the work at the time. See the
> [source guide](../SOURCE_LAYOUT.md) for current modules and the
> [project overview](../../README.md) for verified results.

The initial SF1 exact-build ledger supplied thirteen shared functions from
166 reconstructed functions; a later peer round supplied five more small
display helpers, followed by a point-source frame setter, timer query,
memory query, terrain resume helper, radar-radius adaptation, HA-stop parent,
SDK coordinate initializer, and low-byte XA query.
Each imported function was independently located and named against SF2's
prototype and retail evidence.
The C bodies and minimal partial layouts were adapted into this repository
under the SF1 project's MIT license. The SF2 build then independently compiled
each C body with the pinned PS1 toolchain and compared its linked function
bytes with the supplied SF2 retail bytes. All twenty-six matched exactly.

| Function | SF2 retail location | Exact bytes | Scope |
| --- | --- | ---: | --- |
| `EGSDisplayDeleteMovie` | `0x80012794` | 24 | main |
| `EGSDisplayFogOn` | `0x80015CB4` | 16 | main |
| `EGSDisplaySetFogColor` | `0x80015CC4` | 56 | main |
| `EGSDisplayGetHAWithType` | `0x80015DC8` | 68 | main |
| `EGSDisplayHAStop` | `0x80015FF0` | 160 | main |
| `EndFlash` | `0x80016BC0` | 32 | main |
| `EGSDisplayPointSourceInit` | `0x8001755C` | 20 | main |
| `EGSDisplayPointSourceFrame` | `0x80017570` | 8 | main |
| `EGSDisplayPointSourceParams` | `0x80017578` | 12 | main |
| `EGSDisplayFlashlightParams` | `0x8001768C` | 16 | main |
| `EGSAnimGetBox` | `0x80017E3C` | 80 | main |
| `EGSMath_VectorINTtoFIX` | `0x80022940` | 56 | main |
| `EGSMathINT_Solve2LinearEquationsIn2Unknowns` | `0x80023508` | 148 | main |
| `EGSMemAvail` | `0x80025AC0` | 16 | main |
| `EGSHogGetBlockCount` | `0x80026D04` | 36 | main |
| `GameSysIsTime` | `0x8002C7DC` | 28 | main |
| `SpriteSetMultiXY` | `0x800568A4` | 120 | main |
| `InterfaceSetRadarWorldRadius` | `0x80057DF8` | 132 | main |
| `SysSoundIsXAPlaying` | `0x8008D804` | 32 | main |
| `CobjAddCollisionBoxGobj` | `0x800975AC` | 80 | main |
| `CobjRemoveCollisionBoxGobj` | `0x800975FC` | 32 | main |
| `AddFaceToFaceList` | `0x8009AF88` | 64 | main |
| `UnpauseTerrainStream` | `0x800A4A70` | 20 | main |
| `TextComputeChecksum` | `0x800A7938` | 48 | main |
| `GsInitCoordinate2` | `0x800F3FF0` | 112 | main |
| `EGSFrameLinkParent` | `BIN/INIT.OVL` offset `0xDE7C` | 52 | overlay |

The twenty-five main routines total **1,416 exact bytes**. The overlay routine adds
**52 exact bytes** outside that main-code scope. `EGSFrameLinkParent` also
appears at `0x801CA40C` in the retail executable's embedded overlay copy;
the `INIT.OVL` file offset, not an assumed runtime overlay load address, is
the target used in this batch. The four shared retail overlays are identical
between Disc 1 and Disc 2, so this code evidence applies to both discs.

The five round-25 display helpers were adapted from SF1's
`src/recovered/upstream_named_reuse.c` (now pinned at SF1 commit `163ce1d`),
then compiled against both SF2 discs
for 88 exact bytes. Their SF2 January map names confirm the boundaries.
`EGSDisplayFlashlightParams` also occurs as an internal suffix at
`0x80012C9C`, which is not a retail direct-call entry. Its attributed entry
`0x8001768C` is a direct-call target and sits in a 120-byte exact mapped
`FlashlightInit`/`FlashlightFrame`/`FlashlightParams` neighborhood.
No unique-byte-hit claim is made for that 16-byte function alone.

Round 64 adapts the radar arithmetic from pinned SF1 `969baeb`:
`src/recovered/interface_radar.c` independently matches SF2's complete
132-byte native and named January bodies. Its two absolute SH stores,
not SF1's GP stores, explain the eight-byte difference. A minimum
four-byte short-pair view preserves adjacent fields, wrapped radius
shift, both signed divisions before both stores, and the full second
quotient return. Native divide traps remain; no fallback is introduced.
No 124-byte cross-game byte equivalence or original array declaration
is asserted.

Round 65 adapts only the new HA-stop source from SF1 `2bc0ef2`.
The 160-byte parent independently matches both actual SF2 executables
and its full named January interval using existing GetHA/ListRemove
bindings. A mutable minimum 48-byte payload view preserves the optional
three-word callback, full word at `+36`, post-callback node reload,
signed-halfword invalidation and flags mask. Absent lookup returns 45;
success returns zero. Existing SF2 GetHA68/ListRemove172 and canonical
Hip76 stay unchanged and counted once; SF1's different list-remover
bodies and the callback receive no extra C credit.

The SF3 decomp's named retail functions were also searched against SF2 retail
main code. Twenty-five additional functions have one aligned exact SF2 hit;
a later table-hook import and two retreat predicates instead require
SF2-specific relocations and observed field adaptations. Three Hog helpers
also require genuine closed-jump/call relocation and alias-sensitive views.
A later pause predicate uses an independently bound scalar view of an existing
SF2 state word. Three later SDK imports include a separately adapted
80-byte packet-free variant. Two later ports add the 20-byte angle setter
and 124-byte HMD request, followed by the 88-byte camera-gated life/color
initializer, 40-byte direction reset, 112-byte HMD sort offset and
88/72-byte point-source controls, four graphics controls totaling132,
and32/36-byte frame-node/local-rotation wrappers, then two80-byte frame readers
and one176-byte local-axes reader, then the204-byte position setter,
the16-byte SDK video getter,80-byte arccos,88-byte linear-parameter wrapper,
two MIDI pause stores totaling28 bytes, three event controls totaling40,
the24-byte XA constructor with20-byte raw callback setter,
the24-byte full-word queued-XA predicate, and the20-byte signed
game master-volume getter with40-byte ordered flush-XA wrapper,
and the56-byte signed-low-word reverb argument wrapper.
All sixty-six C bodies were adapted under SF3's MIT license
and independently compiled at the SF2 addresses. Both retail discs match
the resulting bytes exactly.

| SF3-derived function | SF3 retail | SF2 retail | Exact bytes |
| --- | --- | --- | ---: |
| `a_prim` | `0x80013114` | `0x80013000` | 64 |
| `EGSDisplayPacketAreaFree` | `0x80015D50` (108-byte variant) | `0x80015910` | 80 |
| `EGSDisplayHAGetHipMotionArray` | `0x80016268` | `0x80015E0C` | 76 |
| `EGSDisplayGetPointSector` | `0x80017108` | `0x80016CAC` | 208 |
| `EGSDisplayPointSourceOn` | `0x800179E0` | `0x80017584` | 88 |
| `EGSDisplayPointSourceOff` | `0x80017A38` | `0x800175DC` | 72 |
| `EGSDisplayFlashlightFrame` | `0x80017AD4` | `0x80017678` | 20 |
| `EGSDisplaySetCollideXZ` | `0x80017C50` | `0x800177F4` | 16 |
| `EGSDisplaySetCollideY` | `0x80017C60` | `0x80017804` | 12 |
| `EGSDisplayInfraredOff` | `0x800198C0` | `0x800194F8` | 52 |
| `EGSDisplayHMDSortOffset` | `0x80019B94` | `0x800197D0` | 112 |
| `EGSDisplayRequestAnimateHMD` | `0x8001AAA8` | `0x8001A740` | 124 |
| `EGSDeviceGraphicsSetColorMode` | `0x80021F24` | `0x80021780` | 44 |
| `EGSDeviceGraphicsGetColorMode` | `0x80021F50` | `0x800217AC` | 20 |
| `EGSDeviceGraphicsSetResolution` | `0x80021F64` | `0x800217C0` | 36 |
| `EGSDeviceGraphicsGetResolution` | `0x80021F88` | `0x800217E4` | 32 |
| `EGSMathINT_SolveLinear3VectorEquationForParameters` | `0x800245D8` | `0x80023E34` | 88 |
| `EGSFrameUpdateNode` | `0x80024C14` | `0x80024470` | 32 |
| `EGSFrameRotateLocalYXZ` | `0x8002504C` | `0x800248A8` | 36 |
| `EGSFrameGetOrientation` | `0x80025758` | `0x80024FB4` | 80 |
| `EGSFrameSetPosition` | `0x800258D4` | `0x80025130` | 204 |
| `EGSFrameGetLocalZ` | `0x800259DC` | `0x80025238` | 80 |
| `EGSFrameGetLocalAxes` | `0x80025A2C` | `0x80025288` | 176 |
| `EGSHogGetBlock` | `0x800276D4` | `0x80026D28` | 112 |
| `EGSHogGetBlockSize` | `0x80027744` | `0x80026D98` | 104 |
| `EGSHogGetBlockInfoFromHeader` | `0x80027AB8` | `0x8002710C` | 304 |
| `EGSGeometry_GetFuzzyDistancePoint2Point` | `0x80027D88` | `0x800273DC` | 148 |
| `EGSMathArccos` | `0x80029E88` | `0x800295D4` | 80 |
| `SysIsPaused` | `0x8002C7BC` | `0x8002BCF4` | 48 |
| `GameSysTableHook` | `0x8002D2BC` | `0x8002C7F8` | 24 |
| `GameCameraGetPrimaryGobj` | `0x800321EC` | `0x80031724` | 12 |
| `GameCameraRequestCut` | `0x8003636C` | `0x8003584C` | 12 |
| `iSniperGetHighestSetMode` | `0x800496CC` | `0x80048548` | 64 |
| `JoystickGobjIsInRetreat` | `0x80051864` | `0x80050304` | 88 |
| `JoystickGobjIsInFullRetreat` | `0x800518BC` | `0x8005035C` | 88 |
| `iJoystickGobjIsInRegularOrFallingRunAnimation` | `0x80052FF4` | `0x80051A94` | 112 |
| `movementGobjIsStopMoving` | `0x800686C4` | `0x80066270` | 144 |
| `MovementBasicInfoReset` | `0x80068874` | `0x80066420` | 156 |
| `MovementBasicInfoUpdate` | `0x80068910` | `0x800664BC` | 204 |
| `MovementBasicInfoUpdateCurrent` | `0x800689DC` | `0x80066588` | 136 |
| `ParticleInitAngle` | `0x8006F930` | `0x8006D4C0` | 20 |
| `ParticleInitLifeColorNoInfrared` | `0x8006F944` | `0x8006D4D4` | 24 |
| `ParticleInitLifeColor` | `0x8006F95C` | `0x8006D4EC` | 88 |
| `ParticleInitDirectionZero` | `0x8006FA78` | `0x8006D68C` | 40 |
| `iTranslateString` | `0x800A8464` | `0x800A58AC` | 132 |
| `TextSpriteInitialize` | `0x800A86B4` | `0x800A5AFC` | 76 |
| `iTextGetWindowOffsets` | `0x800A96CC` | `0x800A6AE0` | 156 |
| `ShadowCalculateProjectionMatrixTranslation` | `0x800B2488` | `0x800AF91C` | 100 |
| `iFaceCollisionClearOutTempProximityBits` | `0x800B7230` | `0x800B4000` | 52 |
| `AddPrim` | `0x800F6F20` | `0x800F41B0` | 60 |
| `GetVideoMode` | `0x800F8FF8` | `0x800F6228` | 16 |
| `snd_ToneOwnerProc` | `0x800FCB1C` | `0x800FA7AC` | 48 |
| `snd_RegisterXABlockWithLoc` | `0x800FCC30` | `0x800FA8C0` | 24 |
| `snd_MuteMIDIChannel` | `0x80100964` | `0x800FDBD0` | 24 |
| `snd_UnmuteMIDIChannel` | `0x8010097C` | `0x800FDBE8` | 28 |
| `snd_PauseAllMIDIStreams` | `0x80100B10` | `0x800FDD7C` | 16 |
| `snd_UnpauseAllMIDIStreams` | `0x80100B20` | `0x800FDD8C` | 12 |
| `snd_UnlockEventProcessing` | `0x80107E68` | `0x80105134` | 12 |
| `snd_PauseAllSoundEvents` | `0x80107E74` | `0x80105140` | 16 |
| `snd_UnpauseAllSoundEvents` | `0x80107E84` | `0x80105150` | 12 |
| `snd_XAFunctionsNeeded` | `0x800FB5E4` | `0x800F9274` | 24 |
| `snd_SetXACallbackFunction` | `0x800FB6C4` | `0x800F9354` | 20 |
| `SysSoundIsXAQueued` | `0x80090B64` | `0x8008E320` | 24 |
| `SysSoundGetMasterVolume` | `0x8008F4F4` | `0x8008CCB8` | 20 |
| `SysFlushXA` | `0x8008F508` | `0x8008CCCC` | 40 |
| `SysSoundSetReverbDepth` | `0x80090B7C` | `0x8008E338` | 56 |
| `SysSoundSetShootingExciteLevel` | `0x8009107C` | `0x8008E838` | 52 |
| `DamageInit` | `0x8008B8F4` | `0x800892B8` | 28 |
| `LevelTimerSetParameterAndDeath` | `0x8002E7C4` | `0x8002DCD4` | 32 |
| `LevelDoRestart` | `0x8002E3B8` | `0x8002D8D0` | 68 |
| `LevelGetModel` | `0x8002E028` | `0x8002D4B4` | 72 |
| `LevelRemoveContactMeiXingMsgForRadio` | `0x8002F160` | `0x8002E670` | 68 |
| `iLevelAddingObjectiveMsgDelayedByXA` | `0x8002F118` | `0x8002E628` | 72 |
| `EGSDisplaySetTerrainFog` | `0x80016158` | `0x80015CFC` | 28 |
| `EGSDisplayRegisterLevel` | `0x80012780` | `0x800126F8` | 12 |

Together, the SF1 and SF3 imports account for **6,576 exact main-code bytes** in
100 functions, plus **52 overlay bytes** in one function. The original fourteen
SF3 sources are present in commit `45735b7`; `iTextGetWindowOffsets` comes
from `4ac8236` and preserves the byte sign extension and LO dependency needed
for the full 156-byte retail match. All were independently verified against
SF2 retail on both discs.

Round 117 independently validates only public SF3 shooting52 from
`cb4e0e6def19e1c2d117eeb411ee9d8795dfaaa5`, source blob
`80c9a1035aeef52db420f1682dd376ea341aec1c`, header
`7edcde60aaa69546a462988b89caa9c3fe3f7306` and ledger
`7c5becd0cd1efd7029681ff3db30297252316d17`. Before selecting
that public C, own R115 qualified full native callback12/root52
context64 uniquely on all three inputs, with both MAP12/52
boundaries, executable/MAP hashes, real startup GP/BSS and
current279/574 prior private JSON native-interval gates.
Only two genuine GP-SB fields, code LUI20/ADDIU24 and JAL40
vary; every other word stays fixed. The materialized entry points
back12, and callback SB0/root SB1 bind the same minimum1 byte.
Fresh canonical `iMaybeTextUpdate`172 and its genuine JAL92
independently bind the known Queue entry, not its service body.
Native hashes, MAP bounds and current279/578 metadata gates
are refreshed before the first proper C compilation.

The old R115 stop was before compilation, not a failed C retry.
General tooling-only `c9bad7279d33b371ac9fce26cf072fd62b338921`
was separately published after13 guards and unchanged279 ELF
hashes. It permits compiler-proven `.extern size1` data at its
genuine byte address while reserved `_gp` remains word aligned.
There is no candidate address rule, fabricated array base,
packed struct, qualifier, compiler flag or linker workaround.
Only include and alias prefixes change in the public source;
the existing SF2 three-word Queue caller view is reused unchanged.
First ordinary private6.1568162s and identical first public
6.186288s whole52 match all three inputs with default CDK/G8
and existing native-SDA/real GP, without PSX retry or variants.

The body stores byte1 at actual `0x8011F1A7`, January
`0x8011D060`, then passes raw code entry actual `0x8008E82C`,
January `0x8008CD3C`, full10 and full0 to known Queue entry
actual `0x80013610`, January `0x8001359C`. These are authored
byte/address/call views, not original global or callback types,
ownership, initial contents, units, timing, status, formal
returns, prototypes or ABI. All13 instructions are reachable,
RA36/SP40/JR44/NOP48, with no alignment credit. Only root52
counts: callback12, Queue entry, canonical caller172, boot and
data add none. All279 old rows/bodies/APIs, own187 /21,432
and all unrelated private holds remain unchanged.
SF3-derived totals become67 main /4,780.

Round 118 independently validates only public SF3 `DamageInit`28
from `4f5644d83fb6db043086b1127cf691e0bff02e14`, source blob
`91d37c69742d3ea2c5d9b6632c891eb83bcc1abf`, header
`5f4368191d06079c7a6417cd835b35c6dfc214b6` and ledger
`501e5e7c3567ccaa32deaabb6b41504d295db5c9`. Before reading
that public C, full canonical-setters32/root28 context60 is
freshly unique on all three SF2 inputs, both MAP orders give
16/16/28 extents, and executable/MAP hashes, real startup GP/BSS,
canonical setter32 hashes/bindings and current280/594 prior JSON
native-interval gates pass. Only eight genuine GP fields vary;
all other words stay fixed. R113's initializer28 was native
reference only, not a held or failed C attempt.

The two root word stores co-bind existing canonical callback
slots actual `0x8011F18C`/`0x8011F190`, January
`0x8011D044`/`0x8011D048`. They receive FULL zero words,
then separate bytes actual `0x8011F8EE`/`0x8011F8ED`,
January `0x8011D77A`/`0x8011D779`, receive0 and16.
Only include and byte-alias prefixes change in the public C;
existing SF2 word aliases and types are reused. First ordinary
private6.440689s and identical first public6.3787573s whole28
match all three inputs with default CDK/G8 and existing native-SDA/
real GP, without PSX retry, variants, qualifiers or forcing.
Both unaligned byte externs have compiler size1 evidence;
the general validator and reserved `_gp` guard are unchanged.

These are minimum word/byte and authored void views, not original
global or callback types, boolean storage, capacity/limits, units,
timing, ownership, runtime initial contents, status, formal returns,
prototypes or ABI. BSS membership alone makes no such claim.
All seven root instructions are reachable: LI16 at0, SW4/SW8,
SB12/SB16, JR20/NOP24. Only28 receives C credit; canonical32,
boot, data and alignment receive none. All280 prior rows/bodies/
APIs/tools/profiles, own187 /21,432 and unrelated private holds
stay unchanged. SF3-derived totals become68 main /4,808.

Round 119 independently validates only public SF3
`LevelTimerSetParameterAndDeath`32 from
`16315e85bc7e958925637baac8ed22a3fc654293`, source blob
`c6632d3bb4bf150264cbf8988813da78e1f018a2`, header
`24063767e42403532d6fd791a45c7dc74862e86a` and ledger
`5d75f0e6b1ff3321ea5e652181baebcc9a4c115f`.
Before reading public C, whole32 is strictly unique on all
three SF2 inputs; both MAP orders give32 and executable/MAP
hashes, real startup GP/BSS and current281/607 prior JSON
native-interval gates pass. Only real LUI0/LW4 and LUI16/LW20
immediates vary. NOP8, SB-A0 at45, JR24 and SB-A1 at18 in
the return delay slot remain fixed. The native audit distinguishes
generic addresses in seven authenticated SF3 executable manifests
from SF2 addresses; their explicit SF2 retail/prototype references
and all unknown/SF2 metadata remain checked. No held C, filenames,
body-based exclusions or loosened native masks are involved.

Both pairs bind the same minimum4 raw-address word, actual
`0x8011F6C4`, January `0x8011D564`. It is reloaded after the
first byte write. Full A0/A1 inputs contribute only their low8,
stored at dynamic-base offsets45 then18 using each loaded word.
Only include and alias prefixes change in the public C.
First ordinary private4.7551785s and identical first public
5.5299819s complete32 match all three inputs with default
CDK/G8/G0 and no root GP, PSX retry, new flags, types, qualifiers,
variants, asm, barriers, constraints, forcing or tool changes.
The reload is natural byte-aliasing behavior, not a volatile or
barrier workaround. These authored raw-address/word/byte views
do not establish original global/pointer/pointee types, bounds,
capacity, nullability, ownership, field meaning, units, initial
contents, status, formal returns, prototypes or ABI.
All eight instructions are reachable; no alignment adds credit.
Only32 counts: neighbor140, boot and data add none.
All281 prior C/rows/APIs/tools/profiles, own187 /21,432 and
unrelated private holds remain unchanged.
SF3-derived totals become69 main /4,840.

Round 120 independently validates only public SF3 `LevelDoRestart`68
from `89cc0a772809e73ddde0fa583d28b0d24922a037`, source blob
`4036de2bcaf0aed1264a0b93a50fea64ebf29513`, header
`9c136ef4cf0443d6a73041ae5840e1d1c73a3105` and ledger
`2cd7ca33fa43f5faf19578338213b0007166f01e`.
Before public C, complete68 is unique on all three SF2 inputs;
both MAP orders give68 and executable/MAP hashes, real startup
GP/BSS and current282/621 prior JSON native-metadata gates pass.
Only genuine JAL8/16/28/36/44 targets vary; all other words stay fixed.
Fresh full canonical `SysHalt`12 hashes bind the last call.
Canonical pause native context has actual240 but DISTINCT January164
bytes: each full hash and its genuine `InterfaceForceOff` call
independently co-binds the third call, without cross-size C credit.
The other three callees remain entry-address references only.

Only include and alias prefixes change in the public C; existing
SF2 `InterfaceForceOff`/`SysHalt` caller views are reused unchanged.
First ordinary CDK68 differs only at32: MOVE-A1-from-A0 instead
of native MOVE-A1-from-zero, in both actual and original.
One unchanged-source existing public PSX profile, first private
5.1532313s and identical first public8.5247898s, matches whole68
on all three inputs. There are no new flags, types, qualifiers,
variants, asm, barriers, constraints, forcing or tool changes.
The ordered calls use two nullary views, `(0,0)`, full-word0
and canonical halt full3. These authored views establish no
original SDK/game prototypes, returns, status, runtime guarantees
or ABI. The fourth entry does not transfer original
`LevelSetMidiFlag`100's name, body or types, or earn actual16 C credit.
All17 instructions are reachable: RA52/SP56/JR60/NOP64.
Only68 counts; canonical12, pause context240-vs-164, entry references,
boot, data and alignment add none. All282 prior C/rows/APIs/tools/
profiles, own187 /21,432 and unrelated private holds remain unchanged.
SF3-derived totals become70 main /4,908.

Round 121 closes an untried own NPC getter lead before C:
both MAP orders give `NPCDebugGetNoDamageFlag`12 followed by
`NPCGetMoveMode`564. Strict whole576 is unique in January but
absent from both actual discs; generic getter12 has two hits
per input and does not establish identity. There is no actual
data binding, body/type import, compiler attempt, credit or
public source change, and no global function-absence claim.

Round 122 independently validates only public SF3 `LevelGetModel`72
from `2cd163d6d41490f9c6963577cc74c21f73f7dbad`, source
`9c541e45d7510c3a0ce7c2707c109710fa0353ea`, header
`d81a88ca8d580cb26b751c6f40baaa59bd888504` and ledger
`0e3f2a53a9fa26b36a7ebe97f3347a332df66b39`.
Before public C, complete72 is unique on all three SF2 inputs;
both MAP orders give72 and executable/MAP hashes, real startup
GP/BSS and current283/638 prior JSON native-metadata gates pass.
Only genuine LUI20/LW24 address immediates and JAL32 vary;
all other words, branches and delay slots remain fixed.
Original both-MAP `gPermHogFile` labels the loaded word only.

Only include and alias prefixes change in the public C.
The existing single-function worker's header mirrors minimum
authored word/address/caller views. First ordinary private
7.9960512s and identical first public7.7294451s whole72 match
all three inputs with default CDK/G8/G0 and no root GP,
retry, variants, new flags, types, qualifiers, asm, barriers,
constraints, forcing or tool changes.
The minimum4 full raw-address word is actual `0x8011F60C`,
January `0x8011D4B4`. It and unchanged full A0 and the same A1
word address reach actual callee entry `0x80026E00`,
January `0x80026E88`, whose body/identity remain unclaimed.
Full raw V0 is retained; iff nonzero the root writes full zero
through original A1, otherwise it makes no root store, then
returns unchanged full V0. No result normalization or guard is added.
These authored input/result/word-address/call views establish
no original global/pointee/output types, valid header, model
format/layout, bounds, allocation, ownership, prior contents,
nullability, output-only extent, status, runtime guarantees,
prototype or ABI. Callee effects are not characterized.
All18 instructions are reachable: RA52/S056/SP60/JR64/NOP68.
Only72 counts; callee entry, boot, data and alignment add none.
All283 prior C/rows/APIs/tools/profiles, own187 /21,432 and
unrelated private holds remain unchanged.
SF3-derived totals become71 main /4,980.

Round 123 reconstructs only own death-distance48, not peer C.
Fresh canonical menu getter12/root48 context60 is uniqueALL3,
with both MAP12/48 bounds, hashes, real GP/BSS, current284/649
metadata gates and canonical getter12 full hashes/word bindings
before first C. R114's root48 was native reference only, not a
failed or held C attempt. One unchanged existing PSX profile
matches whole48 after the first ordinary CDK's branch/arm-order
nonmatch; no source variants or new flags/types/barriers/tools
are introduced. The signed selector returns constants1024/2112/
704 for observed9/17/otherwise, without original global-type,
level-domain, units, timing, ownership, initial-value or ABI claims.
Only48 earns C credit; getter12, boot, data and alignment add none.
Shared97 /6,448 and all peer-derived totals remain unchanged.
All284 prior C/rows/APIs/tools/profiles and unrelated private holds
stay unchanged.

Round 124 independently validates only public SF3
`LevelRemoveContactMeiXingMsgForRadio`68 from
`df47c41af722cab9b25e5b0ec1c5c7c0c28863c3`, source
`d27333f4229dc0b43bfa203e7496ce438bdbb3e6`; immutable header
and ledger pins are recorded in the verified manifest row.
Before public C, full120 native context and independent root68
are each unique on all three inputs, with both MAP68/52 extents,
executable/MAP hashes, real GP/BSS and current285/663 prior JSON
native-interval gates. Only four genuine GP fields, code LUI36/
ADDIU40, neighbor native LUI84/LW88 and JAL8/44/96 vary;
all other words, branches and delay slots remain fixed.
The four LBU/SB fields bind minimum1 byte actual `0x8011F5C4`,
January `0x8011D46C`. Code entry points back72, without any
callback-body/type/extent claim. Native neighbor52 is context
only: its farword address is decoded, never its data contents or C.

Only include and alias prefixes change in the public C.
First ordinary CDK68 differs at scheduling words28/36/40.
One unchanged existing public PSX profile, first private6.4741075s
and identical first public5.9721072s, matches complete68 on all
three inputs with existing native SDA/G8 and real GP, without
new flags, types, qualifiers, variants, asm, barriers, constraints,
forcing or tool changes. Header mirrors minimum authored byte,
address-only code and caller views. The unknown-length raw code
entry view retains default word alignment; it is not a fabricated
array size/base or a callback-type/extent assertion.

First entry-only call actual `0x800A9F58`, January `0x800A8174`,
receives full0. Then the byte is read; if nonzero, it is cleared0
before queue entry actual `0x8002C5EC`, January `0x8002C834`,
receives code entry actual `0x8002E628`, January `0x8002E8B8`,
full40 and full0. No original byte/bool type, owner/prior contents,
callback/callee body or type, formal return/prototype/ABI, units40,
scheduler semantics or MeiXing runtime guarantee is inferred.
All17 root instructions are reachable: RA52/SP56/JR60/NOP64.
Only68 counts; neighbor52, callback/callee entries, boot, data
and alignment add none. The separate private UNLINKED52 C is
unread/unretried; its GP-range gate and holds are not worked around.
All285 prior C/rows/APIs/tools/profiles, own188 /21,480 and
unrelated private holds stay unchanged.
SF3-derived totals become72 main /5,048.

Round 125 independently validates only public SF3
`iLevelAddingObjectiveMsgDelayedByXA`72 from
`3fd24df6279f59c70626ddde08fe01720814cef5`, source
`10002c8bda8eed56927abf96059fa2c864c0a054`, header
`df7ee163094ba6c73d9c8207c91e91ebc3e889ce`, ledger
`f0d1bddf6c8ced1f04918c1140822180c985c4c7`.
Before public C, full192 callback72/radio68/neighbor52 context
and independent root72 are each unique on all three SF2 inputs;
both MAP72/68/52 extents, executable/MAP hashes, real startup
GP/BSS and current286/677 prior JSON native-interval gates pass.
Only four genuine GP fields, four real LUI pairs, five JALs
and closed J40 to56 vary; every other word/branch/delay slot
stays fixed. Fresh canonical radio68 full hashes and its four
contact-byte, Queue, first-callee and callback-entry bindings
independently fix this root's self address and Queue entry.
Previously callback ENTRYONLY, it is now separately complete72,
not a borrowed extent or a held C retry.

Only include and alias prefixes change in public C; the existing
SF2 Queue caller view is reused unchanged. First ordinary private
10.6372403s and identical first public7.8226117s whole72 match all
three inputs with default CDK/G8/G0 and no root GP, retry,
variants, new flags, types, qualifiers, asm, barriers, constraints,
forcing or tool changes.
Minimum1 byte actual `0x8011F6D0`, January `0x8011D570`,
nonzero queues raw self entry actual `0x8002E628`, January
`0x8002E8B8`, full1 and full0 through existing Queue entry
actual `0x8002C5EC`, January `0x8002C834`. Zero instead
calls other ENTRYONLY actual `0x8002E5E0`, January `0x8002E870`,
with full0. The root makes no direct data store or direct recursive
C call. These authored byte/void/caller/raw-code-address views
establish no original bool/XA state, units, scheduler/runtime
guarantees, callee body, formal return/prototype/callback type or ABI.
All18 instructions are reachable: closed J40 to56, RA56/SP60/
JR64/NOP68. Only72 counts; canonical radio68, neighbor52, callee
entries, boot, data and alignment add none. All286 prior C/rows/
APIs/tools/profiles, own188 /21,480 and unrelated private holds
stay unchanged. The separate52 UNLINKED body and math/SDK holds
remain unread/unretried; no farword data contents are read.
SF3-derived totals become73 main /5,120.
Fresh full actual build256.039s and independent every-ELF comparison
to both actual discs0.217s retain all286 old complete ELF hashes,
C/rows/APIs/tools/profiles. The measured report has1,961 candidate
entries and429 units, with main286 /28,016 and overall287 /28,068.

Round 127 adds only own frame-init8, not a peer import, after
full64 uniqueALL3/BOTHMAP8+56/hashes/realGP/current287/689 metadata
gates. First ordinary private and identical public whole8 match
with default CDK/G8/G0; generic empty8 is not identity and its
authored void view claims no original ABI/runtime initialization.
Reference request-move56 has zero C credit. All99 shared rows/
6,588 bytes and private holds remain unchanged; public SF1
square-root pair240/96/48 native-only closure adds no import.

Round 128 independently qualifies public SF3 terrain-fog28 from
`1eeb1d440285166285bed0e1541337b91c94806f`, source
`f49f7e02a961a05605e4992b829012b1f1a145d0`, header
`b762332536ef6f8f78af0a78e8b46832e896a695`, ledger
`9b2d84a305867f4a4f90883ed07c12ae3ce3ae44`.
Before public body and C, complete100 canonical fog16/color56/
root28 and independent28 are unique on both actual inputs
and January; both MAP16/56/28 extents, full executable/MAP
hashes, real startup GP, current288/699 prior native-JSON
intervals and fresh canonical leaf hashes/actual-original
addresses pass. Only GP store88 (root16) varies; all shifts,
signed extension, ADDU registers and delay slots stay fixed.

Foreign SF3 generic `sf2_prototype_address` denotes disc4,
not January. The initial local stale-address interpretation
of color56 at disc4 `0x80015C60` is corrected as an executable
namespace distinction, not a peer metadata defect. Fresh SF2
both-MAP bounds and full56 hashes establish January `0x80015C30`
and actual `0x80015CC4`. Explicit January/actual SF2 references
remain checked; foreign generic fields retain disc4 scope,
unknown metadata remains conservative, and historical records
are untouched. No source, native-mask, profile, public tool
or private-body workaround is used.

Only include and alias prefixes change. First ordinary private
5.8408479s and identical first public5.1314051s whole28 match
ALL3 with existing CDK/G8/native SDA/real GP; no PSX retry,
variants, new flags/types/qualifiers/asm/barriers/constraints/
forcing/tools. Store unsigned modulo32 `(fullA1 << 16)` plus
sign-extended low16 A0, not OR, to minimum4 aligned word
actual `0x8011EC84`, January `0x8011CAEC`. Both MAP labels
`gTerrainFog` do not establish original global/argument types,
units, owner/prior contents, formal returns/prototype/ABI;
no guard, normalization, dereference or extra store is added.
Seven instructions are reachable, JR20/NOP24, no alignment.
Only28 counts; canonical72/boot/data/alignment add none.
All288 prior rows/C/APIs/tools/profiles, own189 /21,488 and
private frame/GPU/math/SDK holds stay unchanged/unread/unretried.
SF3-derived totals become74 main /5,148.
Fresh full actual build269.694s and every-ELF comparison against
both actual discs0.257s retain all288 prior complete ELF hashes.
Measured main totals are288 /28,052, overall289 /28,104;
the report has1,962 candidates and432 units.

Round 129 independently qualifies public register-level12 from
`e6268a786c98d86f3ec9376b3fbc57a8b5c4485c`, source
`1c5f1e3c6285466cb5c5b690cfbfc57896ac2a6c`, header
`ff3054b411a02e465c609727d993b7be4655c56b`, ledger
`38ea88757381d7b2c735ed67a6eed146bc0896eb`.
Before peer body/C, full112 root12/reference Init100 is
uniqueALL3/BOTHMAP12-100/full executable-MAP hashes/current289/
709 prior native-JSON/real startup GP. Generic12 is not identity.
Only three true GP fields, reference LUI44/dynamic ADDU48/SW52
and five JAL20/28/68/76/84 vary; repeated76/84 fix the same
entry and all180/20/loop60-to44/register/stack/delay words stay
fixed. Init100 and its entries/halfwords/carrier are reference only.
Only include/alias prefixes change. First ordinary private7.7012294s
and identical first public4.7963643s whole12 match ALL3 with
existing CDK/G8/native SDA/real GP, no PSX retry/variants/new
flags/types/qualifiers/asm/barriers/constraints/forcing/tools.
Full raw A0 is stored once to minimum4 aligned word actual
`0x8011ECA0`, January `0x8011CB08`, no calls/dereference/
guard/normalization. Authored uint32/void/word views establish
no original global/argument/pointee types, bounds, owner/prior
contents, formal return/prototype/ABI or runtime guarantee.
Three reachable instructions/SW0/JR4/NOP8/no alignment count.
Only12 earns C; reference100/callees/carrier/halfwords/boot/data/
alignment add none. All289 old C/rows/APIs/tools/profiles,
own189 /21,488 and private holds remain unchanged/unread/unretried.
SF3-derived totals become75 main /5,160.
Fresh full actual build286.400s/every-ELF comparison to both
actual discs0.153s retain all289 prior complete ELF hashes.
Measured main totals are289 /28,064, overall290 /28,116;
the report has1,963 candidates and434 units.

Round 132 publishes independently implemented natural-halfword extern
validation separately as tooling-only `f7bc45f4`, adding zero C credit.
Consistent compiler size2 plus direct base LH/LHU/SH is required;17 guards
pass on both hosts, all290 prior complete ELF hashes/C/rows/APIs/profiles
and the report are unchanged. No foreign schema, layout or matching flags
are introduced. Round 133 then independently authors own SYSGameInit16:
full68/canonical frame64/MAP/hash/boot/current290+725 recursive native-JSON
gates precede the first ordinary C. Foreign public SYSGameInit24's seven
explicit January-native16 references are not prior SF2 C attempts or source
imports. First private8.0809759s and identical public5.0659743s whole16
match all three inputs with existing CDK/G8/native SDA/real GP, no retry,
variant, qualifier, barrier or new flags. Two distinct minimum2 halfwords
are cleared, with no original layout/type/count-unit/prototype/ABI claim.
Only16 earns own C; canonical116/boot/data/alignment earn none.
Own totals become190 /21,504; shared101 /6,628 and both peer-derived
totals stay fixed. Main is290 /28,080, overall291 /28,132.
Fresh full291 actual compilation355.473s and every-ELF comparison to both
actual discs0.227s retain all290 previous complete ELF hashes, C/rows/APIs,
tools and profiles. All17 guards, ByteMatch and provenance pass; the
measured report has1,963 candidate entries and435 code units.
Both actual peer heads are checked after each publication; all unrelated
stopped candidates remain unread/unretried.

Round 134 independently authors own `EGSDisplayRegisterFogScrim`20 from
the previously deferred native-only lead. Complete52 root20/NoSort32 is
strict uniqueALL3/BOTHMAP20-32/full executable-MAP hashes/boot GP/
current291+735 recursive native-JSON before C; no peer/private body,
header or API import. Only GP SW4/SB8 and reference JAL28 vary; all other
words/registers/stack/delays are fixed. First ordinary private5.2891527s
and identical public5.5932125s whole20 match ALL3/default CDK/G8/native
SDA/real GP/real compiler size1 byte proof, without retries, variants,
qualifiers, barriers, new flags/profiles/tooling or layout workarounds.
Full input word is stored at8011F4B4-Jan8011D35C, then byte1 at
8011EC9A-Jan8011CB02. Minimum4/1 views and MAP labels do not establish
original types/pointee sizes/Boolean/status/owner/priorcontents/prototype/
ABI/runtime guarantees. Five reachable root instructions/JR12NOP16
only earn20 C; native NoSort32/callee/boot/data/alignment earn none.
Own totals become191 /21,524; shared101 /6,628 and peer-derived totals
stay fixed. Main is291 /28,100, overall292 /28,152. All291 prior C,
rows, APIs, tools/profiles and unrelated stopped candidates are retained.
Fresh full292 actual compilation347.248s/every-ELF comparison to both
actual discs0.241s preserves every previous complete ELF hash. The measured
report has1,964 candidate entries and437 code units; the newly bounded root
changes the estimate, not the unchanged retail direct-call inventory.

Round 104 imports only the linear-parameter wrapper from sanitized
SF3 `4c1435df07c7b0471ada975ab87e785aa38c2762`, source blob
`0f2f45f447d0d35f7a2846d5a2a4454c7852b09b` and header
`cf2f1ef40329be6c217f2ce76c34f2545fa9530d`. BEFORE reading the
body, full native88 at actual `0x80023E34` / January `0x80023B7C`,
its genuine1772-byte provider at `0x80023604` / `0x8002334C`,
and reference104-byte helper at `0x8002359C` / `0x800232E4`
are each unmodified and unique on all three inputs. Both original
MAP orders, original hashes, canonical intervals and the old
scalar104/limiter56 hold intervals are independently checked.
Only one wrapper JAL, three provider JALs and its one closed J
to136, and two helper Js to96/92 relocate; every other instruction,
arithmetic LUI `0x8000`, threshold and branch stays fixed.

The source changes only its include path. Existing `int32_t` /
`uint32_t` word views read four16-byte-stride inputs' words0/4/8
(minimum60, not a vector16/padding/capacity claim), transpose all
twelve words into initialized local48, then pass the full output
pointer to the native provider's minimum24-byte six-word result.
Indexed reads never form an unused C pointer past minimum60.
All input copying precedes output writes, preserving aliasing.
The full provider result is returned unchanged without domain,
status, units, fraction-type or formal ABI assumptions. Its public
file-scope provider declaration is additionally made available in
the root header because the existing matching extractor drops
file declarations; this preserves proper types without tool or
flag changes.

FIRST ordinary private and identical FIRST public C reproduce
the complete88 on both actual inputs and the whole January
original with default CDK/G8/G0. The root closes with JR80/NOP84,
all22 instructions reachable and no alignment credit. Provider1772
and helper104 remain native references only. The latter is exactly
round81's held104, whose private C is neither read nor retried.
All263 previous rows, bodies and APIs, own184 /21,388 bytes,
and the original79 shared rows remain unchanged.

Round 105 selects only `SysSoundIsXAPlaying` from immutable SF1
`396f375740b9417a064bd22ea0272f44d1b57e93`, source blob
`7dbedbe6d4c0f380dc469751d64a4499d9bf119d`. Before selecting
that definition from its mixed59-function module, the full32
at actual `0x8008D804` / January `0x8008BEC8` is independently
unique on all three inputs. Its genuine JAL8 is bound to SF2's
whole56-byte `snd_PlayingXA`, not SF1's different12-byte callee.
The full56 plus adjacent canonical XA getter12, three individual
GP fields, real canonical GetTick call and startup GP are freshly
checked. Canonical and458 prior private JSON native-function
metadata interval checks find no root overlap; no held C is read.

The adaptation uses existing integer aliases, omits SF1's host
ownership marker and replaces its version bridge with the verified
SF2 native call. It preserves the full-word call result's low8
bits, not boolean normalization. The native provider declaration
is a typed call view, not an original SDK type or ABI claim.
FIRST ordinary private and identical FIRST public C match the
whole32 on both actual inputs and the complete named original
with default CDK/G8/G0 and no variants or forcing. All eight
instructions are reachable, including JR24 and real SP-delay28;
no alignment, SDK56, getter, boot or data receives extra C credit.
The other new SF1 voice80 lead has no named original-map candidate
and is excluded before definition analysis or C, not declared
globally absent. All264 prior C rows, bodies and APIs remain intact.

Round 106 imports only MIDI pause16 and unpause12 from sanitized
SF3 `5ddd0d7ae6971dbc09af1e03a58a72c562265689`, source
`d929cdf5b94f321cd61c76188e3a6da5c96e7f50`, header
`81e4d3506d169eb9fb3740597b39c36ff8d98691` and ledger
`61bbaf32c5911cd7cc21b01e3e9cbdcc06838ee1`. BEFORE the public
definitions are selected, the full324-byte StopMIDI296 / pause16 /
unpause12 context is unique on all three inputs at actual
`0x800FDC54` / January `0x800FB5C8`. Both MAP orders and hashes,
eight individual GP fields, five genuine JAL fields, closed J88
to156 and the fresh canonical voice28 at real JAL172 are checked.
The other four callees remain address references, not independent
callee identity, ABI or C claims. The generic setter pair28 occurs
twice on each input and is explicitly not an identity proof.
Canonical and471 prior private JSON native-function metadata
interval checks find no root overlap; no held C is read or retried.

The source changes only its include path and word identifier.
Our original MAP labels `0x8011D2EC` `gPauseMIDIPlayback` in both
orders; five parent/new stores co-bind actual `0x8011F444`.
This is a minimum4 unsigned word view, not an original C type,
boolean field, owner, contents, storage class, units, status or
SDK ABI. Real startup GP and the closed BSS loop are checked;
the word precedes that BSS range, so no BSS-zero or initial-value
claim is made. Its file extern is mirrored in the root header for
the existing selected-body extractor, without tool or type changes.
The void store APIs preserve full-word1/0 stores without inferring
an original formal return from scratch V0. FIRST ordinary private
and identical FIRST public C reproduce both complete16/12 bodies
on both actual inputs and the whole named original with default
CDK/G8, the existing native SDA profile and actual GP. All seven
instructions, including real return-delay NOPs, are reachable.
No parent296, callee, boot, data or alignment receives extra C
credit. All265 prior C rows, bodies and APIs remain intact.

Round 107 imports only the three event controls12/16/12 from sanitized
SF3 `68138047906da2c297b44708167c831e288f0eb6`, source
`27610587bfe41921f2e6beb557b3689f568ee9ac`, header
`61cd0c0d7be3b07155171cfbe28da560f42e5612`, ledger
`f40cbb8ff18d64235229022549fe412ee88f5b59`. BEFORE source selection,
full168 parent128+controls40 is unique on all three inputs at actual
`0x801050B4` / January `0x80102CB4`. Both MAP orders, six genuine
GP fields, JAL84 address, every other fixed word, startup GP/BSS,
canonical intervals and483 prior private JSON native-function metadata
files exclude overlap without reading held C. The generic pair28
repeats and supplies no independent function identity.

The only adaptations are the include and two word identifiers:
our BOTH MAP orders label January `0x8011D324` `gLockoutEventProcessing`
and `0x8011D328` `gSEventsPaused`. Parent40/100+Unlock128 stores
co-bind actual `0x8011F47C`; Pause144/Unpause156 co-bind distinct
`0x8011F480`. Authored minimum4 unsigned word views and void
store APIs preserve full zero/one/zero stores, not original SDK
types, booleans, return/status, owner, units, storage class, initial
values or ABI. Both words are before the freshly checked BSS range;
no zero-initialization claim follows. File externs are mirrored in the
root header for existing extraction, without new types or tools.
FIRST ordinary private and identical FIRST public C reproduce whole
12/16/12 on both actual inputs and the named original with default
CDK/G8, existing native SDA and real GP, without variants or forcing.
All3/4/3 instructions include real JR-delay NOPs, not padding.
Only40 receives new C credit; parent128, reference-only JAL84
callee, boot and data receive none. All267 prior C rows, bodies,
APIs and every private hold remain unchanged.

Round 108 imports only complete XA constructor24 and raw setter20
from sanitized SF3 `abe22270b3576a35b2fd044f6cf70764d0b9ab5a`
and `bd3dbed819e7e20efb94728e1dad7980dfafb1ef`, source blobs
`ca2e6ef0913aedb09f3ecf92870cb2a2e4b16885` /
`e0c4eb69480a08e6ea30d1ea1c93d9967a4a555e`. BEFORE definitions,
own whole244 is unique on all three inputs at actual `0x800F9274`
/ January `0x800F71D4`; both MAP orders, two real LUI-low pairs,
thirteen GP fields, three genuine JALs, closed J176 to196, fixed
JALR200, fresh SDK68+Tick12, real startup GP/BSS and canonical
plus496 private JSON native-function interval gates are checked.
Only include and identifier-prefix adaptations are made; the root
header mirrors file externs for the existing extractor.

The constructor stores raw Tick ENTRY `0x800F928C` into minimum4
handler word `0x8011F46C`; the incomplete extern byte array is an
ADDRESS-ONLY view, not code payload, function type, callback ABI
or data emission. Its void store API is not a boolean query.
The setter preserves ordered FULL raw A0/A1/A2 stores into
three separate minimum4 words `0x8011F3C4` / `0x8011FA48` /
`0x8011FA44`, without narrowing, dereferencing or invoking them.
Own MAP labels callback/frame/data at January `0x8011D26C` /
`0x8011D8D0` / `0x8011D8CC`; these labels do not establish original
C types, units, owner, allocation, formal returns or SDK ABI.
The handler label is absent here, not borrowed from the peer.
Authored aliases and void APIs do not claim initial values.
FIRST ordinary private and identical FIRST public whole24/20
match all three inputs with default CDK/G8: constructor default
G0/native LUI, setter existing native SDA/real GP, no variants,
new flags, qualifiers, barriers, asm, types, tools or ABI forcing.
All6/5 instructions including real JR-delay NOPs are reachable;
only44 receives new C credit. Tick200/JALR200, SDK56, getters,
boot and data remain references; all270 prior C rows, bodies,
APIs and every private hold remain unchanged.

Round 109 imports only full queued-XA24 from sanitized SF3
`5632681116c78abfaefcaade37b9d7856616b449`, source
`073aa1eca1b376ec02ba18defb21b124c69cb195`, header
`5970341ed6b59648dd68f9195ebd6b6a693feb16`, ledger
`a5559d6f41f25d8982e7d349c9509a13dddb5c71`. BEFORE definition
selection, whole80 query24/reference-wrapper56 is unique on all
three inputs at actual `0x8008E320` / January `0x8008C850`.
Both MAP orders, executable/MAP hashes, real LUI0/LW4 pair,
genuine context JAL56, every other fixed word, startup GP/BSS,
canonical intervals and511 prior private JSON native-function
metadata files are checked. The SDK target remains an address
reference only, not independent identity, body, type or ABI;
no held private SetVol source is read or retried.

Only the include and authored word identifier change. A FULL
minimum4 word at actual `0x80134D2C`, January `0x801362D4`,
equals `0xFFFFFFFD` for full1, otherwise0; the int32 word and
nullary predicate API do not imply low8, boolean storage,
original global type, queue-state machine, domain, initial value,
units, owner, allocation or ABI. The word is unlabelled here;
BSS membership is not a runtime initial-value guarantee.
File extern is mirrored for existing extraction without new
types/tools. FIRST ordinary private and identical FIRST public
whole24 match all three inputs with default CDK/G8/G0/native
LUI, no SDA, variants, flags, qualifiers, asm or ABI forcing.
All6 instructions include real JR16/SLTIU1 delay20, not padding.
Only24 receives C credit; reference56, SDK entry, boot and data
receive none. All272 prior C rows, bodies, APIs and private holds
remain unchanged.

Round 110 imports only two standalone public routines:20-byte game
master-volume getter from SF3 `f78f98fb584d759c30844d5b741c881e5c82a359`,
source `e0d6c5fbeeaae3878e91c7166147af8552c1f831`, header
`0de542ae7682250d8d6bc56484bd86c0940c6efb`, ledger
`d1c58ebc8b453b2c98d256dd797e5502054f466b`; and40-byte flush
from `4635e8eefb0da7cac3e962ed5c15b8a3182bff09`, source
`d1f0e9003784fc74c707eb45caac9e951a5b8b78`, header
`7f643840d1371e69c7fb4ac7a9a8db7e987d96b1`, ledger
`abb4a9aee11d8b20e3ceaeaadfab9081df9eda6a`. BEFORE public
definition selection, whole60 is unique on all three own inputs
at actual `0x8008CCB8`, January `0x8008B3E8`. Both MAP orders
give20/40, independent SDK112 and canonical Unpause20 are
freshly native-hash bound, startup GP/BSS and current canonical
intervals plus524 prior private JSON native-function metadata
files pass. Only the indexed LUI0/ADDU4/SIGNED LB8 pair and
genuine root JAL28/36 vary; every other word is fixed.

The getter sign-extends a byte from minimum1 base actual
`0x8011F1A4`, January `0x8011D05C`, plus FULL unmasked A0
index. Both MAPs name `mMstrVol`, not an original C declaration
or capacity. The authored int8 byte-address view, uint32 index
and int32 result are not unsigned, clamp, low8 index, bounds,
capacity, allocation, owner, units, scale, status or ABI.
The following40 preserves two ordered calls to independently
native-qualified SDK Unprepare112 actual `0x800F93E8`,
January `0x800F7348`, then existing canonical Unpause20 actual
`0x800A4A70`, January `0x800A2D54`. SDK112 varies only4 real
GP fields, real LUI88/SW92 pair and4 genuine JALs; its internal
callees are addresses only, not callee body/type/callback ABI.
The nullary SDK call view/void wrapper does not assert original
SDK prototype, formal return, status, runtime guarantee or ABI.
Getter20 JR12/NOP16 and flush40 LWra24/SP28/JR32/NOP36 are
complete reachable instructions, not alignment credit.

Only include and alias prefix change; two file externs are
mirrored for extraction without new types/tools. FIRST proper
ordinary private5.4210608s and identical FIRST public7.9122478s
whole20+40 match all three inputs with EXISTING public PSX
profiles/default G8/G0/root no GP, without new flags, SDA,
qualifiers, barriers, asm, variants or forcing. Only60 receives
C credit; SDK112, canonical Unpause20 and its unchanged barrier
C, boot and data receive none. No private SDK volume124,
Unprepare or other held body is read or retried; all273 prior
C rows, bodies, APIs and private holds remain unchanged.

Round 111 imports only standalone game reverb56 from sanitized SF3
`44681a4b06e1e940dfa668f81970358ed5b3655b`, source
`6fb2e388eb3dd2cf65d7a249c3fb86582d175284`, header
`e2fcf4a118b4b57e959dad8072d8b121ee5d365d`, ledger
`b89a6cccbecc13cffdcc483987b55e3ffa27f23b`. BEFORE definition
selection, whole56 and canonical query24/root56 context80 are
independently unique on all three own inputs at root actual
`0x8008E338`, January `0x8008C868`. Both MAP orders24/56,
EXE/MAP hashes, complete current query24 hashes, genuine
context LUI0/LW4 pair and root JAL32, every other fixed word,
startup GP/BSS and current275 canonical intervals plus539
prior private JSON native-function metadata files are checked.

The one authored call receives signed LOW16 of FULL A0,
signed LOW16 of unsigned32-wrapped60 times FULL A1, then
FULL word3. The uint32 input/void root and int32/int32/uint32
call view do not assert signed32 multiplication, float/clamp,
units, timing-scale, status, original SDK type/prototype, formal
return, runtime guarantee or ABI. Callee actual `0x800FCA6C`,
January `0x800FA3E0`, is an ENTRY ADDRESS ONLY, not a
reconstructed SDK body or original callable type. All14 root
instructions, LWra40/SP44/JR48/NOP52, are reachable, not
alignment. Canonical query24, callee entry, boot and data
receive zero additional C credit; no private SetVol body is read.

Only include and alias prefix change, with file extern mirrored
for existing extraction, no new types/tools. FIRST ordinary
private5.9764981s and identical FIRST public9.9748356s whole56
match all three inputs with default CDK/G8/G0/root no GP,
without new PS1 flags, qualifiers, barriers, asm, variants or
forcing. Unchanged public C also passes81 host UBSan authored
argument-word cases for low16 signs, unsigned wrap, third3 and
one call, not native SDK runtime/ABI. Host-only memset builtin
handling accommodates the unchanged PS1 uint32-count header
on host64 without changing matching profiles/declarations.
Only56 receives C credit; all275 prior C rows, bodies, APIs
and private SDK/math/frame/GPU holds remain unchanged.

Round 67 authenticates SF3 `8c0b570` source blobs and independently
compiles IR-off52, no-IR particle24 and an adapted packet-free80 against
both actual SF2 executables and all three whole named January bodies.
The particle entry is established in the complete mapped 44-byte
Angle20/NoIR24 reference context; the angle helper was reference-only in that round.
IR-off retains the full active word and flags read before the clear.
Packet-free preserves both wrapping counters and base/current words,
but has no SF3 state4/Push6 tail: 80 bytes are not equated with 108.
All scalar views are separately linked minimum words, not inferred
arrays or storage. The model-register12 source was excluded under the
then-current canonical label, corrected in round 71; no peer C import
or additional model credit was taken in that round.
Round 68 authenticates the two new source blobs at SF3 `55faadb`.
Their independently adapted public C matches both actual SF2 executables
and both complete named January intervals, adding 144 bytes once.
The angle setter now has its own complete 20-byte proof; its minimum
eight-byte scalar SDA view stores two low halves and one full word.
The 124-byte request at `0x8001A740` uses minimum root40/state44 views,
reads linked flags before all optional pointer tests and calls the genuine
animation entry only when all gates pass. Its clear-bit conditions do
not modify flags. Native placement is independently established rather
than copied from SF3's adjacent model/request pair. No units, complete
layout/allocation, model alias, animation callee or additional no-IR
body is credited.
Round 69 authenticates the new life/color source at SF3 `20298a8`.
Its independently adapted complete 88-byte C body matches both actual
SF2 discs and the whole named January interval. It reads canonical
camera flags at +6 before writing full life, uses bit `0x10` for the
signed nonnegative RGB-byte sum shifted right two then left eight,
preserves the full raw color otherwise and clears both trailing words.
The existing minimum camera view and four NoIR words are reused without
storage, alias or companion credit. Source attribution is SF3's pinned
body; SF1's public draft supplied only an RGB-sum idea, not its private
136-byte implementation or whole-C equivalence.
Round 70 authenticates the new direction-reset source at SF3 `69255b9`.
Its complete 40-byte relocated shape is unique in SF2 main code at
`0x8006D68C`; the adapted C independently matches both actual inputs
and the full named January body. Two SDA words and three absolute
array elements receive full 32-bit zero stores. The two four-byte
scalar views and incomplete array's minimum twelve-byte access do not
assert original allocation, type, capacity or units. The different
masked/fade neighborhood is reference context only and adds no C credit.
Round 71 corrects an own-core identity error, not shared C attribution:
`0x80019840`/12 is the callback setter, while the true model setter is
`0x8001A734`/12. The former retains its existing byte credit once; the
latter adds only 12 native bytes using the own retained assignment body.
Mapped data owners, paired initializer calls/HMD reads and the complete
model/request136 context disambiguate equal-looking GP setters.
Earlier model exclusions used the wrong label and did not establish
semantic identity. The authenticated SF3 `20e211d` Copy300/Change452
delta consumes already-canonical SF2 functions and adds no shared C.
Rounds 72-73 read only the newly published SF1 `1c2717d` sniffer-setter
delta and SF3 `cff560c` Post / `9ebcdd3` callback deltas. The SF1 context
is not an established SF2 setter; the two SF3 bodies are already
canonical here. No shared routine or duplicate bytes are added.
The private native initializer712 remains uncredited. Its three own
SF2 helpers debug12, clock52 and relocation68 independently match both
actual inputs and their complete named originals, adding 132 core
bytes only. Minimal data views and static address producers do not
credit a callback, dispatch stub, SDK service or parent implementation.
The newly authenticated SF3 `87c0cb5` sort-offset112 source is a next-round
lead only; its different January132 reference is not asserted equivalent.
Round 74 resolves that lead without equating the different January body.
The untouched SF3 `87c0cb5` sort-offset body matches both actual SF2
executables at `0x800197D0`/112 using the existing canonical camera root.
The preceding native return and following canonical callback bound the
entry; eight genuine main-code calls and the full reference CFG
corroborate its role. January `0x800192AC`/132 adds a real five-instruction
display-byte `+0x0B`/`0x20` guard after the flags early return.
It remains explicitly reference-only / not public-C equivalent.
Reference guard removal and internal-jump rebasing establish context,
not C credit: the final unchanged actual bytes are compared with
independently compiled public C.

The sort retains the full selected-display pointer comparison at camera
`+0x9C`, flags-word `+0x14` bit `0x01000000` signed-shift return before
adjustment, signed camera halfword `+0x1A2` or display byte `+0x16`,
and canonical global-camera flags `+6` bit `0x40` controlling subtract20
and signed16 wrap. These are access bounds, not full original layouts,
array capacities or additional HMD/sniffer/callback implementations.

Round 74 also adapts only SF1 `f73e24b`'s native matching branch and
minimum views for `GsInitCoordinate2`. Its full 112-byte public C matches
both actual inputs at `0x800F3FF0` and the complete named January
`0x800F1F10`. The unique full constructor shape independently identifies
SDK `GsIDMATRIX` at actual `0x8013CC10` / named January `0x8013E180`;
all 32 referenced table bytes agree in the input files. These snapshots are
zero-filled, not evidence of runtime identity-matrix contents or immutability.
The unique complete constructor and named map establish the SDK owner.
No engine-identity alias is assumed and no table contents are committed.

The aggregate assignment emits the actual three/three/two-word copy
order to output `+4`, followed by the full parent store at `+72`, flags
clear at zero, and unsigned parent>=2 gate. The parent is reloaded from
output `+72` before storing the full output word at parent `+76`.
The 32/80-byte extern/access views allocate nothing; the middle
36 bytes and other fields remain untouched. This is not a memmove,
whole32-byte snapshot, portable partial-overlap C promise, original full
SDK declaration or scratch-V0 return contract. The void API is authored;
SF1's host/guest compatibility paths are not imported.
Both new bodies match first natural PSX/G8/defaultG0 with no assembly,
constraints, barriers, new flags or matcher changes. Five final public
whole-C checks cover both actual inputs and the equivalent January
coordinate112 only; no extra callee, neighbor, overlay or native-core
credit is taken.
Round 75 adapts only SF3 `3d82a19`'s point-source controls, retaining
the public function bodies with include/head names changed. The 88-byte
On at `0x80017584` and 72-byte Off at `0x800175DC` reproduce both actual
inputs and complete named January `0x800174F4` / `0x8001754C` bodies
with first natural PSX/G8/SDA C (six final whole-function checks).
The known params12 ends at On, and Off ends at known FlashlightInit,
corroborating the complete 160-byte interval. Both real call operands
reuse native ListAdd100 / ListRemove172; no child implementation or
whole cross-build callee equivalence is inferred.

The genuine GP+0x40 address producers bind actual `gPointSourceList`
at `0x8011ECA4` / named January `0x8011CB0C`. This is a minimum four-byte
extern view, not allocated storage or an inferred list capacity.
On's combined node-nonzero OR frame-zero guard returns zero. Otherwise
it passes the full light address to Add, stores the returned full node
word and returns one even when that node result is zero. Off returns
zero for an absent node; otherwise it calls Remove, then clears the
node and returns one. No allocation/removal-success check, null-light
guard, reordered clear or altered return contract is introduced.
The minimum eight-byte light accesses do not claim a full original type.

Round 79 adapts only SF3 `a8329ff`'s public graphics-control source,
with include/data-symbol names changed. Complete C bodies of44/20/36/32
bytes independently reproduce both actual SF2 inputs and all four
whole named January originals. The initial private linker error was
an omitted canonical GP binding, not a source nonmatch; correcting
only that binding leaves the first C and natural CDK/G8/SDA profile
unchanged. No assembly, barriers, new flags or matcher changes are used.

The unique complete132 context and full reference-only ReInit220
corroborate signed16 setter dimension reads, unsigned16 getter reads,
the separate full color word, and genuine full-word callee forwarding.
The aligned six-byte dimensions extern leaves its opaque two-byte
prefix untouched and allocates nothing. ReInit, SDK callees, screen
offset/position views, original container types and formal ABI receive
no C credit. Upstream SF1 unverified algorithm ancestry is not an SF1
C certificate; these132 bytes are counted once as SF3-derived.

Round 80 adapts only SF3 `31b82fd`'s frame-node update wrapper, changing
the include alone. Its complete32 bytes match both actual SF2 inputs
and complete named January entry with unchanged initial natural
CDK/G8/G0 C. The entire unique316-byte helper, closed internal jumps,
recursive call and genuine SDK call independently establish the callee;
neither the helper nor the SDK's mapped592 context adds C or an inferred
SDK function boundary. The unchanged nullable pointer and full result
are forwarded without any field access, guard or layout expansion.
All244 previous C bodies and credits remain unchanged. The separate own
tangent reference-boundary metadata correction148+36 adds no bytes.

Round 82 adds only two own SF2 matrix callers,136/184 bytes, and leaves
every shared row, body and API unchanged. Existing own `TransposeMatrix`
64 and SF1-derived solver credit are reused once; SDK `ApplyMatrixLV`'s
mapped352 context is producer evidence for a real three-word vector, not
additional C or a guessed16-byte layout. Newly authenticated SF3 `d6705ce`
local-rotation36 remains a queued lead pending independent SF2 grounding.
No private peer source is consumed and no cross-game similarity alone
receives credit.

Round 83 adapts only SF3 `d6705ce`'s published local-rotation36 body and
required declarations; its include is the only source-body change.
Complete public C matches both actual SF2 inputs and the whole named
January entry under the first unchanged natural CDK/G8/G0 profile.
Full224-byte helper identity is established before the wrapper by unique
500/792/104-byte engine references and mapped SDK16/656/272 contexts.
Only specifically decoded data/call/jump relocations differ; no helper,
SDK, table, parent60 or extra source is credited. The same full frame
pointer is passed twice, the opaque rotation pointer unchanged, and the
full returned word forwarded without guards, narrowing or layout growth.
All247 previous rows/C bodies/APIs remain unchanged, including own
matrix320 and canonical transpose64. Only36 adds SF3 credit, now
forty-eight functions /3,752 main bytes. SF3 `3c569cf`'s public orientation
and local-Z sources are authenticated future leads, not automatic matches.

Round 84 independently adapts only those two published SF3 `3c569cf`
80-byte readers. Include and minimum-view identifiers change, reusing
the existing real12-byte vector instead of adding another type.
The32-byte matrix local is required by the actual provider's SW+28,
not inferred stack padding. Signed halfwords+4/+10/+16 are written as
three full words+0/+4/+8; orientation preserves the full provider result
while local-Z ignores it and returns zero. Initial natural CDK/G8/G0
public C matches both actual inputs and both complete named originals.
All248 previous rows, bodies and APIs remain unchanged. Provider500
and canonical transpose64 gain no credit, and no guest/volatile adapter,
angle units, full original layout or private parent source is imported.
SF1 native ancestry is retained without duplicate source credit.
Only160 adds SF3 credit, now fifty functions /3,912 main bytes.

Round 85 adds only two independently authored SF2 transform callers:
point144 and vector88, with distinct genuine matrix324/rotation500
providers and initial natural complete C matches on both actual inputs
and named originals. Existing matrix/vector views and canonical APIs
are reused; no provider/SDK implementation or peer transform source
is imported. All75 shared records, bodies, APIs and credits stay unchanged:
50 SF3-derived main functions /3,912 bytes,24 SF1-derived main
functions /1,384 bytes and one SF1-derived overlay function /52 bytes.

Round 88's own position getter300 adds no shared source or credit.
All75 shared records/bodies/APIs remain unchanged and counted once.
SF3 `87a0a93`'s newly published LocalAxes176 source and required
header delta are authenticated future leads only, pending independent
SF2 whole-function and native five-argument evidence. Its unverified
SF1 algorithm ancestry is not an SF1 or SF2 match certificate.

Round 89 independently validates that one public SF3 `87a0a93`
176-byte local-axes body. Only include/minimum-view identifiers change;
existing32-byte matrix/12-byte vector/frame views are reused. The full
unique176 getter,500 provider,260 camera caller,136 setter and792 setter
provider independently establish its role before C. The caller publishes
SP+56 at SP+16; getter SP-64/LW+80 and third-vector stores prove the
native fifth full pointer, not a guest argument name or guessed ABI.
Signed halfword groups X/Y/Z become nine ordered fullword stores;
the provider result is ignored and zero is returned without new guards
or normalization/units claims. FIRST natural CDK/G8/G0 public C matches
both actual inputs and the complete named original. No caller/provider/
setter/SDK C is added and canonical local-Z80 is counted once.
All253 old rows/bodies/APIs remain unchanged. Only176 adds SF3 C,
now51 main functions /4,088 bytes; SF1 stays24 main /1,384 bytes
plus one overlay /52 bytes. The own178-function ledger is unchanged.

Round 92 independently validates only SF3 `53dc410`'s new whole204
position setter. The complete unique SF2 entry, named January
original, two genuine canonical point144 calls and closed internal
jump establish identity before C. Only include, existing view names
and translation member paths change. The three full pointer inputs,
two distinct real12-byte locals, wrapping Y negation, four mutable
frame.node reloads before node word20/24/28 and byte44 stores, and
FULL ungated point result are preserved. No new guards, flag meaning,
original48-byte node/allocation,16-byte vector or padding claim is
introduced. FIRST natural default CDK/G8/G0 whole public C matches
both actual inputs and the complete named original. Only204 adds
SF3 C, now52 main functions /4,292 bytes; SF1 stays24 main
/1,384 bytes plus one overlay /52 bytes. All255 previous rows,
bodies and APIs, the own179 ledger including SDK draw-move96,
and canonical point144 remain unchanged and counted once. No
caller, callee, SDK, private provider/setter/parent or SF1 source
is newly imported or credited.

Round 95 imports only public SF3 `97ceb08`'s complete SDK
`GetVideoMode`16, source/header blobs `b942c1d0`/`8eed8a6e`, with
include-only adaptation and two exact required declarations.
Independent whole setter20/getter16 context uniquely establishes
actual `0x800F6228` / January `0x800F4148` and the co-bound mutable
minimum4 word BEFORE source import; generic getter hits alone are
ambiguous. FIRST private and identical FIRST public default
CDK/G8/G0 C match both actual inputs and the complete original.
Only the FULL32 load/return adds C; the setter20, word contents,
and following12 unreachable NOPs in the28-byte mapped span do not.
The alias is not an official SDK global/type/enum/ABI claim, and
no private setter body, new type, qualifier, flag or forcing is used.
SF3 now has53 main functions /4,308 bytes, SF1 stays24 main
/1,384 bytes plus one overlay /52 bytes; own180 /21,280 bytes
including voice-pointer28 and all257 prior rows/bodies/APIs remain
unchanged and counted once.

SF3 credits an unverified retained SF1 algorithm lead for On, not an
SF1 exact C implementation; these two ports are counted only as
SF3-derived C, not duplicated in the SF1 or native-core totals.
Round 57 retains the HeaderInfo body from SF3 `6a7291f` with include/
declaration wiring only, natural PSX and no assembly or constraints.
Its unsigned count, mutable header/table, relative-byte offset output,
no-null-guard API and post-output alias reloads all reproduce SF2's
complete native body. A separate minimum 2048-byte view keeps the
20-byte prefix unchanged. SF2's independently authored 92-byte
directory reader proves the runtime start-sector/file-size trailer
at `+0x7F8/+0x7FC`; that producer is core credit, not imported twice.
`AddPrim` excludes a trailing padding nop from its mapped prototype interval.
All three movement intervals also match the named SF1 November 1998 and SF2
January 2000 prototype code byte for byte.

Round 27 imports six short helpers from SF3 commit `4cc79cd`, with individual
source paths and the source commit recorded in the manifest. Each full
SF2 January mapped interval is byte-identical to its uniquely located retail
body, and all 120 bytes independently compile exactly on both discs.
The XA registration adaptation uses a zero-instruction memory barrier to
retain the store before the branch's error-result delay slot. MIDI channel
shifts explicitly mask the count in non-PS1 builds, preserving R3000 behavior
without host-C undefined shifts.

Round 29 adds the SF1 point-source frame setter from the peer's current
`upstream_named_reuse.c`, with its observed source-file hash recorded in the
manifest. Its complete 8-byte January interval matches retail, and the
adapted C independently compiles exactly on both discs. SF1 subsequently
pinned the source in `d0c6638`.

The same round imports two collision setters from SF3 commit `06fe46c`.
SF2's actual retail entry at `0x800F8598` reaches the 8-byte GP initialization
at `0x800F8614`, establishing `_gp = 0x8011EC64`; the executable header's
GP field is zero and is not used as the runtime value. The January prototype
initializes GP to `0x8011CACC` at `0x800F6574`. Its map places `gCollideXZ`,
`gCollideY`, and `gFineCollideXZ` at `0x8011CB4C`, `0x8011CB50`, and
`0x8011CB54`: offsets `0x80`, `0x84`, and `0x88` from that verified GP.
The byte-identical retail setters use those same offsets, identifying the
retail objects at `0x8011ECE4`, `0x8011ECE8`, and `0x8011ECEC`.
Plain external 32-/16-/32-bit declarations, the existing `-G8` compiler
setting, `--dont-force-G0`, and explicit linker bindings reproduce all 28
bytes on both discs. These names and widths describe observed storage,
not complete original declarations. The manifest preserves startup
fingerprints as attribution evidence; startup and data bytes receive no
additional matching credit.

Round 31 imports `GameSysIsTime` from SF1 `d0c6638`, preserving unsigned
32-bit elapsed-time wraparound. The January map names its complete 28-byte
body at `0x8002CA64` and `gExeTick` at `0x8011D4AC`. The uniquely located
retail interval at `0x8002C7DC` differs only in the global-load address;
its adjacent initialization/table-hook/update sequence corroborates the
entry, and it is a retail direct-call target. Decoding the actual retail
load establishes `gExeTick = 0x8011F604`, also referenced by retail stores.
This is GP plus `0x9A0`, versus prototype GP plus `0x9E0`: a single GP delta
must not be applied blindly to other globals. A plain external volatile
32-bit declaration and the verified linker binding compile to all 28 bytes
on both discs. The default forced-G0 assembler path preserves this absolute
load; the GP-relative collision setters use their explicit per-function
override instead. Prototype bytes, data, and neighboring routines do not
receive matching credit.

Round 36 imports `EGSDisplayGetPointSector` from SF3 `ba141da`, preserving
its prior-art attribution to the unpromoted SF1 source lead
`sf_EGSDisplayGetPointSector` in `src/xport/game_batch40.c` at `d0c6638`.
SF1 subsequently certified its distinct 212-byte variant in `47e3348`;
that is not proof of SF2 equality. SF3's two-argument adaptation uses
`display+0x8C` for the list head, unlike the single-argument/global SF1
variant. All 208 bytes equal the uniquely located
SF2 January mapped interval at `0x80016BEC` and retail entry `0x80016CAC`;
five in-scope retail callers independently establish that entry.
The plain CDK C independently matches both actual SF2 discs. It retains
the region flag, signed type exclusions, and strict signed X/Z bounds,
without introducing a global binding or a complete region structure.

Round 38 imports `GameSysTableHook` from SF3 `7c88a31`.
The January map names its 24-byte interval at `0x8002CA80` and
`gameSysTable` at `0x8010A580`; its store targets an anonymous slot at
`0x8012C600`. The complete retail interval at `0x8002C7F8` is unique,
follows the independently verified timer query, and has a direct caller
at `0x8002A780`. Only the two data-address low-half immediates differ
from January. Decoding the actual retail instructions establishes
table `0x8010C634` and slot `0x8012B030`, without borrowing SF3 bindings.
The opaque external byte-array declaration does not infer a table layout,
and `sf2_game_sys_table_slot` is an analysis name, not a recovered symbol.
The original plain-C assignment and empty memory barrier compile to all
24 bytes on both SF2 discs with CDK and default forced-G0 assembly.

Round 39 imports both 88-byte retreat predicates from SF3 `feb4628`.
SF2's distinct, uniquely located entries are `0x80050304` and `0x8005035C`,
with direct callers `0x8006BC38` and `0x800503FC`, respectively.
Both preserve the same observed unsigned input value `>= 2`; the
`FullRetreat` name does not justify inventing a stricter condition.
The source follows object `+0x20`, owner `+0xDC` rather than SF3's
`+0xF4`, then input `+0x1EC`. Actual retail loads independently establish
eligible-object words at `0x8012A574` and `0x8012AAD0`.
January instead reads `0x8012BC34` (the first word at mapped `gPlayerInfo`)
and `0x8012C118`. These analysis aliases do not claim a complete object or
an invariant array stride. Each complete January interval differs only
in its two data immediates and internal jump at `+0x44` to its own
`+0x50` return. Both CDK C bodies independently match both actual discs,
including their distinct relocated jumps and empty return delay slots.

Round 40 imports `EGSMemAvail` and `UnpauseTerrainStream` from SF1
`1e7c97e`. Both complete SF2 retail intervals are unique and have direct
callers: two for the 16-byte memory query and six for the 20-byte terrain
helper. January names their entries at `0x80025844` and `0x800A2D54`;
retail uses `0x80025AC0` and `0x800A4A70`.
Actual retail loads establish scalar words `gStaticChunkCurrent` at
`0x8011EE2C` and `gStaticChunk` at `0x8011EE28`, offsets `0x1C8` and
`0x1C4` from the proven runtime GP. The unsigned subtraction is current
minus base modulo 32 bits, not pointer subtraction or a dereference.
CDK with real `-G8` assembly reproduces all 16 bytes.

The terrain helper clears only the low byte of `gTerrainStreamPause`
at `0x8011F20C` (GP `+0x5A8`), then the byte at `cdError` `0x801150D4`.
These byte declarations are observed RAM views, not complete original
object types. SF3 `b3e404a` supplied the independently credited PSX-profile
and two-empty-memory-barrier adaptation that preserves the GP/absolute
store order and empty return delay slot without emitting instructions.
Both bodies compile exactly against both actual SF2 discs with their
own retail bindings. January's separate addresses and relocation offsets
are recorded in the manifest; no data or prototype bytes receive credit.
SF1's 36-byte MIDI-clear lead still has no independently established SF2
counterpart and remains unpromoted.

Round 45 imports `iSniperGetHighestSetMode` from SF3 `a8fd167`,
with the source unchanged except its include path. Its complete
64-byte body is independently byte-identical in SF2's named January
interval at `0x80048328` and both actual retail executables at
`0x80048548`, where it is unique. The default CDK build reproduces
every byte with no assembly or constraints.

The helper reads the mode word at state offset 8 and returns the
highest set mode from 9 down through 1, or zero. Higher bits are
ignored. Three actual SF2 callers consume the result; the last clears
a selected mode flag and queries again. Their observed SF2 substate
is owner `+0x200`, not SF3's `+0x218`; no caller layout was copied.
The older eight-mode prototype variant is not conflated with this body.
The two accompanying file helpers are independent SF2 core
reconstructions, not SF3 imports.

In the initial SF1 batch, eleven main routines have corroborating names and
exact spans in the SF1 and SF2 prototype maps. `SpriteSetMultiXY` is the
useful exception: the older
SF1 prototype had a different list-based implementation, while SF1 retail
and SF2 retail have identical array-based code. Its SF2 January prototype
map names the same routine. The overlay function is mapped to `init.text` in
the SF2 January prototype.

## Reproduce

The build needs Python 3.12+, an Ubuntu 24.04 WSL distribution on Windows or
x86-64 Linux, and the distro `cpp` and `binutils-mipsel-linux-gnu` packages.
`config/matching_toolchain.json` pins the old GCC variants, maspsx, and
objdiff CLI. The bootstrap downloads those open-source tools into ignored
`local/toolchain/` and verifies their hashes. No game input is downloaded.

Supply the NTSC-U retail executable and matching `BIN/INIT.OVL` under the
ignored analysis extraction directory, then run:

```sh
python tools/match_shared.py --exe analysis/disc1/extracted/SCUS_944.51
```

The script checks executable and overlay hashes, target addresses and sizes,
compiles each tracked C body, links it at the candidate retail address, and
checks its exact function bytes. Generated C, assembly, ELF objects, original
code slices, and `build.json` stay under ignored `local/build/shared_functions/`.
External symbols retain name, RAM-range and default word-alignment checks.
Reserved `_gp` always remains word aligned, regardless of data declarations.
Compiler-emitted `.extern symbol, 1` is evidence for a one-byte data view,
so such data may use its genuine unaligned address. Consistent compiler-emitted
`.extern symbol, 2` declarations permit natural halfword alignment only when
the raw compiler assembly also accesses that object's base with `lh`, `lhu`
or `sh`. Size alone, byte-only uses and address-only uses do not establish
this halfword exception; no original object type is inferred. Unsized externs
and unsupported sizes retain default word alignment. Direct code uses remain
word aligned; direct halfword, word and COP accesses must have aligned effective
addresses. Unsupported expressions
and out-of-range effective addresses are rejected before assembling/linking.
Exact linked entry, body size/hash and report gates remain unchanged.

This narrow general exception adapts the independently reviewed public
[SF3 tooling fix](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/a84d739bdbca9032ec0faf7e699b295cf87adeae)
to SF2's single-function worker, with focused regression tests. It imports
no foreign history, candidate-specific address rule, new matching profile,
game source or C credit. The tooling batch is separate from any later
source reconstruction using it.

The independently implemented two-byte extension uses SF2's existing compiler
metadata and access checks, not SF1's different manifest `access_width` schema.
It changes no matching flags, target addresses, object layouts, linked-entry
checks or C-credit rules. Its tooling publication is separate from candidate C.

`config/shared_functions.json` contains only names, addresses, sizes, and
fingerprints. To recompile without game inputs, as CI does:

```sh
python tools/match_shared.py --verify
```

The [retail main-code range](../RETAIL_CODE_SCOPE.md) is now established for a
full-scope ByteMatch code-byte percentage. Most individual function
boundaries remain unidentified; the report's direct-call inventory gives
only a candidate function count.

## Resumed round 137: text-over-movies flag

Only `EGSDisplayTextOverMovies` is adapted from SF3 commit
`5592ece7da9148521b5c44f5e2e42e4fa07d5ff7`, source blob
`c0b4f992052bb439e10a541fd9824532d89a5006`. Before source selection,
the complete 44-byte root and its adjacent 64-byte native reference form
a unique 108-byte neighborhood on both retail discs and the January input.
Both prototype MAP orders independently establish the 44/64 boundaries;
whole input hashes, real startup GP, existing canonical rows and prior
native/build metadata are checked. Known FogScrim January-reference records
are disambiguated by their complete independently verified hashes, not by
globally weakening overlap checks.

The root is actual `0x800178C0`, January `0x80017830`, with complete SHA-256
`3a8281fbc7043bec4dcde8ce3c4edc1257859195b887e5a29cc83b57bec848a3`
and `e253d2405e5cf648d37ae55d9fdc030f11433c43ad226c0db944f3c9e0bb018b`.
Only the genuine root jump at +16 and reference jump at neighborhood +88
relocate; all other instructions, registers and delay slots are fixed.
The source changes only its include path. FIRST ordinary private 8.2068983s
and identical FIRST public 6.5241187s reproduce the complete 44 bytes on all
three inputs with existing CDK/G8/default-G0, without retries, variants,
qualifiers, barriers, new flags or forcing.

The new header view exposes a conflicting older local declaration in
canonical `iTitleStop`. That redundant declaration is removed, and its
existing raw `SfAddress` is explicitly converted to the byte-pointer call
view. No object layout, control flow, binding, matching flag or root body
is changed. The caller remains an existing 144-byte TITLE match, not new
C credit; its old complete ELF must also survive the full preservation gate.

A naturally halfword-aligned minimum-eight-byte opaque view preserves
the halfword at +6: nonzero low eight argument bits set mask 4; zero clears
it, retaining the other low sixteen bits. An incoming word 256 therefore
clears it. The byte-pointer, byte-argument, halfword and void API views
are not original types, layout, owner, prior-value, Boolean-domain,
formal prototype, ABI or rendering guarantees. The conditional halfword
read and real return-delay halfword store are included; no padding is
credited. Only the root earns 44 new C bytes.

The adjacent `EGSDisplayGetFuzzyFoggedOutDistance` remains native-only.
Its first ordinary private reconstruction produced 68 bytes for a 64-byte
target, so it is stopped, unshared and uncredited. Explicit hardware-masked
shift semantics are not removed to invent a narrower input domain.
Neither this reference nor any old held body is imported or retried.

Current SF3-derived totals are 76 main functions / 5,204 bytes. The shared
ledger has 102 rows / 6,672 bytes, comprising 6,620 main bytes and the
previously validated 52-byte INIT alias already included in the overlay
scope total. Own main remains 220 / 22,532. Combined main is 321 / 29,152;
overlay code remains 20,056 and initialized data 2,032. All 22 unique partial
mission scopes across 43 physical placements remain target-only. Compiling
every ledger row is not additional duplicate physical-byte credit.
