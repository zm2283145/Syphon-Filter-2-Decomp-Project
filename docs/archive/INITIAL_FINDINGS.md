# Initial disc and symbol investigation

> Historical notes. Paths and coverage reflect the work at the time. See the
> [source guide](../SOURCE_LAYOUT.md) for current modules and the
> [project overview](../../README.md) for verified results.

This investigation used the archives supplied locally on November 30, 2026.
Archive dates and prototype labels identify the supplied files; they are not
independent proof of compilation dates. The target is NTSC-U retail Disc 1 and
Disc 2. All numerical comparisons below refer to these particular images.

## Disc inventory

| Supplied image | Disc | Files | Main executable | Linker map |
| --- | --- | ---: | --- | --- |
| NTSC-U retail | 1 | 70 | `SCUS_944.51` | none found |
| NTSC-U retail | 2 | 26 | `SCUS_944.92` | none found |
| December 21, 1999 NTSC-U prototype | 1 | 72 | `PSRM0135.10` | `SYPHON.MAP` (452,949 bytes) |
| December 23, 1999 NTSC-U prototype | 2 | 26 | `PSRM0171.00` | none found |
| January 17, 2000 NTSC-U prototype | 1 | 71 | `PSRM0135.10` | `SYPHON.MAP` (458,165 bytes) |
| January 17, 2000 NTSC-U prototype | 2 | 26 | `PSRM0171.00` | none found |
| February 2, 2000 NTSC-U prototype | 2 | 26 | `SCUS_944.92` | none found |
| February 21, 2000 PAL-F prototype | 1 | 71 | `SCES_022.86` | none found |
| February 21, 2000 PAL-F prototype | 2 | 26 | `SCES_122.86` | none found |
| January 11 beta Disc 2 ZIP | 2 | 26 | `PSRM0171.00` | none found |

The January 11 beta ZIP's raw BIN image has the same SHA-256 as the supplied
December 23 Disc 2 prototype BIN:
`33b7deb8ec4227c6bb2c7340adf69553199f66745cbea187718279d424275556`.
They are one distinct disc image for this investigation, despite different
archive labels. The separately supplied January 17 archive with `(1)` in its
filename was not needed to inspect the ten images above.

No named `.sym`, `.elf`, source, object, or library files were found in the
ISO file trees. The whole-image signature scan also found no ELF, Psy-Q LNK,
MND, `.mdebug`, or `.debug_info` marker. This is a heuristic scan, not proof
that no compressed or undocumented debug data exists.

## Multi-disc code layout

The retail discs contain byte-identical main executables under different disc
filenames. `SCUS_944.51` and `SCUS_944.92` both hash to
`75a360bf7465dfdec85c14f9ba93862aae2531b48d83fd8d82ba8c9fffa13d33`.
Of eight paths common to the two retail ISO file trees, seven are byte
identical. `SYSTEM.CNF` differs because it names the disc-specific boot file.
The identical paths include `BIN/INIT.OVL`, `BIN/MENU.OVL`, `BIN/MOVIE.OVL`,
`BIN/TITLE.OVL`, `MPLAYER/MPTITLE.HOG`, `TITLE.HOG`, and `XLOAD.HOG`.

The January 17 prototype pair likewise shares one main executable by hash;
the February 21 PAL-F prototype pair does as well. These observations support
one core-code decomp target with separate disc manifests and disc-specific
assets. The remaining overlay and asset sets still need a detailed inventory.

## Map value and SF1 reuse

The December 21 and January 17 `SYPHON.MAP` files describe core `.text`,
data/BSS, and overlay groups. They give addresses and symbol names, not
original C source, local variable names, or complete structure definitions.
The January 17 map is the newer NTSC-U map and is the primary starting point.

The January 17 SF2 map contains 2,278 uniquely addressed non-underscore
names in the main `.text` range. The SF1 November 11, 1998 prototype map has
1,884 under the same filtering rule. They share 1,070 names. Equal-length
intervals ending at the next named address gave 105 same-named exact byte
matches of at least 16 bytes, totaling 8,164 bytes. Examples include
`MovementBasicInfoUpdate`, `EGSDisplaySetupGTE_SP`, `EGSMathFIXDiv`, and
`CobjAddCollisionBoxGobj`. Some matches are SDK routines, so these counts
must not be read as an engine or whole-game similarity percentage.

The January 17 mapped core intervals were also searched in the NTSC-U retail
main executable. There are 163 unique, four-byte-aligned exact-byte hits of
at least 32 bytes, totaling 28,332 source bytes before overlap adjustment.
These hits have no proven retail function boundaries yet. Forty-eight names,
covering 6,528 bytes, are exact through the SF1 prototype, SF2 January 17
prototype, and retail scan. Good early review candidates include the movement,
display, and fixed-point math functions above. Caller/callee and overlay
ownership checks are needed before attaching those names to retail addresses.

The SF1 decomp's existing port contains references to several of these same
functions, so it can provide signatures, draft implementations, data-layout
hypotheses, and test ideas. It should be used as a comparison source; SF2
retail behavior and byte matches remain the acceptance criteria.

Retail overlay strings include paths such as `bin/init.c`, `bin/menu.c`,
`bin/movie.c`, and `bin/title.c`. These are original-path clues, not recovered
source files. Candidate debug-menu strings and prototype gameplay notes do
not affect the retail decomp scope.

## Next work

1. Parse and validate each January 17 map section against the corresponding
   prototype executable or overlay, accounting for overlapping overlay RAM.
2. Extend the [established retail main-code range](../RETAIL_CODE_SCOPE.md) with
   verified C matches. Establish overlay code ranges separately. Promote exact
   hits only after checking instructions, boundaries, and call relationships.
3. Build separate retail disc manifests, then compare their unique overlays
   and assets to identify shared code and disc-specific loading behavior.
4. Extend the [first shared-code batch](../research/SHARED_CODE.md) with independently
   verified retail routines and their partial data layouts.

Generated inventories, hashes, candidates, and extracted files are local under
ignored `analysis/`. Only the authored findings and tools are committed.
