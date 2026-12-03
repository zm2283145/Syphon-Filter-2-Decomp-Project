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
(`BreakDraw`, `GetSp`), which are left to the game-code agents. Each prototype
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

A LIBGPU dated January 1998 indicates a PsyQ runtime library release from the first half
of 1998 (the 4.2/4.3 generation). Matching these ranges byte-for-byte is best done
from the original library objects rather than C: the needed files are that release's
`LIBGS.LIB`, `LIBGPU.LIB`, `LIBGTE.LIB`, `LIBETC.LIB`, `LIBAPI.LIB`, `LIBC2.LIB`,
`LIBCD.LIB`, `LIBDS.LIB`, `LIBPAD.LIB`, `LIBSPU.LIB` and the SN startup object
(`2MBYTE.OBJ`/`LIBSN.LIB`). They are not downloaded or committed by this project.