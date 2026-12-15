# US linking status

**The US executable pack and 26 OVL files match byte for byte.**
The pack requires original game assets. Both discs passed a [boot check](#us-boot-check)
in PCSX-ReARMed with its high-level BIOS emulation (HLE).
The table counts tracked bytes verified by static links across the US disc set.
The [ByteMatch bars](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN)
show solid bars for verified links and stripes for individual matches.
All tracked code and data still match.

| US scope | Linked code / tracked bytes | Linked data / tracked bytes |
| --- | ---: | ---: |
| MAIN | 834,720 / 834,720 | 106,598 / 106,598 |
| Overlays | 284,500 / 287,500 | 22,197 / 22,197 |
| Native total (3,392 of 3,396 units) | 1,119,220 / 1,122,220 | 128,795 / 128,795 |

The [code view excluding four legacy functions](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=us_code_nonlegacy)
covers 1,119,220 linked bytes across 3,127 functions. The
[legacy view](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=legacy_scenery) contains exactly 3,000 individually
matched bytes. The two views partition the same 1,122,220 tracked code bytes.
The [native data view](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=native_data) covers all 128,795 linked
bytes of MAIN and overlay data. These are static link results, independent
of which functions the emulator tests exercised.

All [43 complete FOG archives](LEVEL_SCRIPTS.md#complete-level-archives)
now rebuild with the 26 source-assembled script containers. Their
97,332 unique bytes run on the script interpreter and remain outside
native link credit. The [full retail inventory](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_RETAIL)
retains all 3,422 units, including those scripts.

Only whole report units within verified sections count. Three adjacent
text-renderer tables (576, 360 and 336 bytes) cover the entire 1,272-byte
`MainRdataJtbl_8010AD98` unit. A gap or a change between code and data
breaks coverage. The 96-byte ParticleUpdateGlass storage slot
is not code. The camera switch owns 20 bytes, not the following zero word.
All 128,795 tracked native data bytes now link, including the final
56-byte `MainLoop` switch table. The 97,332 level script bytes remain
outside native credit.

Two complete MAIN units combine separately compiled four-byte declarations
with compiler switch tables: `MainRdata_8010BD78` (4 + 92 + 60 bytes) and
`MainRdata_8010C060` (4 + 20 bytes). The leading words come from the C
sources, not linker fill. Neither unsplit parent counts as a linked object.

## US executable pack

The [private packer](../link/main_file.py) emits a 1,953,792-byte PS-X EXE
from the verified joint ELF and authenticated game resources. It compares
the entire result with `SCUS_944.51` and `SCUS_944.92`. Both have SHA-256
`75a360bf7465dfdec85c14f9ba93862aae2531b48d83fd8d82ba8c9fffa13d33`.

| Component | Bytes |
| --- | ---: |
| Generated PS-X EXE header | 2,048 |
| 2,543 file-backed MAIN segments | 941,462 |
| MAIN alignment gaps | 138 |
| Player animation archive | 169,580 |
| Zeroed BSS and overlay area | 307,068 |
| Texture and load archives | 533,496 |
| Total | 1,953,792 |

The ELF entry supplies the initial program counter. Its MAIN segments
cover all 941,318 tracked native MAIN bytes in a single link. The remaining
144 segment bytes are the patch buffer and particle transform slot.
Neither earns credit. The loader's 15-way state switch owns 60 bytes.
The following 80-byte source object includes both movement declarations.
Only the assembler's unreferenced four-byte alignment tail is trimmed.

The packer reads **original assets, member names and build timestamps**
from the excluded US archives. It rebuilds the five directories and member
offsets, including the nested `TITLE.HOG`. The newly emitted INIT, MOVIE
and TITLE files supply all 148,648 overlay bytes inside XLOAD. Their
embedded copies, archive resources and padding add no credit.

Run the [combined verification](#reproduce-the-audit) with both private disc
inputs and the pinned tools. The ignored output is
`local/build/combined/SHARED/repacked.ps-exe`. The sibling audit records
its size, hash and entry point.

## Whole-track verification

The combined US check runs [disc_replay.py](../link/disc_replay.py) after
building both level sets. To repeat just the track comparison with the same
private archives and existing outputs, run `python3 link/disc_replay.py`.

| US track | Rebuilt files | File bytes substituted | Raw track bytes checked |
| --- | ---: | ---: | ---: |
| Disc 1 | 34 | 86,793,710 | 732,723,264 |
| Disc 2 | 19 | 59,636,592 | 737,784,768 |

Each pass reads the ISO directory and boot selection from the disc.
It substitutes the packed executable, four standalone overlays and each
level archive at their recorded sectors. The original track supplies the
filesystem, sector framing, error correction, unused bytes after each file
and all other files. Packed archives still use original assets, but every
BNR module is rebuilt. The verifier checks both the input hash
and the resulting SHA-256 against the authenticated raw track. It writes
no disc image. Repeated file placements add no native credit. This check
establishes disc layout and byte identity only. Console boot remains untested.

## US boot check

The optional [local runner](../link/boot_check.py) writes the two replay
streams to a private temporary directory. It rechecks both raw track
hashes on disk before launching a fresh emulator process for each path.
The default combined build continues to stream hashes without writing
a disc image. Execution adds no native link credit.

| Starting disc | Required sequence | Observed game ticks after resuming or loading |
| --- | --- | ---: |
| 1 | Title, new game, Colorado, pause, resume | 786 |
| 2 | Title, new game, disc check, eject, insert Disc 1, Colorado | 696 |

The same input on the unmodified US tracks gave the same two counts.
The [test frontend](../link/boot_check.c) sends controller and tray events.
It reads the first 256 bytes of INIT, TITLE and COLO at their load addresses
and checks the game state, title mode and current disc. It requires level
zero, a player object in RAM, the demo flag clear, and at least 300 game
ticks and 300 video frames during play. Substituting TRAIN as the expected
mission signature failed the check.

This exercises the initial mission under HLE. It leaves the retail BIOS,
physical hardware, later missions and full playthrough unverified.

### Run locally

After the [combined build](#reproduce-the-audit), use a clean, separate
[PCSX-ReARMed checkout](https://github.com/libretro/pcsx_rearmed/tree/e18c57469424764a191275868fa292da5899cb42)
at `e18c57469424764a191275868fa292da5899cb42` with its submodules.
Set `CORE` to that directory. On x86-64 Linux with GCC, zlib headers
and Python 3.12, allow at least 1.5 GB in a private executable temporary
filesystem. The test uses only the built-in HLE BIOS.

```sh
make -C "$CORE" -f Makefile.libretro HAVE_CHD=0 DYNAREC=0
python3 link/boot_check.py "$CORE"
```

The runner removes its temporary directory on normal exit and handled
errors. Keep the inputs, emulator build and temporary files private.

## Complete overlay files

The [file builder](../link/overlay_files.py) reads the joint ELF program
headers and emits 26 distinct OVL files. It checks every byte against
each of 51 authenticated disc placements. Repeated placements add no
credit. The separate BNR object modules are outside this file count.

| OVL files | Placements | Linked bytes | Zero fill | Sector fill | File bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| INIT | 2 | 66,090 | 6,502 | 0 | 72,592 |
| MENU | 2 | 36,810 | 1,430 | 0 | 38,240 |
| MOVIE | 2 | 21,920 | 1,104 | 0 | 23,024 |
| TITLE | 2 | 47,029 | 6,003 | 0 | 53,032 |
| 22 missions | 43 | 41,576 | 8,608 | 35,832 | 86,016 |
| Total | 51 | 213,425 | 23,647 | 35,832 | 272,904 |

Each of the 4,086 load segments must match its selected section's address,
size and content or verified BSS extent. The builder selects the 697
file-backed overlay segments by bank and physical load address. This
separates files that execute at the same address. Each initialized byte
must have one owner in the existing allocation plan and the right kind.
Shorter segments can jointly cover one declaration.

A fresh zeroed buffer accounts for header gaps, alignment and BSS. The
four standalone files use their confirmed BSS boundaries. Each mission's
DLF header gives the payload length before 0xCD sector fill. No fill,
BSS or duplicate placement adds linked bytes. The final comparison uses
each complete file's SHA-256 and all original copies.

The private outputs are under `local/build/combined/SHARED/overlays/`.
Use the `overlay_files` entries in the same build's `SHARED/audit.json`
to check them. The separate all-object diagnostics still include
overlapping alternative declarations and imports across bank boundaries.

## Complete BNR files

The [BNR builder](../link/bnr_files.py) rebuilds 38 distinct files and
checks all 219 placements inside the authenticated DLF archives.
Final links supply 37 files across 217 placements. The inherited scenery
file has a separate reconstruction for its two placements.

Each root comes from its own verified final link, including separate GP
domains. A function must own the whole linked text section. Initialized
data must come from the named declaration. The two mission-specific
EFX links must agree on every byte. A root present in more than one
proof contributes once. Support code and duplicate copies add nothing.

The 37 linked files contain 94,688 bytes, including 91,656 tracked bytes, 96 bytes
of embedded RAIN storage and 2,936 bytes of zero fill. Storage and
fill receive no credit. The private files and their audit are under
`local/build/combined/SHARED/bnr/`.

### Class dispatch and packed modules

The [BNR check](../link/bnr_files.py) reads the 132 class pointers in
`gDispatchFunctions` from the final shared ELF. Of these, 104 point to
37 distinct module descriptors. Each descriptor must contain the linked
trampoline instructions, the initial pointer and flag words and the
correct module name. Class 113 points directly to MAIN's `RELOC_OBJ_SCEN`.

For each of the 43 US level archives, the check resolves placed object
classes and generator variants through that table. The 4,727 placed
objects and 52 generator variant entries require 217 module placements,
counting each module once per archive. All 217 have a matching file
in the same archive. The only two additional placements are the inherited
scenery copies in TRAIN and TRAIN2. All twelve class-113 objects select
the resident handler. No class selects an `OBJ_SCEN` module descriptor.

This checks the static class dispatch path. It does not establish that
every path executes during play. Crediting the four remaining functions
would require evidence for how US retail selects them and resolves their
external references while the correct providers are loaded.

### Inherited scenery file

The builder writes the remaining 5,160-byte file separately under
`local/build/combined/SHARED/inherited/OBJ_SCEN.BNR`. Its module link
supplies a 32-byte function and 1,584 bytes of data. The four individually
compiled functions supply 3,000 bytes from their named ELF symbols.
The builder discards assembler alignment and emits 544 trailing zeros.
It compares the result with both TRAIN and TRAIN2 before packing either
archive. A missing or changed reconstruction fails the build. The four
functions remain outside native link credit.

### TRAIN scenery in memory

**The game loads the legacy file into RAM. MAIN moves the scenery.**
The [resident class-113 handler](../src/recovered/reloc_obj_scen.c)
registers the scenery and calls `UpdateScenery` on message 9.
[RegisterScenery](../src/recovered/register_scenery.c) schedules
[recurring updates](../src/recovered/sf2_sys_scenery_update.c).
[UpdateScenery](../src/recovered/sf2_sweep_round37.c) advances
`gTrackOffset` by `gTrainSpeed`, repositions visible scenery models
and removes those outside the camera range. This creates the effect of
the landscape passing the train. The [TRAIN](../src/scripts/TRAIN.ss)
and [TRAIN2](../src/scripts/TRAIN2.ss) scripts use `ssSceneryOp`
to control tunnel sections.

A private PCSX-ReARMed experiment used the same verified US Disc 1
and emulator revision as the [boot check](#us-boot-check). For each
train run, the test set the low byte of `mStartLevel` to 5 or 6 during
the title disc check. This bypassed campaign progression. The disc
and game instructions were unchanged. Each run lasted 8,400 emulated
frames and included pause and resume.

| Observation | TRAIN | TRAIN2 |
| --- | ---: | ---: |
| Scenery objects registered through MAIN | 6 | 6 |
| Calls to MAIN's `UpdateScenery` | 1,300 | 1,300 |
| RAM samples containing the entire 5,160-byte file | 676 / 1,050 | 676 / 1,050 |
| Calls selecting `OBJ_SCEN` through `__relocDispatch` | 0 | 0 |
| Observed execution inside the loaded file after locating it | 0 | 0 |

The host searched RAM every eighth frame. The match was at the file's
offset in the loaded BNR archive. The Colorado control had no matches.
The interpreter monitored the program counter over the file range.
A separate check compared 64-byte entry signatures at executing addresses
to catch calls to another copy. It detected the resident handler and the
FIRE and PROP modules, with no hits for the four older functions.

These observations cover the opening portions of both missions. They
cannot rule out later or alternate paths. The legacy classification
keeps both files in the rebuild and all four functions in the full
report. Revisit it if a trace shows a call into the file or a retail
loader resolves the conflicting references below.

## Remaining US code

The four unlinked code units occupy 3,000 bytes in `OBJ_SCEN.BNR`.
Both TRAIN archives carry this payload. The twelve class-113 objects
dispatch through MAIN's `RELOC_OBJ_SCEN` at `0x800C2A24`. Its calls to
`RegisterScenery` and `UpdateScenery` lead to the resident implementation.

The [scenery check](../link/scenery.py) compares source relocations,
US instructions and the selected providers. Each inherited unit has an
external reference incompatible with the US layout.

| Module offset | Bytes | Evidence |
| --- | ---: | --- |
| +0x0000 | 912 | The call at +0xFC lands 52 bytes into `EGSFileClose`. |
| +0x0390 | 464 | The call at +0x49C lands 48 bytes into `EGSDisplayQueueInterrupt`. |
| +0x0560 | 64 | The player pointer load uses particle record 58, byte 68. |
| +0x05C0 | 1,560 | The call at +0x924 lands 16 bytes into `EGSDisplayAddAnim`. |

The first and last units also call into the excluded animation archive.
The resident `InitScenery` walks the same pointer chain as +0x0560 but
starts at `gPlayerInfo` (`0x8012A574`). An alias at `0x80131728` would
mistake particle storage for that pointer.

All four remain individually matched and in the denominator. The local
32-byte function at +0x5A0 and 1,584-byte data declaration retain their
independent module link. Neither establishes a dispatch path.

## Shared dispatcher link

The private `local/build/combined/SHARED/closed.elf` links 3,311 objects
from MAIN, INIT, MENU, MOVIE, TITLE, 22 missions and 25 BNR modules. The build checks
every included section against its own image and all its US placements.
The 132-entry dispatch table, both system callback tables and all 15 TITLE
mode records retain their source relocations. A direct call to a mission
routine also requires the actual level or multiplayer guard.

The linker keeps each bank at its retail execution address. Distinct load
addresses in the verification ELF let overlapping banks retain their own
file bytes. Only one mission occupies the slot at a time. State 4 selects
TITLE and MOVIE. State 7 requests MENU in the same texture cache
window as MOVIE. The two banks keep separate load ranges.
INIT loads at the boundary after TITLE, which movie streaming later
uses as decode storage. The static link does not imply that INIT can
execute while that storage is in use.

The report checks every complete allocation separately in each ELF, then
counts the union of verified units. Three compiler tables share 44 bytes
with four independent MAIN declarations. The overlaps cover 24 bytes
at `0x80108AA0`, 16 at `0x8010B470` and four at `0x8010A8A4`. Both proofs
must match every shared byte. Each span counts once.

### Frame loop and loading screen

State 8 reads the loading text created by INIT and advances the
briefing plasma. The link checks both sides of these accesses, the
push of state 8 and all 120 particle initialization records. The demo
destination is 32 KiB into the texture cache. The 4 KiB demo load is
independent of the MENU and MOVIE file placements. The loader derives
the excluded animation archive from the end of `UpdateScenery` and the
start of `gCASDat` and checks all 166 entries on both discs.

The resident data proof covers the five demo glyphs, the 100-message
copy queue, terrain and script pointers, and the 144-byte level header
before the variable room records. The transfer request does not define
the header size. Neither runtime storage nor archive bytes add credit.
The combined proof adds 6,988 MAIN and 7,900 INIT code bytes.

### Level-specific initialization

The US INIT table has 43 slots and 22 different providers. For every
level the loader name, FOG payload, script and original pointer must
agree. The [compiled table](../link/level_dispatch.c) retains 43
relocations in that order and names the function in each selected
bank. For example, the GULAG and SLUMS initializers share an address
but have distinct code sections. `LevelSpecificInit` indexes the
table and calls through it. The 172-byte table and its two surrounding
declarations cover the full 1,376-byte unit in one ELF.

All 145 measured mission objects now link. The two HWAY vector
tables use 72 records apiece. The class-103 interaction occurs only
in HWAY. Its two calls and the MAIN cancellation path agree with the
HWAY provider at +0x560. The provider check includes the original
dispatch descriptor, loaded object module, guarded calls, saved
item slot and final linked function. The MOSCOW3 callback writes
the combat visibility override at `0x8011F88C`. The separate
LABS1 access at `0x8011F888` remains unchanged.

### MENU and MOVIE

The state-7 checks follow the MENU name through the stall formatter,
stream destination and fallback load. Both US executables call the
348-byte MENU update at `0x8014AAD0`. The joint link checks the
`MainLoop` call against the full MENU function. The MENU and
MOVIE copies have distinct owners at `0x80142460`. The linker rejects
calls between these two banks. The three cosine calls in
`iFlashMapMarkers` resolve to MAIN's SDK `rcos`. Their original MENU
draft used the name `rsin` for that address.

The joint link includes the entire 1,266-byte menu callback declaration.
The level records start 12 records after the first cheat item. Their
storage is represented once. The count-indexed final row load retains
its four-byte negative addend in the scratch object. Two 100-byte
text strides establish three buffer starts. The storage view ends at
the first byte of the third buffer. No BSS storage receives credit.

Three menu switch tables end one word before the end of their data
declarations. The pinned compiler emits each final element directly
from the original C initializer. Along with the other declarations
and seven compiler tables, this covers all 1,104 read-only bytes in
one ELF. This allocation counts once. The unsplit parent remains
outside the 108 linked MENU objects. MENU gained 26,648 code bytes
and 2,370 data bytes. The INIT briefing pointer store and MENU loads
also close the 684-byte `iLevelLoadDatFileInit`.

## MAIN

**2,502/2,532 objects (98.8%)** link across separate fixed-address images.
The original 1,640-byte `MainDataCASAnimCallbacks` declaration links
with its real callback functions. The direct and indexed animation
paths read the same 4-byte color field at offset 32 within a 36-byte
record. The direct load selects record 19. Both paths pass that color
to `EGSAnimGunFlash2`. Their source relocations and both US executables
agree. The two newly linked functions contribute 708 code bytes.
The shared link also verifies all 158 pointers in `MainDataCASLists`.
The 632-byte declaration replaces the 388-byte sequence list in that
image. Two index calculations select the 38 callbacks beginning at
`iCallbackLAND`, four bytes after `PostEventCAS`. The compiled view
and the original pointer relocations establish the lookup boundaries.
`PlayerUseCAS` supplies a separate 116-byte switch allocation.

The distinct MAIN sections match 941,462 bytes on both discs including 834,816 `.text`,
89,300 `.data`, 15,261 `.rodata` and 2,085 `.sdata`. These are physical
section sizes, not additional ByteMatch credit.
`_Patch1` contributes 88 code bytes. Its 48-byte `_patch1Array` buffer
is assembled as writable data at its original address inside the retail
text range. It remains excluded from both code and data credit.

Of the original 2,306 object slots, 2,276 (98.7%) link. These include 2,128 functions
and 148 data objects. The 76 relocation-free and 150 relocated
PsyQ objects now include both tracked SNMAIN exports. They add two
measured objects to the link inventory. The ByteMatch scope is unchanged.

The shared ELF entry matches the program counter in both US EXE headers.
The original SNMAIN relocation expressions supply the 168-byte
`__SN_ENTRY_POINT` and 112-byte `__main`. They resolve the stack and RAM
configuration, the end of small data, the zeroed region, the saved return
address and the heap fields in the compiled startup record. The linker
derives the zero constructor count from the empty constructor section.
The verified entry calls `InitHeap` and the 220-byte `main`, which calls
`__main` and `MainLoop`. All 834,720 tracked MAIN code bytes now link.
This static proof does not build a bootable disc.

`PickupObjectSet` addresses `pickupNpcQueue` through two HI/LO pairs
with a `0x3974` addend. The scratch object now references the queue
directly with zero addend, after checking both pairs, `PickupObjectTake`'s
independent reference and the second player's queue 2,744 bytes later.
The original base label does not establish camera storage.

`EGSDisplayMalloc` stores its pointer in `gSortInfo`, the word after the
return delay slot of `iEGSDisplayAnimateFromStream`. The symbol at +608
leaves the 612-byte allocation unchanged and adds no data credit.

MAIN alone links 2,105 objects. Seven more functions (1,904 bytes)
link with INIT's `AckVram`, `EGSAnimSimpleCreate`, `NPCDispatchInit`
and `VIRTUALObjInit`. A heap boundary at INIT's first string does not
qualify as a reference to that string.

LLD derives the texture cache origin from the end of MAIN BSS. The
`0x9800` cache span leads to TITLE, whose `0xCF28` bytes end at the
static chunk start. `ClearHeapBelow` uses INIT's `0x11B90` file length,
derived from its BSS start offset and aligned final sound record end.
The linker checks these expressions against the retail layout and
relocations. The symbols cannot alias unrelated objects by address and
add no storage credit. Five MAIN functions (908 bytes) and one INIT
function (104 bytes) link through these boundaries.

`EGSDisplayCameraMalloc` and INIT's `SetupTextures` use the excluded
[load group](formats/MISC.md#embedded-hogs-in-the-main-executable).
The interface archive begins at INIT's exclusive end. Both discs' HOG
directories and TIM lengths establish the next two origins: 87 interface
images, then 97 effects images and four alignment bytes before XLOAD.
LLD checks the calculated origins without linking or counting asset bytes.

MOVIE links `EGSDeviceControllerInit` (72 bytes) with `MemCardInit`.
TITLE links `iAnimateTitle` (96 bytes) with `AnimateTitleMode`. Only MAIN
receives credit for the callers. Neither callers nor their overlay exports
become providers for other overlays.

The 292 bytes of menu coordinates and vectors starting at `0x8010A4D0`
link independently of the blocked interface callback table. Its null
head stays with all eleven pointers because `InterfaceAnimate` indexes
slots 1 through 11 from that base. The parent
gets no credit. `iAnimateMenu`'s 204-byte compiler section replaces the
standalone four-byte `MainRdata_8010A6D4` object at offset 100, preserving
that unit once. Its final 100 bytes and `iPlaceTargetCursor`'s 20-byte
switch complete two additional data units.

The camera switch's verified 20-byte extent lets the neighboring 144-byte
`MainRdata_80109480` link intact. The CAS sequence pointers support callers
without completing the parent callback tables. The 11-byte fog field at +228 in the first
camera record links `EGSDisplaySort` to `GsSetFogParam`. Its last three
bytes are the color channels fetched by the SDK routine.

The assembly producer
`EGSDisplaySortSector` checks the count against 95 before indexing
`0x80121340` with a 32-byte stride. It increments the count and writes
through byte 31. The reset and both reader loads use the same GP-relative
counter. These 95 records support `sf_func_80013E9C` and
`EGSDisplayFogSort` (632 bytes total), leaving
32 unclaimed bytes before `gDamagePolys`. The BSS earns no data credit.

`gameSysTable[1]` points to INIT's `InitFunction_0A790`, which calls
`SysPostMessage`. The shared link resolves this cycle through the complete
`gDispatchFunctions` table and its selected mission providers.
The linker now resolves 37 descriptor pointers into the existing compiled
`MainRdata_80108AF0` allocation. Each template has a six-word header and
a padded module name. `OBJ_SCEN` uses a separate handler. The descriptors
add no data credit and do not prove any mission callback by address alone.

At `aeb274be`, seven MAIN functions and INIT's `SysInitSound` joined.
The controller, animation, particle and volume fields share existing
compiled allocations. `WhichBoneIsHit` also needs four runtime cosine
words. The edge workspace has storage. `iEdgeValidate` depends on
`GobjCollideLoop` through the face-list collector.

At `a43fafab`, five MAIN functions joined. `SortEMDs` uses the frame
and position fields of the first two point sources. `EGSDisplayStopLevel`
clears fields in camera 3. `EGSFileOpenFog` copies 144 **words** (576 bytes),
ending at `exeTickTimerArray`. The remaining two functions use six
animation matrices and a pair of NPC projection vectors.

At `cd703eea`, nine MAIN functions and three MENU functions joined.
Radar scales, the multiplayer coordinate tables and MENU's heap pointer
share the existing `gInterface` allocation. `SysMovieInit` caps each
sector array at 27 entries. The XA callback reads 16 words into the
64-byte buffer between `TheCue` and `gChannelStatus`. These views and
runtime buffers add no initialized bytes.

At `358a40e8`, 31 existing functions and the complete 48-byte
`MainDataParticleFuncs` table joined. `ParticleInit` creates two light
records at a 52-byte stride. The second light starts at offset 56 and
its frame pointer is at offset 100 in the 104-byte pool. Glass texture
coordinates, wind phases and effect vectors are runtime storage only.

At `cec7e71a`, 31 existing MAIN functions and MENU's `MenuFunction_01F44`
joined. The save routines use 30 frames of 36 bytes and two parallel
30-word arrays. The common loader initializes up to 34 next/previous
indices. The animation and interface views at offsets 4, 8, 12 and 20
share the original item table, not separate allocations.

At `25d77d90`, `levelLoadHeader` linked `__relocDispatch` and `__reloc`.
The 16-byte position vector immediately after `gUserXACallbackFrame`
also anchors the startup record: `0x8011FA4C + 0x22704 = 0x80142150`.
The entire 4,884-byte `MainData_8011BD98` now links, replacing 804 bytes
of uncredited support declarations. This adds 4,080 physical data bytes
and 4,884 bytes of whole-unit credit.

At `98a259b4`, five controller and four streaming SDK exports joined
alongside `checkStreamReadyCallback` and `EGSFileStreamPlay`. PADPORTD's
624 bytes fit between `DSTACK` and `HWD0`. PADCMD calls helpers within
the final 172-byte `_padCmdParaMode` export, not the omitted `_padSetMainMode`.
The 16-byte C_011 and C_004 reservations precede `StFunc1` and follow
`StMode`, respectively. The original DSCB and LIBMCRD callback translations
agree instruction for instruction, including the reference to `GlobalCallback+4`.
MAIN counts that body once. MOVIE imports it as `DsReadyCallback` so its
own `MemCardCallback` still accesses overlay storage.

At `c866edaf`, 11 existing MAIN functions and six new SDK objects
link. `CdRead` and `CdReadSync` call offset 888 in the original 1,376-byte
private prefix, without inserting the omitted `CdReadBreak`. The ISO9660
cache spans 9,216 bytes between `GsCLIP3near` and `gAMEGroups`. This
resolves both HOG open routines: INIT's `SetupTerrain` now binds to
`EGSHogOpenDirectoryOnly`, while other callers retain `EGSHogOpen`.
`iSndRegisterXA` uses the existing 28-byte string owner at offsets 0 and 16.

At `aee6d764`, four existing MAIN functions and seven new SDK exports
joined. Sound startup and reverb use the three allocator globals in the
16-byte S_M allocation and the 120 bytes following S_INI's version tag.
MAIN's `MemCardCallback` reads and replaces one word eight bytes before
`_waitTime`. It does not import MOVIE's separate memory-card storage.

At `62730cf0`, five existing MAIN functions and eight new SDK exports
joined, including graphics initialization, display swaps and `BreakDraw`.
The original GS_001 BSS fills the 32 bytes between the GPU queue and
`GsORGOFSX`. The display and clipping fields follow the GS_001 and GS_104
common declarations. `GsIDMATRIX2` shares the 32-byte camera default record.

At `be6a8ef2`, 17 existing MAIN objects and 16 new SDK exports joined.
The GPU driver resolves all 15 dispatch targets inside `SetDrawEnv` and
its calls to and from `_GPU_ResetCallback`. The original 336-byte scratch
area and 6,144-byte queue follow the light matrix, leaving 32 bytes before
`GsORGOFSX`. The 544 diagnostic bytes agree with the compiled tables.
The whole 4,520-byte `MainData_80116BF0` now replaces 3,736 support bytes;
its version tag comes from the C source, not the differing 4.4 prefix.

At `8305c483`, eight existing MAIN objects and four new SDK exports
joined. The four private LIBETC handlers are instructions inside `SetIntrMask`.
All seven original INTR data relocations agree with the C callback table.
The linker resolves those pointers, including a cycle through `InterruptCallback`,
`startIntrVSync` and `startIntrDMA`. This also links the CD and SPU DMA callbacks.

At `4c9d9f90`, `gte_init` and six new SDK objects joined. PADMAIN's
32-byte interrupt records follow `StStartFrame`, then PADCMD occupies
16 bytes before `syncResult`. FIRST's 48 bytes precede the 12-byte
`GlobalCallback` array ending at `_waitTime`;
PATCHGTE's 16 bytes follow `_spu_RQ`. These are uninitialized storage.
`InitGeom` saves its return address in the 16 zero bytes at `gPanTable+736`,
verified against the original MSC00 data. The three pinned 4.5 signatures
link as read-only data within `puts`, `_96_remove` and `InitGeom`, not as
extra objects. Each export agrees with the 4.4 body and relocation records.

At `18704a9d`, `snd_BankTransfer` and seven new SDK objects joined.
The SPU module's 96 data bytes and 80 diagnostic bytes agree with the
compiled declarations. Calls into `_spu_init` and `_spu_FsetPCR` retain
the original offsets within each export, not a shared module address.

At `2a6b83f7`, eight existing objects and eight new SDK objects joined.
`sprintf` and `PadInfoAct` resolve 45 and five switch entries respectively.
The 1,584-byte private PADIF module counts once. Its original 48-byte
data section straddles the last 16 bytes of `gPanTable` and the first
32 bytes of `padIntFunc`. All five callbacks resolve inside PADIF.
This closes `MainData_8011E344`, replacing its 156-byte SPU fragment.

At `23a7ef23`, 49 existing MAIN functions joined with the shared audio,
animation, NPC, controller, shadow and collision state. The event engine
initializes 32 records of 36 bytes. The XA queue wraps after eight
32-byte entries. Retail shadow processing uses six 60-byte slots rather
than the smaller prototype allocation.

At `4870d51a`, `ReadController`, the 140-byte matrix switch and six
new SDK exports link. All 35 switch relocations target instructions in
`Gssub_make_matrix`. `_make_packet` uses a 44-byte diagnostic followed
by a separately owned zero word. `_padSetActAlign` takes two callback
addresses within its own text, not pointers into another export.

At `5f053b00`, 15 existing MAIN objects and eight new SDK exports joined.
Five BIOS routines use the recovered interrupt handler, three verified
diagnostic blocks and the result buffers followed by three timeout words.
The three `CdControl` variants use the original 128-byte command table
at the start of `D_8011CEB8`. File close, rewind and stream pause now link.

At `bff970ca`, seven existing objects and six new SDK exports joined.
Five CD BIOS routines use two verified ranges of `CD_intstr`, excluding
the six relocated pointers between them. `VSync` references only the
24-byte register and counter suffix of its original data section. The
4.4 version tag differs from retail and supplies no binding or credit.

At `09824a62`, 17 existing MAIN objects joined with level objectives,
camera springs, sprite maps and fields in the two player records.
INIT writes the same 67 sprite records that MAIN indexes in `SpriteGet`.

At `2ae0ac16`, 16 existing objects and four newly measured LIBGS
exports link: `GsGetLw`, `GsSetView2`, `GsSetLightMode` and `GsSortFastSprite`.
The original common declarations establish the 128-byte coordinate stack
and two halfword sprite offsets. The world matrix shares `D_8013CC50`.
The camera update now resolves the full 16-byte `MainDataGameCameraModeDef`.

At `06a3af82`, 46 existing MAIN objects joined with shared save, level,
animation and geometry state. Save clearing and card serialization agree
on 152 player bytes and 6,356 level bytes. The retail window arrays have
seven pointers each, not the prototype's six: `LOSVerifyHits` caps the
count at seven, and each array ends at the next retail allocation.

At `e7d112ff`, seven newly measured SDK exports joined using the matrix
stack, root counter, video mode and GPU environment declarations. This
also brings in `iFacelistTransformEmdGameObjectFaces` and `snd_InstallSoundTick`.
The importer checks the original module data against compiled C before
translating references. For LIBGPU it accepts only `GEnv` through the
byte before `_qin`, excluding the neighboring relocated function pointers.

At `eab0046c`, 56 existing MAIN functions joined with terrain, streaming,
camera, controller and string storage. The vibration switch covers all
20 bytes of `MainRdataJtbl_801088AC`. Runtime storage earns no data credit.

At `53af5224`, nine newly measured SDK exports joined: seven LIBCD
streaming functions and two LIBPAD timers. The original common records
give the storage widths, including the two-byte `Stsector_offset`.
The streaming globals retain their prototype offsets from both
`gChannelStatus` and `gAutoFreeState`, including `StEmu_Idx` and `StRingBase`.

At `b643fd2c`, 16 MAIN objects and eight overlay objects joined on
unchanged inventories. `CdBiosReadInterrupt` uses the original CD table
fields and three eight-byte result buffers. The complete 920-byte driver
allocation replaces its uncredited 164-byte fragment. The quip ID is
the first XA callback's ID field, not separate storage. That completes
the last XA dependency of the 384-byte script condition table.

At `3cbb4776`, 53 existing MAIN functions, five new SDK exports and
INIT's `iLevFileUseObjectSounds` joined the link. The SDK importer retries
callers after later definitions become available, including `MatrixNormal_0`
after `VectorNormal`. GS_107's common references resolve to the world
light and color matrices. The level reader and `ObjectGetSong` share
one eight-entry sound table.

At `5d0e7544`, 40 MAIN functions and INIT's `EGSDisplayReinitCameras`
joined the link on unchanged inventories. The initialization loops bound
14 animation records, 60 damage polygons and five image records. LIBGS
common declarations establish the 92-byte drawing environment and two
32-byte matrices. Camera field views share the existing five-record pool.

At `686a67bf`, 22 existing MAIN slots and four newly measured SDK
exports joined the link. `SpuSetCommonAttr` and `SpuSetVoiceAttr` now
define all 30 jump targets from their original PsyQ switch relocations.
The combined link uses the final 16 bytes of `S_INI` and the 288-byte
`S_N2P` data section for the existing `MainData_8011E444` slot. The SDK
has no relocation at offset 40: the apparent `L_800E8000` reference in
the individual C match is packed pitch data, not a code dependency.
This resolves `snd_FinishVoiceAllocation` and `SysPlaySong`.

At `1a7b9297`, 77 more MAIN and four more INIT objects linked on unchanged
inventories. `ParticleStart` uses the pointer in the second `gMultiTextures`
descriptor. `link/texture_view.c` exports that field from the compiled C
table, whose three pointer relocations resolve to real texture arrays.
The tick timer pool ends at the 100-entry message queue. Runtime storage
adds no initialized data credit.

At `bc2c3dba`, 52 previously measured objects and seven new SDK exports
joined MAIN. `VectorNormal` calls the shared helper 48 bytes into
`VectorNormalSS`. The entire 416-byte MSC02 data section uniquely matches
the compiled `rsin_tbl` array at offset 2,064; its lookup starts 20 bytes
later. This is not the separate `_nrm_dat` table. The SPU module declares
20 bytes for `_spu_RQ`. `SpuSetKey` uses the base at `0x8014210C`, while
`_SpuSetAnyVoice` uses a displacement of -392. Both now link against the
same runtime definition, enabling the sound tick and voice allocator.

At `97131940`, 56 previously measured objects and the newly measured
`ratan2` export joined MAIN. Its PsyQ section-base expressions refer to
the module's offset-zero `ratan_tbl` export.
The full link still includes each original unsplit object.

The SDK importer translates original
PsyQ jumps and supported high/low address pairs into MIPS relocations.
`SquareRoot0` and `SquareRoot12` use the independently compiled `SQRT`
table. The modulus routine's local origin is the identical 16-byte span
32 bytes into `gEGSMathIdentityMatrix`, so the relocation targets that
definition with a section-relative addend instead of displacing the array.

The measured inputs plus `link/runtime.c` combine into a **relocatable** object (`ld.lld -r`),
which permits unresolved references. The full fixed-address link fails.
There are no duplicate global definitions. None of the 328 unresolved names
points into the startup-cleared BSS range `[0x8011F48C, 0x80142150)`.
The display uses ten draw-area packets, ten offsets and ten centers for
five cameras across two buffers. The two eight-byte gaps remain unclaimed.
`EGSDeviceRender` wraps the frame tick index at 100.
The runtime support object defines shared storage, not file bytes. Its
NOBITS sections must agree with active references. `GameSysLevelStop`
clears 2,744 bytes and `SetupMultiplayer` accesses two 1,372-byte records;
the second player symbol aliases the second record. The linker uses the established
GP of `0x8011EC64`; it does not create BSS objects from guessed addresses.
All seven MAIN name conflicts now resolve to real definitions. The
camera pool holds five 480-byte records before the display callbacks;
`EGSDisplaySortFogScrim` independently names the mode field at +24
used as an alternate base by `HMDInitOT`. `iCmnFileWeaponTable` limits
the item table to 34 records of 36 bytes, ending at the teleport queue.
`NPCKill` uses the +16 view. There are also 39
overlapping read-only section pairs, including 18 identical table ranges
emitted by both a function and a separate data object.

The `c4ca8abb` update linked 80 more MAIN objects on the same inventory.
`CobjInit` establishes the collision pool and sector layouts. `ParticleInit`
and `ParticleFree` agree on 120 records of 116 bytes. `ParticleUpdateTracer`
now resolves its transform entry to the assembly owner's existing storage
label, exported in the scratch ELF without changing any section bytes.
Static equality does not verify runtime execution of the copied code.

The earlier `ab21ee01` change linked 362 more MAIN objects on the same inventory.
`InitPointSources` and `SortHMDs` establish ten 44-byte records. The
initialized camera pointer selects record two. This and the sound and
sector storage definitions unlock the two remaining `.sdata` objects.
The display pool, input maps, voice channels, animation slots and text
windows use the array bounds and strides in their matched consumers.
For identical embedded constants, the linker can redirect a local section
reference to the named object in a larger source table. This keeps
`MovementGobjAttachToParent` and the other users of `D_8010A7BC` linked
without discarding its neighboring constants or counting it twice.

## Overlays

**847/855 objects (99.1%)** link across shared overlays, missions and BNRs.
The original 520-object inventory has 516 linked objects. The
[embedded modules](MISSION_OVERLAY_SCOPES.md) supply 331 of the other 335 objects.

| Embedded scope | Modules with linked sections | Placements checked | Linked objects | Linked `.text` bytes | Linked data bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| MISSION | 22/22 | 43 | 145/145 | 35872 | 5704 |
| BNR | 38/38 | 219 | 186/190 | 91376 | 1992 |

The BNR text sections contain 91,280 code bytes plus the existing
96-byte RAIN storage exclusion. Only code receives code credit.
One object also supplies a complete switch table, giving 332 distinct
report units. Repeated placements, imported
MAIN and INIT sections, and unowned fill add no credit. BNRs use a
nominal base to check position-independent bytes, not a claimed heap
address. An included section alone does not complete a module.

The shared ELF adds 59 routines (36,468 code bytes) from 25 BNRs
across 162 placements, including US `OBJ_SND_0000`. Each module
has a separate file range. Its local graph can use its own definitions
and real MAIN providers. Twenty calls to INIT also require the exact
caller, JAL offset, original source relocation and complete linked
function. No mission or neighboring BNR supplies a coincident target.
None of these additional graphs contains a module GP relocation.
The audit keeps the primary, separate and shared proofs distinct.
The primary unresolved lists still describe each original link.

The catwalk module supplies a non-null 68-byte shake record just before
the flashlight record. The light detector sets and reads a 32-bit limit,
a 16-bit object ID and a one-byte state. Both modules and the interaction
dispatcher call the actual INIT providers. INTR's guarded sound call is
dormant in all ten campaign placements. The static proof uses the ARENA1
sound function and verifies the multiplayer test, its branch and the call.
Together these modules add 5,308 code bytes.

Ten BNRs need a second relocation stage.
For each module, the linker preserves the already verified MAIN and
overlay sections, then resolves the module's own GP-relative operands
against its nominal base. The runtime instructions use the module base
in `s7` loaded by `__relocDispatch`. Both GP values, every referenced
symbol and all 4,086 original sections must survive a second comparison.
Using MAIN's GP for the new operands fails the relocation range checks.

Twenty-seven roots add 31,928 code bytes. FNPC appears in HWAY and GULAG2.
Neither single-player placement executes the guarded ARENA1 sound call.
Its static target remains the real ARENA1 function. The five local FNPC
arrays occupy a 1,712-byte zero-filled tail used only for support.
ELEF and SNKF use local timer callbacks and their own INIT entry points.
The SNKF message is a field of the existing string declaration and
receives no additional credit. SCAM uses two local branches to its
secondary function. IMAG stores six halfwords of texture information.
Each module links its own storage and initialization calls.

Four PARA routines in COLO and WRECK contribute 5,560 of those bytes.
The last vector load reads two words beyond the original 72-byte data
unit. An independent 80-byte declaration covers that access and agrees
with the existing source for the entire shared prefix. The additional
eight bytes and the four previously linked helpers earn no new credit.

RAIN and SNOW add 6,392 code bytes. The mask copies use four words,
one more than the tracked data prefix contains. The linker checks the
larger declarations against the original data owners and both modules'
retail bytes. RAIN copies 24 words into its branch-skipped storage.
The source spans the entire 92-byte `EGSDisplayTransformWorldToScreen`
and the first word of `EGSFastCalculateZ`, just after the return delay
slot. Both source functions retain their own extents. The 96-byte
destination stays outside both code and data credit.

VEH and HELI contribute another 6,244 code bytes. The four VEH
impulses cover the final 64 bytes of a 100-byte data declaration.
HELI copies a 32-byte plane from its own file. Ten module-relative
operands, their preceding moves from `s7`, and the final provider
sections are verified. All 12 vehicle and helicopter placements
are checked against the selected levels.

Two modules each have an independent partial ELF with its own `_gp`.
`OBJ_PARA_20F4` (172 bytes) copies four words from S7 +0x2A88, a
16-byte field in the existing 72-byte data object at +0x2A58.
`EGSFrameTransformVector` and its dependencies link without GP relocations.
`OBJ_RAIN_0394` (64 bytes) uses the game GP for the `ParticleGroupFree`
dependency chain. Each ELF resolves and verifies its own support sections.
Only the two new routines count. Neither primary ELF includes its second
routine, and no relocation crosses between links.

The VEH link adds 2,972 code bytes at offsets +0x1308 and +0x1358.
The dispatch trampoline saves `s7`, calls into the loaded module with
its base in `s7`, then restores the original value. The timer path
copies `s7` into `a0` before adding the relative callback offset +0x1250.
The MAIN queue still uses the game `gp`. The two direct ambient-sound
functions do not touch either register. The check assumes normal
callee preservation on return from deeper callees.

The first link resolves MAIN support under the game `gp`. The second
retains those verified sections at the same addresses and resolves
the callback with the module origin. Only the ELF metadata of the
already-linked support changes. Both links verify the actual MAIN
sections. The second checks the original VEH bytes in all nine
placements. The callback at +0x1250 already has a primary proof and
receives no extra credit. The proof covers the two routines and
their dependencies, leaving the enclosing dispatch body open.

The two `OBJ_PARA` list routines link 160 code bytes once across COLO and
WRECK. Eight HI/LO pairs in the reset, initialization and two transfer
routines identify four-byte MAIN list heads at `0x8011F644` and `0x8011F67C`.
Reset and initialization link in the BNR image. The two transfer
routines now link against the shared dispatcher.

The two train initializers link 476 code bytes in separate mission images.
Both pass a pointer in `a1` to MAIN's `GameCameraShakeStart` at function
offset +0x64 with magnitude -1 and duration 3. The camera pool and the
last field at +64 establish the 68-byte record. TRAIN's record at +0x1BC0
ends at the retry counter. TRAIN2's record at +0x2C8 ends at +0x30C,
leaving four unclaimed bytes before the sector fill. Neither adds data credit.

`OBJ_EFX` links separately against LABS1 and SLUMS2 but contributes 596
bytes once. MAIN's flashlight and weather storage also close `OBJ_LROT_0000`
and `OBJ_SNOW_0774`. `PlayerInit` stores indices 1 through 3 into the
three grenade object and frame slots with a -4 addend. The pickup message
base is the shared queue minus 0x424. Neither biased base is a new record.
`iSysStartMovie` passes the static chunk boundary to `MovieOpen`, not a
TITLE string. In the MOVIE link, `playback_calls` verifies three calls
from `iSysStartMovie` and the call to `MovieClose` from `SysStopMovie`.
All four JAL instructions and source relocations resolve to the selected
MOVIE functions. Both MAIN callers link in the shared image.

MENU's two compiled objective records retain 64 bytes of callbacks.
They support `menu_05C94` and `iSetupParameters` (1,252 code bytes)
without completing the parent data object.

`ModelStreamInit` uses two MAIN model headers and two HOG pointers.
The animation root at +12 belongs to the same 40-byte record. TITLE's
21 level entries share storage with the tally labels, and the tally
declaration retains six relocations, including the arena name table.

**442/520 objects (85.0%)** link across the four shared overlays. TITLE's compiled query and namer fields and runtime string slots
support `title_052D8`, `iInitializeMpMain` and `iSetupMpPlayer` (1,016 bytes).
The views use the existing storage and earn no additional data credit.

The TITLE mode views preserve all 55 relocated pointers in the 15-record
`mModes` table, including both `SysStopMovie` entries. The callback fields
at +24 and +28 use the same 32-byte stride. Additional views cover the
multiplayer modes, positions, demo index, input state and five tally labels.
The save format string and the following four-byte word come from
two compiled declarations. A final one-byte empty string supports
`iProgramMpController` and the multiplayer mode table. Six compiler switch
tables and seven compiled fragments cover the complete 1,937-byte TITLE
read-only unit. Its unsplit parent earns no extra object credit.
MAIN clears and reads the same one-byte cheat flag tested by TITLE.

ARENA1's damage routine stores three consecutive vector components. Its
death routine reads the win limit at +137 in `gMpGameInfo`. These fields
reuse existing MAIN storage across all 20 placements. The storage earns no
extra data credit.

TITLE clears 1,392 bytes each for 29 border packets and 58 border lines,
then 1,128 bytes for 47 grid lines. These buffers end at the movie timer.
Their word fields support four screen animations and `AnimateTitleMode`
(2,988 code bytes).

Three more INIT routines link 1,032 code bytes. `CASInitOnceOnly` writes
and reads the animation pointer following the action pointer. `NPCInit`
resets two halfword IDs between the visibility distance and damage sender,
then writes the countdown byte that MAIN decrements. `init_09CB0` counts
the two VRAM files through the halfword at `D_8011F1DC + 4`. Its filename
buffer follows the terrain filename buffer. The two 40-byte buffers lie
between the end of the texture page map and the stream request pool.

Five INIT functions (3,664 bytes) use MAIN's world-loader state, level
completion callback slot and camera fields. The scrim setup writes 13
eight-byte rectangles between the 13 draw packets and the animation
array. The camera relocation named `D_80121D4C` actually points to
`D_8011F04C + 8` in US retail. Three mission functions (144 bytes)
also link against the shared callback slot.

INIT's camera and target dependencies account for 13 more functions
(5,220 bytes). `SYSCameraInit` clears four 140-byte frame records,
twenty 324-byte movement records and two camera pointers. The pools
fit exactly between MAIN's projection and matrix arrays. The camera
and collision initializers share one compiled 16-byte vector at
`0x80158BEC`; only the verified zero-addend HI/LO pair is redirected.
`TargetInit` writes halfword 39 of `mProbTable`. `TargetInitGobj`'s
236-byte allocation agrees with the prototype's shared target record
immediately after the sound table. The separate `OBJ_LIR` and `OBJ_LSPT`
links also gained their entry functions (1,692 bytes together).

At `5041fc39`, compiling declarations separately added 22 INIT functions,
four MENU functions and three TITLE functions plus TITLE's 112-byte
`mMpModelFilenames` table. INIT's level and texture names resolve through
original pointer relocations to compiled strings. The shared link now verifies
the entire 818-byte declaration with the 92-byte `LoadLevFileBlock`
table, including its initial null and 22 pointer relocations. It replaces
the two separately checked fragments in that ELF. The same provider
also closes `iLoadCommonDatFile`.

At `85f6246d`, MOVIE gained six existing functions and all
eight remaining SDK exports. `mcError` and `mcPath` are instruction labels
inside `MemCardUnformat`. The two file switches point to verified labels
inside `MemCardReadFile` and `MemCardWriteFile`.

MOVIE's 824-byte read-only allocation now links once: 168 bytes of C
declarations, the 204-byte `MemCardAcceptCallback` compiler switch and
452 bytes of C declarations. The overlapping unsplit object still does
not count. `MoviePlayNextFrame` links with MAIN's `SysStopMovie` in the shared ELF.

At `d0a4ca93`, MOVIE gained 11 existing functions and nine
new SDK objects. The decoder uses helpers inside `DecDCToutCallback` and
the compiled MOVIE data table, not the five differing bytes at offsets
267-271 in PsyQ 4.4. The 80-byte LIBPRESS and 32-byte USERFUNC diagnostic
ranges alone did not earn data credit. The original 152-byte PATCH prefix and all three patch routines
now link, allowing `InitCARD` and `MemCardInit` to join.

MOVIE's `movieStartStreaming` links through MAIN's streaming
chain. `MemCardStop` joined with MAIN's interrupt callbacks.
`RestoreSubobjectives`, `iSetupMpMain` and `iSetupMpOptions`
joined with the formatter and controller dependencies.
At `0bd58d9a`, INIT gained three functions using MAIN's NPC,
shadow and animation storage. `LevelLoadHMD` writes 165 base and 20
additional block pointers, ending exactly at `gMpGameInfo`. The fallback
list addresses inside that array are views, not separate storage.
TITLE gained `iLoadSettingsComplete`, `iRunSelection` and `iKillCursor`
with shared multiplayer fields and two 32-byte cursor records.

TITLE's `iSetTextRect` shares MAIN's text rectangle.
`MoviePause` joined with the CD command dependencies.
At `09824a62`, ten INIT functions and one MENU function joined.
The level loaders address an 844-byte objective record, eight 92-byte
texture animations and two 24-byte briefings in MAIN, not INIT BSS.
The view changes unlocked three INIT objects: `CollisionGobjInit`,
`iPlayerCollisionInit` and `EGSLensFlareInitCamera`. At `06a3af82`, ten
INIT functions and TITLE's `iReinitMpInfo` joined. The latter shares
MAIN's two 68-byte multiplayer records.
At `eab0046c`, eight INIT functions and TITLE's 24-byte `mMpSetupGlobals`
joined. INIT clears 32 common and 43 level-name pointers;
TITLE points to level-name index 23. Active relocations in both overlays
anchor these shared MAIN arrays, so even a MAIN audit needs those inputs.
The MAIN streaming routines unlock three existing MOVIE objects:
`MovieResync`, `movieGetFrameFromStream` and `movieVLCDecodeFrame`.
TITLE's filename letters and prompt slots now support 256
additional initialized bytes, including the query and namer entries.
At `24545cb6`, `_card_format2` and 21 of 22 newly measured
MOVIE exports joined the link.
The original BIOS module supplies the relocation offsets for eight
event handlers and the call from `_card_start` to `_clr_card_event`.
The BIOS and USERFUNC BSS sections are 64 and 80 bytes respectively;
`mcChannel` is a field of the 88-byte `mcState`. These definitions
support the card routines without adding initialized bytes.

At `7de42294`, 14 existing TITLE objects and two existing
MOVIE objects joined the link, plus eight newly measured relocation-free
MOVIE SDK exports (124 bytes). `StartCARD` now calls the original
`StartCARD2`; `_patch_card_info` saves its return address in MOVIE BSS.

Each shared overlay compiles its own runtime storage. Both discs must
have the zero suffix recorded in `overlay_data_scope.json`. This storage
earns no data credit. TITLE's 15 file records, menu stack, selection
rectangles and string buffers support the initialized pointers and menu
operations. The player settings view starts at entry 3's setting field;
the caller adds 28 bytes to reach entry 5's label. The string table
retains the 126-pointer prototype prefix. Three further retail word loads
identify two chooser prompts and a save string. The last word stays unclaimed. [INIT and MENU storage](OVERLAY_DATA.md#init-and-menu-storage-boundaries)
supports thirteen INIT functions (3,160 bytes) and six MENU functions
(1,512 bytes). The five 24-byte progress lines supply INIT's coordinate
view at byte 16. MENU initializes 35 string handles and 21 level records.
Its option and controller fragments retain 25 string-table relocations
and one query pointer. Their 424 bytes do not complete the callback parent.
Only the functions count, not the BSS or preceding alignment.

Missing names, conflicts and overlaps below refer to the original
per-image attempts. The linked totals include the verified shared image.
Each section counts toward its source image once.

The overlays reuse
[runtime addresses](OVERLAY_RUNTIME_MAPPING.md), so each gets its own
link. Each link includes actual verified MAIN dependencies, rechecked
against MAIN on both discs but never counted again.
The shared inventory uses 488 distinct function objects and 32 data objects.
The historical shared INIT trial for `EGSFrameLinkParent` duplicates
the same file offset and is not included twice. The rows below describe
the core and shared images only.

| Target | Input objects | Linked objects | Verified bytes | Missing names | Binding conflicts | Overlap pairs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| MAIN | 2532 | 2502 | 941462 | 328 | 0 | 38 |
| INIT | 175 | 174 | 66090 | 46 | 0 | 0 |
| MENU | 109 | 108 | 36810 | 76 | 0 | 7 |
| MOVIE | 80 | 79 | 21920 | 15 | 0 | 1 |
| TITLE | 156 | 155 | 47029 | 71 | 0 | 6 |

## Reproduce the audit

Start with a fresh [US retail build](US_VERIFICATION.md#rebuild-the-report-against-both-us-discs).
Use `clang` and `ld.lld` 18.1.6 on PATH or set `SF_LINK_ZIG` to the Zig 0.13.0
executable to use its bundled LLD. Keep `SF_PSYQ_LIB` set to the private
4.4 library directory (including `Libds.lib`) and `SF_PSYQ45_LIB` to the private 4.5 directory
containing the three [pinned signature libraries](SDK_LIBRARIES.md).

```sh
python3 link/combined.py MAIN
python3 link/combined.py ALL --partial --check-status --stage-report
```

The first command tries the full link and currently exits nonzero. The
second also attempts full links but explicitly accepts verified subsets.
It checks the README badges and table above against fresh measurements.
Run it before publishing any change to the counts. Replace `ALL` with an
individual target and omit both reporting options for a diagnostic run.
An overlay invocation first links MAIN. `--stage-report` updates only
US completion metadata and the report digest, not the matched inventory.

Both reporting options require the original US disc ZIPs for the embedded
links. Place `Syphon Filter 2 (USA) (Disc 1).zip` and
`Syphon Filter 2 (USA) (Disc 2).zip` in `local/inputs/` or pass
`--disc1-archive PATH --disc2-archive PATH`. Without reporting options,
pass both paths to include embedded modules in an `ALL` diagnostic.

For exploration, `--incremental` reuses SDK assembler output keyed by
compiler binary, flags and exact assembly input. All links and both-disc
comparisons still run. Publication options reject this flag.

`INIT` and `ALL` additionally build `local/build/combined/MAIN_INIT/closed.elf`
from both sets of original relocatable inputs. The two audits retain
`standalone_objects` and `standalone_sections`. The joint image is checked
against each disc's executable and INIT separately. In `ALL`, MOVIE and
TITLE each check the MAIN caller listed in `reverse_main` against both
executables. MAIN records them in `movie_callers` and `title_callers`;
neither caller is in the MAIN/INIT ELF.

Each run writes `audit.json`, `combined.o`, linker scripts, maps, logs
and `closed.elf` under ignored `local/build/combined/<target>/`. The audit
lists definitions, per-object relocation bindings, conflicts, aliases,
overlaps and the selected objects. The linker reads `.o` files, not
ByteMatch target slices. It shortens only verified zero alignment tails
in working copies. SDK code comes from original library symbols checked
against manifest hashes, never from retail relocation fields.

The subset excludes objects with missing or ambiguous dependencies, then
removes their dependents until the remaining set is closed. When a linked
function emits its own table, overlapping data objects are excluded and
dependencies checked again. Real definitions can satisfy alternate names;
no missing function or variable is supplied by a stub or address assignment.
Unused declarations can remain in the symbol table, but no unresolved
relocations are allowed. Every linked section must match its address,
extent, manifest fingerprint and bytes on both discs.
