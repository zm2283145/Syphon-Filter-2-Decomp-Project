# ByteMatch tracker setup

Project: [Syphon Filter 2 Decomp Project](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project).
The project was confirmed in ByteMatch's project list on November 30, 2026.
The version is `SCUS_944.51_MAIN`: one tracker for the identical NTSC-U retail
main executables on Disc 1 and Disc 2. Overlays and game data are outside this
version's planned scope.

The staged report covers the [verified retail main-code range](RETAIL_CODE_SCOPE.md)
of **1,017,820 bytes**. Pinned PS1 builds reproduce **28,144 main-code bytes**
from authored C, or about **2.765%**. The remaining code bytes are present as
unrecovered target-only objdiff units. Another 52 matched bytes in `INIT.OVL`
are outside this version. The 105 exact SF1-to-SF2 prototype spans and 163
SF2-prototype-to-retail candidates are comparison evidence, not matching C.
They do not count toward ByteMatch progress.

## Repository wiring

`config/bytematch.json` records the project, version, retail executable hash,
and exact code scope. `tools/build_progress.py` recompiles every recovered
main-code routine against the local retail executable and builds full-scope
objdiff units. `tools/bytematch.py` validates the report, byte totals, unit
partition, source paths, and staged provenance. On pushes,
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
boundaries remain to be resolved. The code-byte percentage is the reliable
progress measure at this stage.

The report's `matched_code` must come from exact linked C bytes against the
retail target. A prototype map name, a raw byte scan, a behavior test, or a
fuzzy objdiff score is insufficient. The tracker will use the full scoped
code-byte denominator, including unrecovered ranges.

For short GP-relative setters, matching encoded offsets across builds
does not identify the same data owner. Establish the mapped owner and
independent caller/consumer or complete neighboring-function context
before assigning a semantic name. Round 71's callback/model correction
is documented in [the core batch](SF2_CORE.md).
