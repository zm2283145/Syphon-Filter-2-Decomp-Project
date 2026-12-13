# Retail overlay C matches

The tracked functions are authored C compiled with the pinned PS1 toolchain.
Each resulting function has the same length and SHA-256 as its retail overlay
file interval on both NTSC-U discs. The January prototype map helps identify
names, but prototype bytes alone earn no ByteMatch credit.

| Retail overlay | Exact C bytes | Examples |
| --- | ---: | --- |
| `INIT.OVL` | 42,228 | `HELICOPTERObjInit`, `ROTATINGObjInit`, `AnimateLoadingScreen`, `iObjectBeamAttachFlashlightVehicle` |
| `MENU.OVL` | 23,988 | `iMenuStart`, `iCreateMultiString`, provisional `MenuFunction_*` routines |
| `MOVIE.OVL` | 740 | `MovieClose`, `movieResetStreaming`, `movieStartStreaming`, `MoviePlayNextFrame`, `MovieResync` |
| `TITLE.OVL` | 28,708 | `iChangeMpPlayer`, `iInitializeCheckCD`, `AnimateMemCardScreen`, `iQuery` |
| **Total** | **95,664** | |

The 22 mission overlay categories currently contain only reviewed target code
intervals. Their combined 5,172 code bytes have no source-built match yet;
they are documented in [mission overlay scopes](MISSION_OVERLAY_SCOPES.md).

The complete, current function list with file offsets, sizes, hashes, and
sources is `credited_exact_c` in `config/overlay_code_scope.json`. The linked
build definitions are in `config/shared_functions.json` and
`config/overlay_functions.json`. This summary does not stand in for those
machine-checked inventories.

The authoritative retail location is the overlay filename and file offset.
`address` in `config/overlay_functions.json` is a link anchor used to encode
direct jumps and absolute references for the byte comparison. Some entries use
the [statically inferred retail load bases](OVERLAY_RUNTIME_MAPPING.md); others
use a copy-view or prototype anchor when the emitted bytes are independent of
that choice. A loader trace has not yet verified the runtime lifecycle. The manifest pins each full
overlay SHA-256 and each function's byte SHA-256, plus independently decoded
external references. Those external addresses are minimum symbol bindings,
not assertions about their original storage types or owners.

`config/overlay_code_scope.json` partitions the overlay code into exact-C
functions and target-only gaps for ByteMatch. The latter remain unmatched.
The prototype map's MENU names sometimes point inside functions, so neutral
names identify routines whose original names remain unsettled. Retail
disassembly and callers establish their entries and matched boundaries.

To verify the C and both disc targets locally:

```powershell
python tools/match_shared.py --manifest config/overlay_functions.json --exe analysis/disc1/extracted/SCUS_944.51
python tools/match_shared.py --manifest config/overlay_functions.json --exe analysis/disc3/extracted/SCUS_944.92
python tools/overlay_code_scope.py --verify
```

CI uses `--verify` and the tracked target hashes because retail game files
stay outside Git.

`iSetupNamer` resets the retail word at `0x80156BE4`. The January map and
other retail TITLE references identify that word as `mCurItem`; the adjacent
`mTitleModeStackDepth` is at `0x80156BE0`. The linked source now uses the
correct symbol while retaining the exact retail bytes.
