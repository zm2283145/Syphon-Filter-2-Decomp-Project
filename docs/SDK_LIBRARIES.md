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
`ReadVarLen`, `StoreMyGP`/`MyGP`/`TheirGP`) and two uncertain helpers
(`BreakDraw`, `GetSp`), which were left to the game-code agents. `GetSp` (retail `0x800F9264`, 16 bytes) equals LIBAPI `A95/GetSp` and is no longer credited as game assembly (2026-12-06, `tools/audit_library.py`). Each prototype
symbol was placed in retail by a 12-instruction signature with relocated fields
(J/JAL targets, LUI and load/store/immediate low halves) masked, searched in
address order. A range is a contiguous run of library symbols, ending at the
retail start of the next non-library symbol. Static library functions that are
not in the map fall inside their module's run.

| Retail range | Bytes | Libraries (by exported names) |
| --- | ---: | --- |
| `0x800EFC6C`-`0x800F86B0` | 35,396 | LIBGS, LIBGPU, LIBGTE, LIBETC, LIBPAD, LIBCD, LIBC2, SN startup |
| `0x800F9244`-`0x800F9264` | 32 | LIBC2 (`strlen`, `srand`) |
| `0x800FEE98`-`0x8010008C` | 4,596 | LIBGTE, LIBCD (streaming), LIBC2 |
| `0x80100200`-`0x80104B40` | 18,752 | LIBGPU, LIBGS, LIBGTE, LIBC2, LIBETC, LIBAPI, LIBPAD, LIBCD, LIBSPU |
| `0x80104D3C`-`0x80104E0C` | 208 | LIBSPU |
| `0x8010515C`-`0x801052F0` | 404 | LIBSPU, LIBAPI |
| `0x80105328`-`0x80105338` | 16 | LIBAPI (`OpenEvent`) |
| `0x8010587C`-`0x801087DC` | 12,128 | LIBSPU, LIBAPI, LIBC2, LIBCD, LIBDS, LIBGTE, LIBPAD |
| **Total** | **71,532** | |

The library-to-name assignment is by exported function name and is indicative;
exact module boundaries inside a run come from the library archive itself.

## SDK version evidence

Version strings linked into the retail executable:

* LIBGPU `$Id: sys.c,v 1.140 1998/01/12 07:52:27 noda Exp yos $`
* LIBETC `$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $`
* LIBCD `$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp yos $`
* `Library Programs (c) 1993-1997 Sony Computer Entertainment Inc., All Rights Reserved.`

Comparing the library objects themselves settles the release: with relocated fields
masked, **Runtime Library 4.4** reproduces 265 functions (69,192 of the 71,532 bytes in
the SDK ranges), while 4.3 reproduces only 56,904 bytes and is a strict subset (for
example LIBGPU `P41` and LIBPAD `PADIF`/`PADPORTD`/`PADSEQD` exist only in 4.4).
Library modules are not always contiguous in retail (in LIBGPU `SYS`, `ResetGraph` is
followed directly by `SetDispMask`), so matching is done per function.

## Credit from the original library objects

`config/sdk_functions.json` lists 217 library routines (64,652 bytes) not already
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
