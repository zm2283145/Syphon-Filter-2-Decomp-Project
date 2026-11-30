# SF1 reuse checks

Run the cross-project check after each SF2 matching round:

```sh
python tools/check_sf1_reuse.py --sf1-root path/to/Syphon-Filter-Decompilation \
  --out analysis/sf1_check.json
```

The script validates SF1's retail executable and exact-build fingerprints,
then searches the SF2 retail payload for one aligned occurrence of each
function's bytes. It marks matches already imported into SF2. Its local JSON
contains metadata and hashes only. A new hit remains a candidate until the
SF1 source and SF2 retail function are checked and compiled here.

| Check | SF1 commit | Exact SF1 functions scanned | Unique SF2 hits | New hits | Source ledger status |
| --- | --- | ---: | ---: | ---: | --- |
| After first SF2-specific batch, Nov. 30, 2026 | `179a45a` | 153 | 9 | 0 | Current SF1 working tree changed since the build ledger |
| After second SF2-specific batch, Nov. 30, 2026 | `179a45a` | 153 | 9 | 0 | Current SF1 working tree changed since the build ledger |

The nine existing hits were independently rebuilt against SF2 retail in the
[shared-code batch](SHARED_CODE.md). Changes elsewhere in SF1 make its global
source digest stale, so future new hits need direct source review and an SF2
build before import.
