# First retail overlay C matches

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
| `MOVIE.OVL` | `MovieSetStreamBufferNumSectors` | `0xD00` | 16 |
| `MOVIE.OVL` | `DecDCTBufSize` | `0x1424` | 12 |
| `TITLE.OVL` | `iStartFirstLevel` | `0x4540` | 44 |
| `TITLE.OVL` | `iExecuteLevel` | `0x4CD0` | 64 |
| `TITLE.OVL` | `iInitializeSave` | `0x6434` | 44 |
| `TITLE.OVL` | `iSetupMpPlayer` | `0x9FD4` | 64 |
| **Total** | | | **412** |

The authoritative retail location is the overlay filename and file offset.
`address` in `config/overlay_functions.json` is a nominal link anchor used to
encode direct jumps and absolute references for the byte comparison. It is
**not** a verified runtime overlay load address. The manifest pins each full
overlay SHA-256 and each function's byte SHA-256, plus independently decoded
external references. Those external addresses are minimum symbol bindings,
not assertions about their original storage types or owners.

`config/overlay_code_scope.json` partitions the overlay code into exact-C
functions and target-only gaps for ByteMatch. The latter remain unmatched.
The `MENU.OVL` code scope is tracked but has no exact C yet. The prototype
map's MENU names sometimes point inside functions, so retail disassembly and
callers must establish entries before a name or match is credited.

To verify the C and both disc targets locally:

```powershell
python tools/match_shared.py --manifest config/overlay_functions.json --exe analysis/disc1/extracted/SCUS_944.51
python tools/match_shared.py --manifest config/overlay_functions.json --exe analysis/disc3/extracted/SCUS_944.92
python tools/overlay_code_scope.py --verify
```

CI uses `--verify` and the tracked target hashes because retail game files
stay outside Git.
