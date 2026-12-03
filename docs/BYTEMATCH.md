# ByteMatch tracker setup

Project: [Syphon Filter 2 Decomp Project](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project).
The project was confirmed in ByteMatch's project list on November 30, 2026.
The version ID remains `SCUS_944.51_MAIN` to retain the existing ByteMatch
history. Its report has `main_code`, aggregate `overlays`, `overlay_code`, and
`overlay_data` categories, plus one category for each supported overlay file:
`overlay_init`, `overlay_menu`, `overlay_movie`, and `overlay_title`.
It also has one partial-scope category for each of 22 distinct mission
`.OVL` files embedded in the retail `.FOG` archives.
The scoped NTSC-U retail files are identical on
Disc 1 and Disc 2.

The staged report covers the [verified retail main-code range](RETAIL_CODE_SCOPE.md)
of **1,017,820 bytes**. Pinned PS1 builds reproduce **29,960 main-code bytes**
from authored C, or about **2.944%**. The remaining code bytes are present as
unrecovered target-only objdiff units. The overlay-code category covers
**157,384 bytes** in `INIT`, `MENU`, `MOVIE`, and `TITLE`; **20,056 bytes** are
exactly rebuilt from C (7,980 `INIT`, 5,412 `MENU`, 1,248 `MOVIE`, 5,416 `TITLE`).
The 22 mission categories add **5,212 reviewed code bytes**, including **40 matched
GARAGE bytes**. The overlay-data category covers **6,108 confirmed initialized bytes**
in `MOVIE.OVL` and `TITLE.OVL`, with **2,032 matched data bytes** from typed C,
plus **88 uncredited mission ID bytes**.
Other overlay data boundaries are still under investigation,
and BSS is excluded. See the [overlay code](OVERLAY_CODE_SCOPE.md) and
[overlay data](OVERLAY_DATA.md) inventories. The 105 exact SF1-to-SF2 prototype spans and 163
SF2-prototype-to-retail candidates are comparison evidence, not matching C.
They do not count toward ByteMatch progress.

The per-file categories use the same objdiff units as the aggregate views;
they do not add their bytes a second time. `INIT.OVL` and `MENU.OVL` currently
have reviewed code scopes only. `MOVIE.OVL` also has 4,160 confirmed data
bytes (84 matched), and `TITLE.OVL` has 1,948 confirmed data bytes (all
matched). Further files or data ranges enter the tracker after their retail
boundaries and fingerprints are established.
See [mission overlay scopes](MISSION_OVERLAY_SCOPES.md) for each partial
interval and the repeated-file accounting.

## Main data and SDK views

The `main_data` category covers all **93,360** initialized bytes of the main executable's
`.rdata`, `.data` and `.sdata` (views `main_data_rdata`, `main_data_data`, `main_data_sdata`),
credited only for objects rebuilt from `src/data/*.c` by `tools/match_main_data.py`; see
[main data](MAIN_DATA.md). The `main_sdk` category is a view of the main-code units that lie in
the Sony PsyQ library ranges of `config/sdk_ranges.json`; see [SDK libraries](SDK_LIBRARIES.md).
Neither changes the main-code denominator.

## Repository wiring

`config/bytematch.json` records the project, version, retail executable hash,
and main-code scope. The overlay scope files pin whole-file and region hashes.
`tools/build_progress.py` recompiles every recovered routine against the local
retail files and builds category-tagged objdiff units. `tools/bytematch.py`
validates report categories, byte totals, unit partitions, source paths, and
staged provenance. On pushes,
`.github/workflows/bytematch.yml` rebuilds the C against tracked retail
fingerprints, validates the staged report, and uploads an artifact named
`SCUS_944.51_MAIN_report` containing only `report.json`.
No game binary, map, compiler download, or upload token is committed.

ByteMatch's [getting-started guide](https://bytematch.dev/docs/getting-started)
specifies the `<VERSION>_report` artifact pattern and successful default-branch
push requirement. The badge in `README.md` uses `matched_code_percent`.
The project page may lack measures until the first report is ingested.

## Updating progress after a new exact match

With the supplied retail executable kept under ignored `analysis/` or `local/`:

```sh
python tools/build_progress.py --target-exe analysis/disc1/extracted/SCUS_944.51
python tools/bytematch.py --ci
```

Commit the regenerated `config/progress/SCUS_944.51_MAIN/report.json` and
`provenance.json` with the new matching C and function manifest. CI verifies
and uploads the report. ByteMatch reads successful default-branch push
artifacts; ingestion may take a few minutes. The function total is a
**candidate-entry estimate** from 1,887 distinct in-range retail `jal`
destinations, plus known exact functions and gap prefixes. It is not a proven
complete retail function inventory; indirect-only functions and precise
boundaries remain to be resolved. Overlay target-only regions are each one
provisional function entry until their actual functions are identified. Code
byte percentages are the reliable progress measures at this stage.

### Fast local rebuilds (opt-in)

Set `SF_MATCH_JOBS=3` to rebuild each manifest with three parallel compiles, and
`SF_MATCH_CACHE=1` to reuse compiled objects from `local/build/compile_cache/` when the
preprocessed source, compiler, assembler flags, linker symbols, address and the matcher
tool bytes are unchanged. Both are forwarded into WSL automatically. Every function is
still linked, extracted and compared with the retail bytes, so results are identical;
CI leaves both unset.

The scope and progress JSON files are pinned to LF by `.gitattributes`.
Provenance hashes their exact bytes; Windows checkout newline conversion must
not change them. This preserves the hash checks rather than normalizing or
loosening verification.

The report's `matched_code` must come from exact linked C bytes against the
retail target. A prototype map name, a raw byte scan, a behavior test, or a
fuzzy objdiff score is insufficient. The tracker will use the full scoped
code-byte denominator, including unrecovered ranges.

For short GP-relative setters, matching encoded offsets across builds
does not identify the same data owner. Establish the mapped owner and
independent caller/consumer or complete neighboring-function context
before assigning a semantic name. Round 71's callback/model correction
is documented in [the core batch](SF2_CORE.md).
