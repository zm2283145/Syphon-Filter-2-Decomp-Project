# Retail overlay C matches

The functions below are authored C compiled with the pinned PS1 toolchain.
Each resulting function has the same length and SHA-256 as its retail overlay
file interval on both NTSC-U discs. The January prototype map helps identify
names, but prototype bytes alone earn no ByteMatch credit.

| Retail overlay | Function | File offset | Exact bytes |
| --- | --- | ---: | ---: |
| `INIT.OVL` | `EGSFrameLinkParent` | `0xDE7C` | 52 |
| `INIT.OVL` | `NIGHTVISIONObjInit` | `0x8530` | 28 |
| `INIT.OVL` | `NIGHTVISIONSTRINGSObjInit` | `0x854C` | 16 |
| `INIT.OVL` | `FaceListGobjInit` | `0xDC14` | 48 |
| `INIT.OVL` | `SniperGobjInit` | `0xDC44` | 24 |
| `INIT.OVL` | `AckVram` | `0x9C9C` | 20 |
| `MENU.OVL` | `MenuFunction_00458` | `0x458` | 72 |
| `MENU.OVL` | `MenuFunction_00EEC` | `0xEEC` | 64 |
| `MENU.OVL` | `MenuFunction_01BCC` | `0x1BCC` | 40 |
| `MENU.OVL` | `MenuFunction_01D20` | `0x1D20` | 52 |
| `MENU.OVL` | `MenuFunction_03A6C` | `0x3A6C` | 72 |
| `MENU.OVL` | `MenuSetPendingStateIfActive` | `0x4FE0` | 36 |
| `MENU.OVL` | `MenuFunction_06F4C` | `0x6F4C` | 44 |
| `MOVIE.OVL` | `MovieSetStreamBufferNumSectors` | `0xD00` | 16 |
| `MOVIE.OVL` | `DecDCTBufSize` | `0x1424` | 12 |
| `TITLE.OVL` | `iStartFirstLevel` | `0x4540` | 44 |
| `TITLE.OVL` | `iExecuteLevel` | `0x4CD0` | 64 |
| `TITLE.OVL` | `iInitializeSave` | `0x6434` | 44 |
| `TITLE.OVL` | `iSetupMpPlayer` | `0x9FD4` | 64 |
| `TITLE.OVL` | `iCardWaitForCompletion` | `0x3538` | 72 |
| **Total** | | | **884** |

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
