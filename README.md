# Syphon Filter 2 Decomp Project

We're rebuilding *Syphon Filter 2* for the original PlayStation as readable
source code. **All ten retail builds match 100% of their tracked code and
data**, including level scripts. That's the US release and nine PAL builds
across English, French, German, Italian and Spanish.

[Browse the source](#source-layout) · [Compare releases](#code-matching-by-release) · [US linking](#us-linking) · [Verify the results](#verify-the-results)

A **match** means a rebuilt function or data block reproduces the original
bytes. A **joint link** checks whether the compiled objects also work
together at their retail addresses. The [US build](docs/US_VERIFICATION.md)
matches all 3,131 tracked functions. Four legacy TRAIN routines still match
individually. The [PAL reports](docs/REGIONAL_VERSIONS.md) measure matching
for each release. Joint linking is a separate step for PAL.

## Source layout

We consolidated 1,672 C files into **163 modules**.
All ten builds use these modules. Of the 2,748 distinct US C functions in
them, **2,621 (95.4%)** come from the same source in every build.

| Area | Modules | Where to start |
| --- | ---: | --- |
| [Main executable](src/main) | 82 | [Game loop](src/main/game.c), [game objects](src/main/gameobj.c), [camera](src/main/camera.c), [controller input](src/main/joystick.c) |
| [Overlays](src/overlays) | 21 | [INIT](src/overlays/init), [MENU](src/overlays/menu), [MOVIE](src/overlays/movie), [TITLE](src/overlays/title) |
| [Mission overlays](src/missions) | 22 | [Colorado](src/missions/colo.c), [TRAIN](src/missions/train.c) |
| [Packed objects](src/bnr) | 38 | [Rain](src/bnr/rain.c), [vehicles](src/bnr/veh.c), [scenery](src/bnr/scen.c) |

Each [regional manifest](regional) selects the shared functions and any
[PAL-specific implementations](regional/src) for that release. The build
compiles functions individually to preserve their compiler settings.
The [source guide](docs/SOURCE_LAYOUT.md) explains how to find a function
and check a module. [Assembly](src/asm), [SDK routines](src/sdk),
[data](src/data) and [level scripts](src/scripts) have separate build rules.

## US linking

The joint link covers **3,127 of 3,131 functions and all native data**.
Both TRAIN levels load the four remaining routines. In [emulator tests](docs/LINKING.md#train-scenery-in-memory),
the scenery updates ran in MAIN.

| US ByteMatch view | Linked bytes | Linked | Matched |
| --- | ---: | ---: | ---: |
| [Code excluding four legacy functions](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=us_code_nonlegacy) | 1,119,220 / 1,119,220 | 100% | 100% |
| [Legacy TRAIN scenery code](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=legacy_scenery) | 0 / 3,000 | 0% | 100% |
| [All tracked code](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=) | 1,119,220 / 1,122,220 | 99.73% | 100% |
| [Native data](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=native_data) | 128,795 / 128,795 | 100% | 100% |
| [All retail data including scripts](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_RETAIL) | — | N/A | 100% |

The default report tracks the native link. The [full retail report](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_RETAIL) keeps all 226,127 data bytes.
The [26 interpreted scripts](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_RETAIL&category=level_scripts) account for the
97,332 bytecode bytes. They assemble exactly and run through the
game's interpreter. The badges below count compiler objects separately.

[![Main link: 2502/2532 objects (98.8%)](https://img.shields.io/badge/Main%20link-2502%2F2532%20objects%20%2898.8%25%29-blue)](docs/LINKING.md#main)
[![Overlay links: 847/855 objects (99.1%)](https://img.shields.io/badge/Overlay%20links-847%2F855%20objects%20%2899.1%25%29-blue)](docs/LINKING.md#overlays)

In the [US ByteMatch report](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN),
striped bytes match individually and solid bytes also link together and
match every tracked placement on the US discs.

## US disc checks

- The [executable pack](docs/LINKING.md#us-executable-pack) matches both US
  executables byte for byte using linked MAIN sections, rebuilt overlays
  and original assets.
- All [26 overlay files](docs/LINKING.md#complete-overlay-files) match at
  all 51 disc locations. All [38 packed object modules](docs/LINKING.md#complete-bnr-files)
  match across 219 locations. The scenery module combines linked sections
  with the four individually matched routines.
- All [43 level archives](docs/LEVEL_SCRIPTS.md#complete-level-archives)
  match with assembled scripts, rebuilt modules and original assets.
- [Emulator checks](docs/LINKING.md#us-boot-check) reached gameplay in
  Colorado from both starting discs. Starting on Disc 2 required a swap
  to Disc 1. Hardware and a full campaign remain untested.

## Code matching by release

Select a badge to open that release's ByteMatch category. The
[regional results](docs/REGIONAL_VERSIONS.md) include data and script totals for
each PAL build.

| Release | Main game | Overlays |
| --- | --- | --- |
| US retail | [![Main code for SCUS_944.51_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCUS_944.51_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=main_code) | [![Overlay code for SCUS_944.51_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCUS_944.51_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=overlay_code) |
| PAL English v1.0 | [![Main code for SCES_022.85_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.85_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.85_MAIN&category=main_code) | [![Overlay code for SCES_022.85_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.85_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.85_MAIN&category=overlay_code) |
| PAL English v1.1 | [![Main code for SCES_022.85_REV1_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.85_REV1_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.85_REV1_MAIN&category=main_code) | [![Overlay code for SCES_022.85_REV1_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.85_REV1_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.85_REV1_MAIN&category=overlay_code) |
| PAL French v1.0 | [![Main code for SCES_022.86_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.86_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.86_MAIN&category=main_code) | [![Overlay code for SCES_022.86_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.86_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.86_MAIN&category=overlay_code) |
| PAL French v1.1 | [![Main code for SCES_022.86_REV1_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.86_REV1_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.86_REV1_MAIN&category=main_code) | [![Overlay code for SCES_022.86_REV1_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.86_REV1_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.86_REV1_MAIN&category=overlay_code) |
| PAL German | [![Main code for SCES_022.87_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.87_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.87_MAIN&category=main_code) | [![Overlay code for SCES_022.87_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.87_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.87_MAIN&category=overlay_code) |
| PAL Italian v1.0 | [![Main code for SCES_022.88_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.88_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.88_MAIN&category=main_code) | [![Overlay code for SCES_022.88_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.88_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.88_MAIN&category=overlay_code) |
| PAL Italian v1.1 | [![Main code for SCES_022.88_REV1_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.88_REV1_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.88_REV1_MAIN&category=main_code) | [![Overlay code for SCES_022.88_REV1_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.88_REV1_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.88_REV1_MAIN&category=overlay_code) |
| PAL Spanish v1.0 | [![Main code for SCES_022.89_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.89_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.89_MAIN&category=main_code) | [![Overlay code for SCES_022.89_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.89_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.89_MAIN&category=overlay_code) |
| PAL Spanish v1.1 | [![Main code for SCES_022.89_REV1_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.89_REV1_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.89_REV1_MAIN&category=main_code) | [![Overlay code for SCES_022.89_REV1_MAIN](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCES_022.89_REV1_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCES_022.89_REV1_MAIN&category=overlay_code) |

## Verify the results

With Git and Python 3.11 or newer, run these checks from the repository
root to validate the committed US report and its linked totals without
disc images.

```sh
python3 tools/bytematch.py --ci
python3 link/completion.py
```

To rebuild selected functions against their recorded fingerprints, use
a Linux checkout with `cpp` and `binutils-mipsel-linux-gnu` installed.

```sh
python3 tools/check_us_module.py src/main/game.c src/main/gameobj.c
```

For a full comparison, follow the [US verification instructions](docs/US_VERIFICATION.md)
and [link audit](docs/LINKING.md#reproduce-the-audit). Supply your own
disc images and SDK libraries. This repository contains source and
research tools only.

[ByteMatch coverage](docs/BYTEMATCH.md) includes compiler-specific C
matches, hand-written assembly, original SDK routines and
[reviewed mission ranges](docs/MISSION_OVERLAY_SCOPES.md). Unreviewed ranges and
game assets fall outside the matching totals.
