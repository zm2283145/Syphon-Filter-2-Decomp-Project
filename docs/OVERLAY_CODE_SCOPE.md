# Retail overlay code scope

The four common `BIN/*.OVL` files are byte-identical on the two supplied
NTSC-U retail discs. The intervals below use offsets in each extracted overlay
file, with an exclusive end. They cover retail **code sections**, not individual
confirmed function boundaries. The January 17, 2000 prototype `SYPHON.MAP`
names `.rdata`, `.text`, and `.data` for the same four overlay names. Its
section lengths and named symbols support the classification, but its exact
offsets differ from retail and are not copied into the retail scope.

| Overlay | Retail code offsets | Code bytes | Currently exact C bytes |
| --- | --- | ---: | ---: |
| `INIT.OVL` | `[0x560, 0xFEF8)` | 63,896 | 52 |
| `MENU.OVL` | `[0x458, 0x8AE0)` | 34,440 | 0 |
| `MOVIE.OVL` | `[0x340, 0x4580)` | 16,960 | 0 |
| `TITLE.OVL` | `[0x7A0, 0xAC08)` | 42,088 | 0 |
| **Total** | | **157,384** | **52** |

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

The only currently credited overlay C function is `EGSFrameLinkParent`:
`src/recovered/frame.c`, `BIN/INIT.OVL` offset `0xDE7C`, 52 bytes, target
SHA-256 `d352d1f844590e6da8f90a4bde64a2233f96a158ce6941198a0671851c65d9e7`.
Its existing exact-match entry is in `config/shared_functions.json`.
Everything else in these code intervals remains target-only. Prototype exact
hits or plausible disassembly do not receive C credit.

`config/overlay_code_scope.json` pins each entire retail overlay SHA-256, code
interval, and code-region SHA-256. To validate both locally extracted retail
discs and the existing function linkage, run:

```powershell
python tools/overlay_code_scope.py --verify
```

For this repository's local extraction, retail Disc 1 is
`analysis/disc1/extracted` and retail Disc 2 is `analysis/disc3/extracted`;
`analysis/disc2` contains a prototype. The tool reports 157,384 scoped code
bytes, 52 linked exact C bytes, and 157,332 target-only code bytes. Its SHA
and manifest checks do not replace the project's compiler comparison gate.
