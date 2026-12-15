# Retail overlay code scope

The four common `BIN/*.OVL` files are byte-identical on the two supplied
NTSC-U retail discs. The intervals below use offsets in each extracted overlay
file, with an exclusive end. They cover retail **code sections**, not individual
confirmed function boundaries. The January 17, 2000 prototype `SYPHON.MAP`
names `.rdata`, `.text`, and `.data` for the same four overlay names. Its
section lengths and named symbols support the classification, but its exact
offsets differ from retail and are not copied into the retail scope.

| Overlay | Retail section offsets | Code bytes excluding fill | Matched code bytes |
| --- | --- | ---: | ---: |
| `INIT.OVL` | `[0x560, 0xFEF8)` | 63,896 | 63,896 |
| `MENU.OVL` | `[0x458, 0x8AE0)` | 34,436 | 34,436 |
| `MOVIE.OVL` | `[0x340, 0x4580)` | 16,932 | 16,932 |
| `TITLE.OVL` | `[0x7A0, 0xAC08)` | 42,084 | 42,084 |
| **Total** | | **157,348** | **157,348** |

At each start, the preceding bytes are a string or pointer table (plus any
padding) and the first included bytes disassemble as MIPS instructions. The
end transitions are especially clear:

- `INIT`: `JR RA` at `0xFEF0`, delay-slot NOP at `0xFEF4`; pointer words start
  at `0xFEF8`.
- `MENU`: `JR RA` at `0x8AD4`, delay-slot NOP at `0x8AD8`, one padding NOP;
  `0xFFFFFFFF` data starts at `0x8AE0`.
- `MOVIE`: final `JR T2` stub at `0x4574`, delay-slot instruction at `0x4578`,
  padding NOP at `0x457C`; its retail data interval `[0x4580, 0x55C0)` is
  byte-identical to mapped January prototype `.data` `[0x45D0, 0x5610)`.
- `TITLE`: `JR RA` at `0xABFC`, delay-slot NOP at `0xAC00`, one padding NOP;
  pointer words start at `0xAC08`.

The prototype map's `.text` starts/ends in overlay file coordinates are
`INIT [0x630,0x10590)`, `MENU [0x478,0x8910)`,
`MOVIE [0x350,0x45D0)`, and `TITLE [0x800,0xA810)`. These differ because
the builds changed. The map's overlay RAM groups also overlap one another;
these retail file offsets are **not** runtime load addresses. The retail
main executable contains copies of some overlay files, but their locations
inside that executable are likewise copy views.

The credited C functions are listed in `config/shared_functions.json` and
`config/overlay_functions.json`, with a [match summary](OVERLAY_MATCHES.md).
Each is compiled against the exact retail
overlay bytes before ByteMatch counts it. MOVIE additionally contains
7,240 SDK bytes in 48 allocations linked from the original PsyQ libraries.
The [SDK manifest](../../config/movie_sdk.json) identifies the retained
exports, including private code and the two omitted alignment words.
The verifier remaps internal jumps across stripped exports and checks
3,728 bytes of existing data for corroboration without additional credit.
Another 5,356 MOVIE SDK bytes come from nine C routines in
[the compiled manifest](../../config/movie_sdk_c.json). These include the
two private callbacks immediately following MemCardExist and MemCardAccept.
The 204-byte switch table at +0xB0 must also match the compiler output
for MemCardAcceptCallback. It receives no additional credit.
The 68 bytes of `_patch_card_info` are hand-written BIOS assembly, tracked
[separately](../../config/movie_sdk_asm.json) from C and linked objects.
The `movie_sdk` subset contains 12,664 code bytes in `[0x13F0,0x4580)`.

### Unowned retail alignment

The 157,384 section bytes still participate in the original section hashes.
On both US discs, the following 36 bytes are zero, follow a complete `jr ra`
and its delay slot, and end at the next independently identified boundary.
No direct branch or jump in the corresponding overlay, or literal pointer in
its file at the inferred load base, targets these words.

| File | Excluded offsets | Previous owner | Next boundary |
| --- | --- | --- | --- |
| MENU | `[0x8ADC,0x8AE0)` | `menu_08980` | data, `0xFFFFFFFF` |
| MOVIE | `[0x13EC,0x13F0)` | `MovieClose` | `DecDCTReset` (LIBPRESS) |
| MOVIE | `[0x4304,0x4310)` | `_card_create2` | `_new_card` (LIBCARD A80) |
| MOVIE | `[0x4554,0x4560)` | end of LIBCARD PATCH | `StartCARD2` (LIBCARD A75) |
| TITLE | `[0xAC04,0xAC08)` | `iProgramMpController` | pointer table |

Only these exact gaps are removed from the code denominator. The verifier
checks the return, delay slot and zero fill, and rejects exclusions that
overlap an owner or cover only part of a gap. A NOP within an exact SDK
object (including `_card_read` at `+0x457C`) remains owned by that object.

`config/overlay_code_scope.json` pins each entire retail overlay SHA-256, code
interval, and code-region SHA-256. To validate both locally extracted retail
discs and the existing function linkage, run:

```powershell
python tools/overlay_code_scope.py --verify
```

For this repository's local extraction, retail Disc 1 is
`analysis/disc1/extracted` and retail Disc 2 is `analysis/disc3/extracted`;
`analysis/disc2` contains a prototype. The inventory reports 150,040 C bytes,
7,240 SDK object bytes, 68 assembly bytes and no target-only code. Its SHA
and manifest checks do not replace the project's compiler comparison gate.
