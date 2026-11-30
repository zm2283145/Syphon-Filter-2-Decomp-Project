# First SF2-specific core batch

Four January 17 SF2 prototype linker-map names have one aligned exact-byte
interval in the supplied NTSC-U retail main executable. Their MIPS code was
reviewed, and bounded C views were reconstructed for the observed fields.
The authored C was compiled with the pinned PS1 toolchain and compared with
the retail function bytes. Each function matched in full on both retail discs.

| Function | Retail address | Exact bytes | Observed behavior |
| --- | --- | ---: | --- |
| `ObjectHelicopterPartsCheck` | `0x80047CE0` | 36 | Returns true for part IDs 46 or 25 |
| `SniperModeHasCursor` | `0x8004AB40` | 48 | Tests nested mode value for 7 or 1 |
| `NPCUninitSlot` | `0x80086C2C` | 36 | Sets flag bits `0xF00`, clears two slot words |
| `CollisionGobjSetMode` | `0x8008F878` | 32 | Writes one mode byte through nested pointers |

These routines add **152 exact main-code bytes**. With the earlier SF1-derived
batch, the verified SF2 total is **752 main bytes** and **52 `INIT.OVL` bytes**.
The partial C structure names describe observed offsets; they are not claims
about the original declarations or complete layouts. Exact function bytes
validate the PS1 build, not the entire game or a playable executable.

Rebuild against the local retail executable:

```sh
python tools/match_shared.py --manifest config/sf2_functions.json
```

For a ROM-free CI check against tracked retail fingerprints:

```sh
python tools/match_shared.py --verify --manifest config/sf2_functions.json
```

The same script accepts a different retail executable with `--exe`. Only
source, target addresses, sizes, and hashes are tracked; generated objects
and game bytes stay under ignored `local/` and `analysis/`.

The sector-light getter and temporary face-proximity-bit routine were also
investigated from retail MIPS. Initial C drafts did not reproduce their full
bytes and were not promoted into the verified source batch.
