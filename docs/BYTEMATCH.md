# ByteMatch tracker setup

Project: [Syphon Filter 2 Decomp Project](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project).
The project was confirmed in ByteMatch's project list on November 30, 2026.
The version is `SCUS_944.51_MAIN`: one tracker for the identical NTSC-U retail
main executables on Disc 1 and Disc 2. Overlays and game data are outside this
version's planned scope.

The project currently has **no progress report**. The retail main-code range
is not established. A focused PS1 build now verifies 600 main-code bytes from
authored C and 52 bytes in `INIT.OVL`, but there is no full-scope objdiff report
with unrecovered main code in the denominator. The 105 exact SF1-to-SF2
prototype spans and 163 SF2-prototype-to-retail candidates are comparison
evidence, not matching C. They must never be entered as matched code in
ByteMatch. The overlay routine is outside the main-code version's scope.

## Repository wiring

`config/bytematch.json` records the project, version, retail executable hash,
and pending code-scope fields. `tools/bytematch.py` validates a genuine objdiff
report, the retail executable, scope hash, source paths, and staged provenance.
On pushes, `.github/workflows/bytematch.yml` checks readiness. It uploads an
artifact named `SCUS_944.51_MAIN_report` containing `report.json` only when a
validated report exists. CI also recompiles the focused shared-code batch
against tracked retail hashes. Until a full-scope report exists, the workflow
succeeds with no ByteMatch artifact.
No game binary, map, compiler download, or upload token is committed.

ByteMatch's [getting-started guide](https://bytematch.dev/docs/getting-started)
specifies the `<VERSION>_report` artifact pattern and successful default-branch
push requirement. The badge in `README.md` uses `matched_code_percent`.
The project page may lack measures until the first report is ingested.

## Enabling the first report

1. Establish and document the retail main-code start and exclusive end from
   retail evidence, then calculate that exact range's SHA-256 from the supplied
   `SCUS_944.51` executable. Set `code_start`, `code_end_exclusive`, and
   `code_sha256` in `config/bytematch.json`.
2. Extend the focused PS1 build to create objdiff target/base objects for the
   complete chosen range. Unrecovered code must remain in the denominator. Set
   `matching_build_ready` to `true` only when that build can produce and verify
   a real objdiff report. Add an independent CI rebuild/verification step at
   that point, before the artifact upload.
3. Generate the local objdiff report, then stage it with the actual retail
   executable (kept outside Git):

   ```sh
   python tools/bytematch.py --stage-report local/build/objdiff/report.json --target-exe analysis/retail-disc1/extracted/SCUS_944.51
   python tools/bytematch.py --ci
   ```

4. Commit the generated `config/progress/SCUS_944.51_MAIN/report.json` and
   `provenance.json` with the source/build configuration. CI verifies the
   metadata and uploads only the report. Check ByteMatch's displayed commit
   and code total after ingestion.

The report's `matched_code` must come from exact linked C bytes against the
retail target. A prototype map name, a raw byte scan, a behavior test, or a
fuzzy objdiff score is insufficient. The tracker will use the full scoped
code-byte denominator, including unrecovered ranges.
