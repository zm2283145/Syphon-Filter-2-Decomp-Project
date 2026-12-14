# Sony SDK library code in SCUS_944.51

`config/sdk_ranges.json` lists the retail `.text` ranges occupied by Sony PsyQ
runtime-library objects (and the SN Systems startup `__SN_ENTRY_POINT`/`__main`).
ByteMatch reports these units in the `main_sdk` category, a view of `main_code`
(the code denominator is unchanged). A copy for the agents is in
`agents/_claims/SDK-RANGES.txt`.

## How the ranges were found

The January 2000 prototype `SYPHON.MAP` names every exported library function.
Library objects are linked after the game objects, starting with
`Gssub_make_matrix` (prototype `0x800EDC80`, retail `0x800EFC6C`) and running to
the end of `.text`, interleaved with the 989 Studios sound library (`snd_*`,
`ReadVarLen`, `StoreMyGP`/`MyGP`/`TheirGP`). Two initially uncertain helpers
are now confirmed as SDK code: `BreakDraw` (retail `0x800F86B0`, 148 bytes)
matches LIBGPU `BREAK/BreakDraw`, and `GetSp` (retail `0x800F9264`, 16 bytes)
matches LIBAPI `A95/GetSp` and is not credited as game assembly. Each prototype
symbol was placed in retail by a 12-instruction signature with relocated fields
(J/JAL targets, LUI and load/store/immediate low halves) masked, searched in
address order. A range is a contiguous run of library symbols, ending at the
retail start of the next non-library symbol. Static library functions that are
not in the map fall inside their module's run.

| Retail range | Bytes | Libraries (by exported names) |
| --- | ---: | --- |
| `0x800EFC6C`-`0x800F8744` | 35,544 | LIBGS, LIBGPU, LIBGTE, LIBETC, LIBPAD, LIBCD, LIBC2, SN startup |
| `0x800F9244`-`0x800F9274` | 48 | LIBC2 (`strlen`, `srand`), LIBAPI (`GetSp`) |
| `0x800FEE98`-`0x8010008C` | 4,596 | LIBGTE, LIBCD (streaming), LIBC2 |
| `0x80100200`-`0x80104B40` | 18,752 | LIBGPU, LIBGS, LIBGTE, LIBC2, LIBETC, LIBAPI, LIBPAD, LIBCD, LIBSPU |
| `0x80104D3C`-`0x80104E0C` | 208 | LIBSPU |
| `0x8010515C`-`0x801052F0` | 404 | LIBSPU, LIBAPI |
| `0x80105328`-`0x80105338` | 16 | LIBAPI (`OpenEvent`) |
| `0x8010587C`-`0x801087DC` | 12,128 | LIBSPU, LIBAPI, LIBC2, LIBCD, LIBDS, LIBGTE, LIBPAD |
| **Total** | **71,696** | |

The library-to-name assignment is by exported function name and is indicative;
exact module boundaries inside a run come from the library archive itself.

## Retail alignment

The gross ranges above include 132 bytes of non-code alignment. The SDK
code view covers 71,564 bytes after those exclusions. The [manifest](../config/main_code_exclusions.json)
pins the 15 intervals and their SHA-256 values. Each follows `jr ra` and
its delay slot on both US discs. No direct branch, jump or aligned literal
pointer targets the fill. No alignment bytes receive code or data credit.

Eleven original PsyQ exports link through the complete module end,
including 96 trailing zero bytes in total. The remaining four intervals
are at the two retained LIBCD SYS boundaries, the end of LIBCD BIOS and
the end of the longer retail `CdGetDiskType` body. Their surrounding
symbol distances also match the January map; see each entry for the
retained exports, sizes and module layout.

The eight-byte prefixes before `puts`, `_96_remove` and `InitGeom` are
**not** alignment. LIBC A63, LIBAPI C114 and LIBGTE MSC00 export at +8.
The following code links exactly, but byte 6 of each prefix differs
between the supplied library and retail. All 24 bytes stay unmatched.

## SDK version evidence

Version strings linked into the retail executable:

* LIBGPU `$Id: sys.c,v 1.140 1998/01/12 07:52:27 noda Exp yos $`
* LIBETC `$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $`
* LIBCD `$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp yos $`
* `Library Programs (c) 1993-1997 Sony Computer Entertainment Inc., All Rights Reserved.`

Comparing the library objects themselves settles the release: in the original survey
of 71,532 SDK-range bytes, with relocated fields masked, **Runtime Library 4.4**
reproduced 265 functions (69,192 bytes), while 4.3 reproduced only 56,904 bytes
and is a strict subset (for
example LIBGPU `P41` and LIBPAD `PADIF`/`PADPORTD`/`PADSEQD` exist only in 4.4).
Library modules are not always contiguous in retail (in LIBGPU `SYS`, `ResetGraph` is
followed directly by `SetDispMask`), so matching is done per function.

## Credit from the original library objects

`config/sdk_functions.json` lists 224 named routines and two private code allocations (67,884 bytes) not already
rebuilt from C: library, module, symbol, retail address, size and retail SHA-256.
`tools/match_sdk.py` reads each routine's `.text` from the PsyQ 4.4 LIB file with the
repository's own parser (`tools/psyq_lib.py`; the LIB files stay outside Git, path
`SF_PSYQ_LIB`, default `../../sdk/4.4/psx/lib`), places it at its retail address and
requires every non-relocated byte to equal retail, every relocated word to keep its
instruction bits, and calls between listed routines to reach their retail addresses.
Only relocation fields take their linked values from the image, as a linker would.
`build_progress.py` credits these units in `main_code`/`main_sdk`; CI cannot read the
SDK, so `match_sdk.py --verify` checks the manifest and its placement only. Routines
rebuilt from C (`src/sdk/`) are listed in `config/sf2_functions.json` instead.

Round 70 adds `BreakDraw` and the 32-byte `StSetMask` at `0x800FFD7C`
(LIBCD `C_010/StSetMask`). `StSetStream` and MOVIE call `StSetMask` at that
entry. No SDK source or object is included in the repository.

Round 71 adds `GsSetWorkBase`, `CdSyncCallback`, `CdReadyCallback`,
`SetVideoMode`, and `GetSp`. Prototype ordering distinguishes
the similar callback setters; the native matcher verifies each identified
library routine against its complete retail allocation.

## Private library code in the US executable

Round 155 independently resolves all 217 text relocations for two private
allocations using [sdk_private.py](../tools/sdk_private.py). Both sections
must equal retail in full. The linked data provides corroboration only.
Each code allocation is a single report unit, with no inferred function count
inside the private block.

* LIBPAD PADIF has no exported code symbol. Its entire 1,584-byte text runs
  from 0x80106BD4 to 0x80107204. The 48-byte data section starts 16 bytes
  before padIntFunc and contains five relocated callback addresses. The
  adjacent 192 bytes match LIBPAD WAITRC2. The prototype names and three
  calls to setRC2wait support using its two exports in place of the identical
  LIBMCX aliases. That correction adds no bytes.
* LIBCD CDREAD starts with 1,376 private bytes before its first export,
  CdReadBreak. Retail omits that export and places CdRead at 0x800F7568
  immediately after the private prefix at 0x800F7008. The verifier checks
  the 80-byte string section, the 64-byte data section and the 16-byte
  EVENT data with CD_cbread at 0x8011CEA8 and CD_read_dma_mode at
  0x8011CEAC. CdRead references the data base at 0x800F75E8 and the DMA
  mode at 0x800F768C. The previous label at 0x8011BD98 was a placeholder.

Round 156 reconstructs CdGetDiskType at 0x800FEF48 from C. The US
routine is 360 bytes, while the available LIBCD TYPE export is 340.
The last 12 bytes before bcmp are alignment and remain uncredited.

Round 160 reconstructs the private US LIBCD BIOS interrupt handler from
C at 0x80102EBC. Its 1,380 bytes end at CD_sync. The linker places the
five generated switch targets at 0x8010C064 for comparison, without
extra code credit. The assembler schedules reorder regions directly
after expanding MOVE as PsyQ ADDU. The same option reproduces MOVIE
MemCardGetDirentry. MOVIE _card_create2 uses a separate option to
let GNU as choose the address temporary for indexed loads.
