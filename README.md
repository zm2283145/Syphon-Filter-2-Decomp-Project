# Syphon Filter 2 Decomp Project

We're rebuilding the original PlayStation game as readable source code.
**US retail decompilation is complete for the tracked scope:** 100% of the
code and data we track matches both US discs, including all 3,131 tracked functions.

The joint link rebuilds [26 complete US overlay files](docs/LINKING.md#complete-overlay-files).
All 51 disc placements match byte for byte. All
[38 BNR modules](docs/LINKING.md#complete-bnr-files) rebuild across 219 placements.
Of these, 37 use final links alone. The inherited scenery module combines
linked sections with four individually matched functions.
All [43 US level archives](docs/LEVEL_SCRIPTS.md#complete-level-archives) also
match with the assembled scripts, rebuilt modules and original assets.
The [private executable pack](docs/LINKING.md#us-executable-pack) matches both
US executables byte for byte. It uses the linked MAIN sections, rebuilt
overlays and original game assets. A [local emulator check](docs/LINKING.md#us-boot-check)
reached live play in Colorado from both starting discs. The Disc 2 run
required a swap to Disc 1. Separate [TRAIN tests](docs/LINKING.md#train-scenery-in-memory)
used controlled level selection. Hardware and a full campaign remain untested.

## Source layout

Start with [game.c](src/main/game.c) for startup and the main loop,
[gameobj.c](src/main/gameobj.c) for game objects, or
[joystick.c](src/main/joystick.c) for controller input.
The [source guide](docs/SOURCE_LAYOUT.md) covers the engine, overlays,
missions and packed modules, including how to rebuild a single source file.

## US linking

**All 3,127 functions outside the four legacy scenery routines link, as does all native data.**
The full retail report keeps those four routines in its total. Both train
levels load their bytes, but the observed scenery updates ran in MAIN.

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

## Code matching by release

Click a badge for the full report. Overlays are modules the game loads as needed.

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

The US result includes C (including forced matches), hand-written assembly,
original SDK routines and the reviewed parts of mission files. It doesn't
cover every asset or unreviewed region, and it isn't a full disc rebuild.
Regional badges show the latest published results for each release.

## Learn more

- [US results and how to verify them](docs/US_VERIFICATION.md) · [Regional releases](docs/REGIONAL_VERSIONS.md)
- [What ByteMatch counts](docs/BYTEMATCH.md) · [Mission coverage](docs/MISSION_OVERLAY_SCOPES.md)

This repository contains source and research tools, not the game or SDK.
You'll need your own copies for a full comparison.
