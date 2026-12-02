# Mission overlay ByteMatch scopes

SF2 retail stores mission-specific `.OVL` files inside `.FOG` archives.
The tracker has one category per distinct overlay, with one reviewed complete native
MIPS routine and its four-byte mission ID as target-only units. These are **partial**
scopes: no source matches are credited, and all unreviewed code/data, zero-filled
header bytes, and `0xCD` sector slack are excluded. The 20 arena archives share
`ARENA1.OVL`; three FOG archives share `GULAG.OVL`. Each is counted once.

| Overlay category | Canonical retail FOG | Code interval | Code bytes | ID bytes | Instances |
| --- | --- | --- | ---: | ---: | ---: |
| `overlay_airbase` | `FOG/AIRBASE.FOG` | `[0x28, 0xA8)` | 128 | 4 | 1 |
| `overlay_airbasex` | `FOG/AIRBASEX.FOG` | `[0x48, 0x2D4)` | 652 | 4 | 1 |
| `overlay_arena1` | `FOG/ARENA01.FOG` | `[0x90, 0xCC)` | 60 | 4 | 20 |
| `overlay_bridge` | `FOG/BRIDGE.FOG` | `[0x28, 0x98)` | 112 | 4 | 1 |
| `overlay_chinboss` | `FOG/CHINBOSS.FOG` | `[0x28, 0xA4)` | 124 | 4 | 1 |
| `overlay_colo` | `FOG/COLO.FOG` | `[0x38, 0x174)` | 316 | 4 | 1 |
| `overlay_darkmuse` | `FOG/DARKMUSE.FOG` | `[0x28, 0x30)` | 8 | 4 | 1 |
| `overlay_disco` | `FOG/DISCO.FOG` | `[0x58, 0xCC)` | 116 | 4 | 1 |
| `overlay_garage` | `FOG/GARAGE.FOG` | `[0x40, 0x58C)` | 1356 | 4 | 1 |
| `overlay_gulag` | `FOG/MOVIE1.FOG` | `[0x28, 0x30)` | 8 | 4 | 3 |
| `overlay_gulag2` | `FOG/GULAG2.FOG` | `[0x28, 0x30)` | 8 | 4 | 1 |
| `overlay_hway` | `FOG/HWAY.FOG` | `[0x30, 0x250)` | 544 | 4 | 1 |
| `overlay_labs1` | `FOG/LABS1.FOG` | `[0x28, 0x1FC)` | 468 | 4 | 1 |
| `overlay_labs2` | `FOG/LABS2.FOG` | `[0x28, 0x30)` | 8 | 4 | 1 |
| `overlay_moscow` | `FOG/MOSCOW.FOG` | `[0x28, 0xA4)` | 124 | 4 | 1 |
| `overlay_moscow2` | `FOG/MOSCOW2.FOG` | `[0x28, 0x50)` | 40 | 4 | 1 |
| `overlay_moscow3` | `FOG/MOSCOW3.FOG` | `[0x28, 0x118)` | 240 | 4 | 1 |
| `overlay_slums` | `FOG/SLUMS.FOG` | `[0x28, 0x30)` | 8 | 4 | 1 |
| `overlay_slums2` | `FOG/SLUMS2.FOG` | `[0x28, 0x1AC)` | 388 | 4 | 1 |
| `overlay_train` | `FOG/TRAIN.FOG` | `[0x58, 0x15C)` | 260 | 4 | 1 |
| `overlay_train2` | `FOG/TRAIN2.FOG` | `[0x38, 0x7C)` | 68 | 4 | 1 |
| `overlay_wreck` | `FOG/WRECK.FOG` | `[0x28, 0xB0)` | 136 | 4 | 1 |

**Total:** 5,172 reviewed code bytes and 88 ID bytes across 22 categories; zero matched bytes.

The full file and interval SHA-256 hashes, sector positions, and all repeated
instances are pinned in [`config/mission_overlay_scope.json`](../config/mission_overlay_scope.json).
Run `python tools/extract_mission_overlays.py` from the SF2 repository root to
extract and verify every embedded instance from the supplied Disc 1 and Disc 2
ZIP images. `tools/build_progress.py` runs this check before generating the
ByteMatch report. No retail binary is committed.

Both tools accept paired `--disc1-archive` and `--disc2-archive` paths when
the supplied images are not beside the checkout. Without these options, the
existing parent-directory lookup is unchanged. Explicit paths still run the
same sector, directory, complete-file and scope checks; already extracted
files or a transfer receipt do not replace archive verification.

The 40-byte mission header begins with a nonzero identity word. Each reviewed
code interval fully disassembles as MIPS and ends with `jr $ra` and its delay
slot; its branch targets remain inside the selected routine. Wider code/data
boundaries need separate review before their bytes enter the denominator.
