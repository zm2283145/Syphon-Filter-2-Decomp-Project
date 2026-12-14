# Syphon Filter 2 Decomp Project

[![Main code ByteMatch](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCUS_944.51_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=main_code)
[![Overlay code ByteMatch](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCUS_944.51_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=overlay_code)

## US retail decompilation complete — 100% of tracked code and data

Every tracked byte matches the **NTSC-U retail PlayStation release on both US discs**.
The [verified report](config/progress/SCUS_944.51_MAIN/report.json) records
**1,122,220 / 1,122,220 code bytes**, **226,127 / 226,127 data bytes** and
**3,131 / 3,131 tracked functions**.

Completion covers the shared executable, supported overlay and mission ranges,
and tracked level scripts. It does **not** cover every disc asset, unreviewed
regions of mission files, or other releases. This is a source-only project,
not a full disc rebuild.

## ByteMatch tracker

The [ByteMatch project](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project)
tracks both discs under `SCUS_944.51_MAIN`. All figures below are exact byte counts.

| Verified scope | Matched code | Matched data |
| --- | ---: | ---: |
| [Main executable](docs/RETAIL_CODE_SCOPE.md) and [initialized data](docs/MAIN_DATA.md) | 834,720 | 106,598 |
| [Supported overlays](docs/OVERLAY_CODE_SCOPE.md) | 287,500 | 22,197 |
| [Level scripts](docs/LEVEL_SCRIPTS.md) | — | 97,332 |
| **Total** | **1,122,220** | **226,127** |

Overlay coverage includes `INIT`, `MENU`, `MOVIE`, `TITLE`, reviewed ranges
of 22 [mission overlays](docs/MISSION_OVERLAY_SCOPES.md) and separately scoped
BNR modules. The totals count each byte once. MAIN includes **71,540 bytes of
[SDK code](docs/SDK_LIBRARIES.md)**, **36,064 bytes of hand-written assembly**
and **25 forced C matches (97,228 bytes)** that use compiler-specific techniques
to reproduce the retail instructions. A 100% byte match does not mean every
routine is portable C.

The [accounting rules](docs/BYTEMATCH.md) exclude verified alignment rather
than awarding match credit: 36 overlay bytes, 132 MAIN code-section bytes and
six MAIN data-section bytes. BSS and untracked assets are outside the totals.

## Research history

- Disc 1 `SCUS_944.51` and Disc 2 `SCUS_944.92` are byte-identical executables (SHA-256
  `75a360bf7465dfdec85c14f9ba93862aae2531b48d83fd8d82ba8c9fffa13d33`).
  Their four common overlays, `INIT`, `MENU`, `MOVIE`, and `TITLE`, are also
  byte identical. Disc-specific content can be inventoried separately while
  using one core code target.
- The December 21 and January 17 NTSC-U Disc 1 prototypes contain
  `SYPHON.MAP`, a Psy-Q linker map with named core and overlay sections. The
  other inspected images contain no named `.map` or `.sym` file.
- The January 17 map has 1,070 core-code names in common with the SF1 November
  1998 prototype map. One hundred five same-named intervals of at least 16 bytes
  have identical code bytes across those two prototype executables. This is
  evidence of reusable engine code, including movement, display, collision,
  math, and SDK routines. It is not a game-wide similarity percentage.
- Searching the NTSC-U retail executable for January 17 mapped intervals of
  at least 32 bytes yielded 163 unique exact-byte candidates. Forty-eight of
  these also match an SF1 mapped interval byte for byte. These early leads
  alone did not establish retail function names or boundaries.
- An early batch of twenty-six SF1 reconstructed C routines was compiled for SF2 with the
  pinned PS1 toolchain and checked against SF2 retail bytes: **1,416 exact main
  executable bytes** in twenty-five routines and **52 exact `INIT.OVL` bytes** in one.
  See [the shared-code batch](docs/SHARED_CODE.md).
- An early batch of eighty-four SF3 reconstructed C routines was independently compiled at their SF2
  retail addresses and matched both discs exactly, adding **5,504 main-code
  bytes**. See [the SF3 reuse check](docs/SF3_CHECKS.md).
- The [initial investigation](docs/INITIAL_FINDINGS.md), [SF1 reuse check](docs/SF1_CHECKS.md),
  [SF2 core batches](docs/SF2_CORE.md) and [shared-overlay matches](docs/OVERLAY_MATCHES.md)
  document how candidate routines were identified and verified.

See the [latest handoff](docs/HANDOFF_2026-12-10.md) for the final US rounds and the
[earlier AI handoff](docs/HANDOFF_2026-12-02.md) for the extracted FOG modules
and verification commands. The [GitHub Copilot handoff](docs/GITHUB_COPILOT_HANDOFF.md)
records the incoming batch; its qualification addendum distinguishes retained
source from currently credited routines.
The [overlay RAM mapping](docs/OVERLAY_RUNTIME_MAPPING.md) records static
load-address inferences and their remaining verification work.

Locally supplied [developer design documents](docs/DEVELOPER_DOCUMENTS.md)
provide additional level, script, and behavior leads; their original files
are not tracked in this repository.

## Repository policy

Only authored source, documentation, tools, and report metadata are tracked. The source archives, disc
images, extracted game files, linker maps, assets, and generated analysis remain
local and ignored by Git. Nothing from the game discs is needed to clone this
repository.

## Reproducing the local checks

Python 3.11+ and the standard library are sufficient for the inspection commands below.
For the full matching toolchain and private inputs, see [tracker setup](docs/BYTEMATCH.md)
and [SDK requirements](docs/SDK_LIBRARIES.md). Supply your own raw
BIN/CUE images and keep them outside Git or under ignored `local/`.

```sh
python tools/inspect_psx_disc.py "local/images/prototype-disc1.bin" --out analysis/prototype-disc1
python tools/inspect_psx_disc.py "local/images/retail-disc1.bin" --out analysis/retail-disc1

python tools/compare_sf1_maps.py \
  "path/to/SF1/SIPHON.MAP" "path/to/SF1/SCUS_942.40" \
  "analysis/prototype-disc1/extracted/SYPHON.MAP" \
  "analysis/prototype-disc1/extracted/PSRM0135.10" \
  --out analysis/sf1_vs_sf2.json

python tools/scan_retail_intervals.py \
  "analysis/prototype-disc1/extracted/SYPHON.MAP" \
  "analysis/prototype-disc1/extracted/PSRM0135.10" \
  "analysis/retail-disc1/extracted/SCUS_944.51" \
  --out analysis/prototype_vs_retail.json
```

The disc inspector is reused from the [SF1 decomp research project](https://github.com/zm2283145/Syphon-Filter-Decompilation), which is MIT licensed. The
SF1 project is a useful source of function names, draft C, and tests, but any
code or structure transferred here needs separate retail verification.
