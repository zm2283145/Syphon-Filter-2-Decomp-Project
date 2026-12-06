# Syphon Filter 2 Decomp Project

[![Main code ByteMatch](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCUS_944.51_MAIN&category=main_code&label=Main%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=main_code)
[![Overlay code ByteMatch](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCUS_944.51_MAIN&category=overlay_code&label=Overlay%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN&category=overlay_code)

An early, source-only research project for decompiling the **NTSC-U retail**
Syphon Filter 2 PlayStation release. The two retail discs are separate input and
asset sets for one shared main executable. Prototype builds supply linker maps
and comparison evidence; the retail game remains the target.

## Initial findings

- Both supplied retail discs contain the same `SCUS_944.51` executable (SHA-256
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
  these also match an SF1 mapped interval byte for byte. These are research
  leads requiring code-boundary and caller validation before naming retail
  functions.
- An early batch of twenty-six SF1 reconstructed C routines was compiled for SF2 with the
  pinned PS1 toolchain and checked against SF2 retail bytes: **1,416 exact main
  executable bytes** in twenty-five routines and **52 exact `INIT.OVL` bytes** in one.
  See [the shared-code batch](docs/SHARED_CODE.md).
- An early batch of eighty-four SF3 reconstructed C routines was independently compiled at their SF2
  retail addresses and matched both discs exactly, adding **5,504 main-code
  bytes**. See [the SF3 reuse check](docs/SF3_CHECKS.md).
- Verified retail matches now total **500,908 main executable bytes** and
  **108,944 overlay code bytes**, including the separately identified SDK-library
  and hand-written-assembly views. The December 4 integration adds **3,092
  authored C bytes and 2,600 authored assembly bytes**, not new data credit.
  A subsequent independently reconstructed sound-loop stop adds **208 C bytes**;
  two independently reconstructed sector-depth GTE leaves add **604 assembly bytes**;
  eight SF3 hand-written-assembly routines, assembled exactly at their SF2
  addresses, add **2,196 assembly bytes**, and three SF1 ones add **1,748**;
  eight relocation-masked SF3 C functions, rebuilt exactly at SF2 addresses, add
  **3,680 C bytes**; a ninth adds **592**, and three original C routines
  named from the January `SYPHON.MAP` add **1,320**; three SF3 `TITLE2` overlay routines,
  rebuilt exactly at their SF2 `TITLE.OVL` offsets, add **1,332 overlay C bytes**; five more
  independently reconstructed `TITLE.OVL` routines add **1,092**. The first bulk-sweep
  round adds **3,752 main C bytes** and **96 overlay C bytes**. Six `MOVIE.OVL`
  routines (**260 bytes**) that are PsyQ `LIBPRESS` library code are no longer
  credited as authored C. The second round adds **2,796 main C bytes** and
  **1,916 overlay C bytes**; the third adds **3,416 main C bytes** and
  **2,476 overlay C bytes**; the fourth adds **3,980 main C bytes** and
  **872 overlay C bytes**; the fifth adds **4,648 main C bytes**; the sixth adds **3,664 main C
  bytes** and **1,532 overlay C bytes**; the seventh adds **3,312 main C bytes** and
  **316 overlay C bytes**; the eighth adds **4,236 overlay C bytes**; the
  ninth adds **792 main C bytes** and **3,080 overlay C bytes**; the tenth adds
  **7,400 main C bytes** and **1,496 overlay C bytes**; the eleventh adds
  **6,800 main C bytes** and **1,388 overlay C bytes**; the twelfth adds
  **4,496 main C bytes** and **1,388 overlay C bytes**.
  See [the SF2 core batch](docs/SF2_CORE.md), [the shared-overlay matches](docs/OVERLAY_MATCHES.md)
  and [the mission match](docs/MISSION_OVERLAY_SCOPES.md).

After each matching round, run the [SF1 reuse check](docs/SF1_CHECKS.md) and
[SF3 reuse check](docs/SF3_CHECKS.md) to identify newly shared retail bytes.

See [the initial investigation](docs/INITIAL_FINDINGS.md) for disc-by-disc
results, evidence levels, and next steps.

## ByteMatch tracker

The [ByteMatch project](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project)
tracks `SCUS_944.51_MAIN` with aggregate main, overlay code, and overlay data
categories, four shared-overlay file categories, 22 partial mission-overlay
file categories, and separately scoped BNR modules. After the pinned non-code
exclusions, the main category covers **835,280 bytes**, with **500,908 matched**
(about **59.969%**). Its assembly view contains **34,620 matched bytes**;
category views are not additional byte credit. Overlay code covers **266,888
reviewed bytes**, with **108,944 matched**. The 22 mission categories account for
**15,128 reviewed code bytes**, with **8,600 matched** and **88 uncredited ID
bytes**. These remain partial module scopes, not whole missions or whole-game
completion.
Unrecovered bytes remain in each denominator; unresolved data and BSS are
excluded. Main-code function entries are an estimate from
direct-call targets and exact matches. See [tracker setup](docs/BYTEMATCH.md),
[main-code evidence](docs/RETAIL_CODE_SCOPE.md), and [overlay boundaries](docs/OVERLAY_CODE_SCOPE.md).
See [mission scopes](docs/MISSION_OVERLAY_SCOPES.md) and the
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

Python 3.11+ and the standard library are sufficient. Supply your own raw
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
