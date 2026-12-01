# SF3 reuse checks

Run this after each SF2 matching round, alongside the SF1 check:

```sh
python tools/check_sf3_reuse.py --sf3-root path/to/SF3 \
  --out analysis/sf3_check.json
```

The script validates the SF3 retail executable and each named target's byte
fingerprint, then searches the SF2 retail main-code range for one aligned exact
occurrence. Its optional JSON output remains local and contains metadata and
hashes only. A new hit is a candidate until its source is reviewed and
independently compiled against SF2 retail at the SF2 address.

On November 30, 2026, SF3 commit `e44a94c` plus its active worktree had 55
named retail candidates. The check found 52 unique SF2 main-code matches and
no remaining new matches after importing eleven SF3-derived C functions. This
counts byte-identical spans, including functions already reconstructed in SF2;
it does not imply that all 52 have been independently compiled here from SF3
source.

See the [shared-code batch](SHARED_CODE.md) for the eleven independently
verified SF2 functions. SF3 is a read-only comparison input; all imports and
tracker changes are made in this SF2 repository.
