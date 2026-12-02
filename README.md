# Syphon Filter 2 Decomp Project

[![ByteMatch](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project.svg?version=SCUS_944.51_MAIN&label=Main%20core%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project)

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
- Twenty-six SF1 reconstructed C routines have now been compiled for SF2 with the
  pinned PS1 toolchain and checked against SF2 retail bytes: **1,416 exact main
  executable bytes** in twenty-five routines and **52 exact `INIT.OVL` bytes** in one.
  See [the shared-code batch](docs/SHARED_CODE.md).
- Seventy-three SF3 reconstructed C routines were independently compiled at their SF2
  retail addresses and matched both discs exactly, adding **5,120 main-code
  bytes**. See [the SF3 reuse check](docs/SF3_CHECKS.md).
- The 189 SF2 core routines independently reconstructed from its prototype
  map and retail MIPS now add **21,488 exact main-code bytes**. The verified total
  is **28,024 main bytes** plus **52 overlay bytes**.
  See [the SF2 core batch](docs/SF2_CORE.md).

After each matching round, run the [SF1 reuse check](docs/SF1_CHECKS.md) and
[SF3 reuse check](docs/SF3_CHECKS.md) to identify newly shared retail bytes.

See [the initial investigation](docs/INITIAL_FINDINGS.md) for disc-by-disc
results, evidence levels, and next steps.

## ByteMatch tracker

The [ByteMatch project](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project)
tracks `SCUS_944.51_MAIN`, the shared NTSC-U retail main executable. The
full-scope objdiff report covers **1,017,820 code bytes** and counts the
**28,024 bytes** reproduced by authored C (about **2.753%**). Unrecovered code
remains in the denominator. The report now lists **1,962 candidate function
entries** from retail direct-call targets, explicit recovered entries and a few
gap prefixes; that is an estimate, since indirect-only functions and exact
boundaries are still being mapped. See [tracker setup](docs/BYTEMATCH.md)
and [code-scope evidence](docs/RETAIL_CODE_SCOPE.md).

Locally supplied [developer design documents](docs/DEVELOPER_DOCUMENTS.md)
provide additional level, script, and behavior leads; their original files
are not tracked in this repository.

## Repository policy

Only authored C, documentation, tools, and report metadata are tracked. The source archives, disc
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
