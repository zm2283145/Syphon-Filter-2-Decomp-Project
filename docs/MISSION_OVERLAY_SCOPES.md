# Mission overlay ByteMatch scopes

SF2 retail stores mission-specific `.OVL` files inside `.FOG` archives.
The tracker has one category per distinct overlay, with reviewed complete native
MIPS routines and its four-byte mission ID. These are **partial** scopes:
source matches cover only the listed reviewed code intervals; unreviewed code/data,
zero-filled header bytes, and `0xCD` sector slack are excluded. The 20 arena archives share
`ARENA1.OVL`; three FOG archives share `GULAG.OVL`. Each is counted once.

| Overlay category | Canonical retail FOG | Reviewed code interval | Reviewed code bytes | Matched code bytes | ID bytes | Instances |
| --- | --- | --- | ---: | ---: | ---: | ---: |
| `overlay_airbase` | `FOG/AIRBASE.FOG` | `[0x28, 0xD0)` | 168 | 168 | 4 | 1 |
| `overlay_airbasex` | `FOG/AIRBASEX.FOG` | `[0x48, 0x2E8)` | 672 | 672 | 4 | 1 |
| `overlay_arena1` | `FOG/ARENA01.FOG` | `[0x90, 0xCC)` | 60 | 60 | 4 | 20 |
| `overlay_bridge` | `FOG/BRIDGE.FOG` | `[0x28, 0xC0)` | 152 | 152 | 4 | 1 |
| `overlay_chinboss` | `FOG/CHINBOSS.FOG` | `[0x28, 0xBC)` | 148 | 148 | 4 | 1 |
| `overlay_colo` | `FOG/COLO.FOG` | `[0x38, 0x304)` | 716 | 716 | 4 | 1 |
| `overlay_darkmuse` | `FOG/DARKMUSE.FOG` | `[0x28, 0x30)` | 8 | 8 | 4 | 1 |
| `overlay_disco` | `FOG/DISCO.FOG` | `[0x58, 0x68C)` | 1588 | 1588 | 4 | 1 |
| `overlay_garage` | `FOG/GARAGE.FOG` | `[0x40, 0xFB0)` | 3952 | 3952 | 4 | 1 |
| `overlay_gulag` | `FOG/MOVIE1.FOG` | `[0x28, 0x30)` | 8 | 8 | 4 | 3 |
| `overlay_gulag2` | `FOG/GULAG2.FOG` | `[0x28, 0x30)` | 8 | 8 | 4 | 1 |
| `overlay_hway` | `FOG/HWAY.FOG` | `[0x30, 0x678)` | 1608 | 1608 | 4 | 1 |
| `overlay_labs1` | `FOG/LABS1.FOG` | `[0x28, 0x258)` | 560 | 92 | 4 | 1 |
| `overlay_labs2` | `FOG/LABS2.FOG` | `[0x28, 0x30)` | 8 | 8 | 4 | 1 |
| `overlay_moscow` | `FOG/MOSCOW.FOG` | `[0x28, 0xCC)` | 164 | 164 | 4 | 1 |
| `overlay_moscow2` | `FOG/MOSCOW2.FOG` | `[0x28, 0x50)` | 40 | 40 | 4 | 1 |
| `overlay_moscow3` | `FOG/MOSCOW3.FOG` | `[0x28, 0x72C)` | 1796 | 304 | 4 | 1 |
| `overlay_slums` | `FOG/SLUMS.FOG` | `[0x28, 0x30)` | 8 | 8 | 4 | 1 |
| `overlay_slums2` | `FOG/SLUMS2.FOG` | `[0x28, 0x4F8)` | 1232 | 1232 | 4 | 1 |
| `overlay_train` | `FOG/TRAIN.FOG` | `[0x58, 0x528)` | 1232 | 1232 | 4 | 1 |
| `overlay_train2` | `FOG/TRAIN2.FOG` | `[0x38, 0x2B4)` | 636 | 636 | 4 | 1 |
| `overlay_wreck` | `FOG/WRECK.FOG` | `[0x28, 0x194)` | 364 | 364 | 4 | 1 |

**Total:** 15,128 reviewed code bytes, 13,168 source-matched code bytes,
and 88 unmatched mission ID bytes across 22 categories. The intervals remain
partial where native code or data boundaries have not been reviewed.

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

## Module-separated C matching

`config/mission_overlay_functions.json` is the C ledger for these modules.
The first source match was independently authored `SF2Mission_GarageSetFlagIfZero`,
the complete 40-byte routine at GARAGE `[0x58C, 0x5B4)`. It extended that module's
reviewed code scope by exactly 40 bytes. Subsequent authored C now covers all
3,952 reviewed GARAGE code bytes, including the preceding 1,356-byte routine.
Uncredited intervals in other missions and every mission ID remain target-only.

A future row uses `scope: "mission_overlay"`, the canonical `MISSION/<ID>.OVL`
`target_file`, complete `target_file_sha256`, file offset, size, target hash,
source path, link address and explicit `address_role`. These are separate module
identities even when their link addresses overlap. The address is only a linker
copy view unless independently supported by static runtime evidence; this
interface does not establish a load lifecycle, original ABI or callback dispatch.
Rows must fit the corresponding reviewed code interval and must not overlap
within a module. Repeated archive placements do not create additional units.

Run `python tools/match_shared.py --manifest config/mission_overlay_functions.json`
against actual local inputs, or append `--verify` for a fingerprint-only rebuild
without game inputs. The latter is not original-input certification. The ordinary
pinned compiler, exact linked entry, external-symbol alignment, full function
bytes and target hash checks remain unchanged. Actual-input matching additionally
checks the complete module size/hash at its canonical extracted input path.
`build_progress.py` still verifies both archives and all placements before matching
and report generation. Only an exact source-built unit gets report credit; gaps
and mission IDs remain target-only. Missions are never passed off as TITLE.

## GARAGE zero-gated flag setter

The complete 6,144-byte module hash is
`33b590737b908911fdd3adea7620a90fa1696dccb02d54265f0a749c15f3da62`;
the complete routine hash is
`1b8a6c89198550ef45ac785f883ff624162c214b4b9343d4ad581ea500b4d34b`.
The independently qualified actual INIT load destination gives the copy view
`0x8014B950 + 0x58C = 0x8014BEDC`. In the same module, instructions at
`0x730/0x734` form this exact entry in A2 before the genuine call at `0x744`
to `0x80077658`. GARAGE's level-indexed entry is instead file `0xF64`; the
address reference does not establish an original registration/callback ABI or
runtime invocation of this helper.

The routine reads an address word at input offset 28, then its pointee's
unsigned byte 18. Only zero stores byte one to `0x8014C948`, module offset
`0xFF8`. Minimum views are 32 bytes/natural alignment four for the input,
19 bytes/natural alignment one for the pointee, and one destination byte.
These are not original type, layout, capacity, ownership, return-ABI, lifetime
or null-safety claims. The tail, its separate zeroing reference, native caller
and data receive no additional credit.

Before C, the complete root, preceding 1,356-byte routine and 1,496-byte native
reference caller each had closed control flow, all words reachable, and one
complete hit across all 22 authenticated modules/43 placements. A conservative
1,971-JSON candidate audit resolved every initial 11 and expanded 84 numeric
observation by exact image/module/field/extent role. Same-numbered INIT/MENU
file offsets are not GARAGE source; FOG sectors and bounded list-pool fields
are not code intervals. No prior same-module C/hold was found. Whole
GARAGE/main/INIT raw direct-transfer/address-word scans found only the real
internal branch; the nearby hi/lo scan found only the exact entry reference.
This is finite static evidence, not proof about dynamic indirect control.

The SF3 JUNGLE3 native operation metadata was a research lead; no peer C body
was read or imported. The first ordinary private and unchanged public sources
each reproduce all 40 bytes with the pinned CDK compiler/default adapter and
no GP, variants, new flags or instruction forcing. Original ZIP extraction,
Mode2/directory/full-file/interval checks and all existing report/compiler
guards remain mandatory. No bytes from SF2's distinct native 140-byte
gated-vector routine or its callee enter this scope or matched credit.
