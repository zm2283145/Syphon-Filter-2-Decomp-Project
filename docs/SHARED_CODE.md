# Shared C batches from SF1 and SF3

The SF1 decomp's exact-build ledger contains 166 reconstructed functions in
the local snapshot examined here. Their original SF1 retail bytes were scanned
against the supplied SF2 NTSC-U retail executable. Thirteen had one aligned exact
hit in SF2; the compiled SF1 C fingerprint matched each SF2 target span.
The C bodies and minimal partial layouts were adapted into this repository
under the SF1 project's MIT license. The SF2 build then independently compiled
each C body with the pinned PS1 toolchain and compared its linked function
bytes with the supplied SF2 retail bytes. All thirteen matched exactly.

| Function | SF2 retail location | Exact bytes | Scope |
| --- | --- | ---: | --- |
| `EGSDisplaySetFogColor` | `0x80015CC4` | 56 | main |
| `EGSDisplayGetHAWithType` | `0x80015DC8` | 68 | main |
| `EndFlash` | `0x80016BC0` | 32 | main |
| `EGSAnimGetBox` | `0x80017E3C` | 80 | main |
| `EGSMath_VectorINTtoFIX` | `0x80022940` | 56 | main |
| `EGSMathINT_Solve2LinearEquationsIn2Unknowns` | `0x80023508` | 148 | main |
| `EGSHogGetBlockCount` | `0x80026D04` | 36 | main |
| `SpriteSetMultiXY` | `0x800568A4` | 120 | main |
| `CobjAddCollisionBoxGobj` | `0x800975AC` | 80 | main |
| `CobjRemoveCollisionBoxGobj` | `0x800975FC` | 32 | main |
| `AddFaceToFaceList` | `0x8009AF88` | 64 | main |
| `TextComputeChecksum` | `0x800A7938` | 48 | main |
| `EGSFrameLinkParent` | `BIN/INIT.OVL` offset `0xDE7C` | 52 | overlay |

The twelve main routines total **820 exact bytes**. The overlay routine adds
**52 exact bytes** outside that main-code scope. `EGSFrameLinkParent` also
appears at `0x801CA40C` in the retail executable's embedded overlay copy;
the `INIT.OVL` file offset, not an assumed runtime overlay load address, is
the target used in this batch. The four shared retail overlays are identical
between Disc 1 and Disc 2, so this code evidence applies to both discs.

The SF3 decomp's named retail functions were also searched against SF2 retail
main code. Fourteen additional functions have one aligned exact SF2 hit. Their C
was adapted under SF3's MIT license and independently compiled at the SF2
addresses. Both retail discs match the resulting bytes exactly.

| SF3-derived function | SF3 retail | SF2 retail | Exact bytes |
| --- | --- | --- | ---: |
| `a_prim` | `0x80013114` | `0x80013000` | 64 |
| `EGSDisplayHAGetHipMotionArray` | `0x80016268` | `0x80015E0C` | 76 |
| `EGSGeometry_GetFuzzyDistancePoint2Point` | `0x80027D88` | `0x800273DC` | 148 |
| `iJoystickGobjIsInRegularOrFallingRunAnimation` | `0x80052FF4` | `0x80051A94` | 112 |
| `movementGobjIsStopMoving` | `0x800686C4` | `0x80066270` | 144 |
| `MovementBasicInfoReset` | `0x80068874` | `0x80066420` | 156 |
| `MovementBasicInfoUpdate` | `0x80068910` | `0x800664BC` | 204 |
| `MovementBasicInfoUpdateCurrent` | `0x800689DC` | `0x80066588` | 136 |
| `iTranslateString` | `0x800A8464` | `0x800A58AC` | 132 |
| `TextSpriteInitialize` | `0x800A86B4` | `0x800A5AFC` | 76 |
| `ShadowCalculateProjectionMatrixTranslation` | `0x800B2488` | `0x800AF91C` | 100 |
| `iFaceCollisionClearOutTempProximityBits` | `0x800B7230` | `0x800B4000` | 52 |
| `AddPrim` | `0x800F6F20` | `0x800F41B0` | 60 |
| `snd_ToneOwnerProc` | `0x800FCB1C` | `0x800FA7AC` | 48 |

Together, the SF1 and SF3 imports account for **2,328 exact main-code bytes** in
26 functions, plus **52 overlay bytes** in one function. All fourteen SF3 sources
are present in SF3 commit `45735b7` and were independently verified against
SF2 retail.
`AddPrim` excludes a trailing padding nop from its mapped prototype interval.
All three movement intervals also match the named SF1 November 1998 and SF2
January 2000 prototype code byte for byte.

Eleven main routines have corroborating names and exact spans in the SF1 and
SF2 prototype maps. `SpriteSetMultiXY` is the useful exception: the older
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
`config/shared_functions.json` contains only names, addresses, sizes, and
fingerprints. To recompile without game inputs, as CI does:

```sh
python tools/match_shared.py --verify
```

The [retail main-code range](RETAIL_CODE_SCOPE.md) is now established for a
full-scope ByteMatch code-byte percentage. Most individual function
boundaries remain unidentified; the report's direct-call inventory gives
only a candidate function count.
