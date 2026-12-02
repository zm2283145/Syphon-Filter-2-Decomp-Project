# Inferred retail overlay RAM mapping

The retail overlay code inventory uses file offsets. Static references in the
two byte-identical NTSC-U retail discs now give strong candidate RAM bases for
those files. For an overlay, an address in its loaded image is **base + file
offset**. These are inferred mappings, not addresses copied from the January
prototype map or from the main executable's embedded overlay copies.

| Overlay | Inferred RAM base | Code file interval | Mapped code RAM interval | Internal-call alignment |
| --- | --- | --- | --- | ---: |
| `INIT.OVL` | `0x80158878` | `[0x560,0xFEF8)` | `[0x80158DD8,0x80168770)` | 241/241 calls; 112/112 unique targets |
| `MENU.OVL` | `0x80142150` | `[0x458,0x8AE0)` | `[0x801425A8,0x8014AC30)` | 160/160 calls; 50/50 unique targets |
| `MOVIE.OVL` | `0x80142150` | `[0x340,0x4580)` | `[0x80142490,0x801466D0)` | 165/182 calls; 46/54 unique targets |
| `TITLE.OVL` | `0x8014B950` | `[0x7A0,0xAC08)` | `[0x8014C0F0,0x80156558)` | 234/248 calls; 70/81 unique targets |

The alignment probe decoded every MIPS `JAL` in each retail code interval
whose target lies in `0x80140000`–`0x8017FFFF`. It collected candidate
function entries from the first code offset, addresses immediately after
`JR RA` delay slots, and common stack-frame prologues. For every target and
candidate entry, it scored `target - entry` as a possible file base. `INIT`
has a unique 241-hit maximum at `0x80158878` (next best 70). `MENU` has a
unique 160-hit maximum at `0x80142150` (next best 33). The candidate bases
also put every one of their counted call targets inside the respective code
interval and on an observed entry. This is stronger than subtracting one
hand-picked symbol address.

`MOVIE` and `TITLE` also have clear score peaks: 165 versus 68 for `MOVIE`,
and 234 versus 49 for `TITLE`. A few decoded targets do not align to the
simple entry heuristic; they may target another simultaneously addressable
overlay or a nonstandard entry. `MOVIE` has an independent data check: the
retail data interval `[0x4580,0x55C0)` exactly matches the January prototype
data interval `[0x45D0,0x5610)`. Retail instructions reference its mapped
`gNumDecodingBuffers`, `gRingBufferNumSectors`, and `gMovieOpenFlag` fields at
`0x801466EC`, `0x80146704`, and `0x80146710`. Subtracting their retail file
offsets `0x459C`, `0x45B4`, and `0x45C0` gives `0x80142150` in all three
cases, the same base found for `MENU`. The January map likewise places menu
and movie in one overlapping overlay group.

`TITLE` has a second function-call cross-check: its `iInitializeSave` call to
`0x80151C44` maps to file offset `0x62F4`, the mapped `iInitializeQuery`
entry; `iExecuteLevel` calls `0x8014D008`, mapping to file offset `0x16B8`,
the mapped `iKillCursor` entry. Data references to `0x80156BE4` and
`0x80158498` map to plausible initialized-data and zero-tail offsets
`0xB294` and `0xCB48`. The exact retail TITLE data symbols remain unsettled.
The January `mModes` pointer-table span `[0xAE94,0xB074)` aligns with retail
TITLE data around `[0xB2A4,0xB484)`. Its mapped `iInitializeChooser` pointer
changes from `0x801531B8` to retail `0x80151E28`; the latter subtracts to
file offset `0x64D8` under the inferred base and lands on its retail code.

The `MENU` rdata pointer table at file offsets `0x438`–`0x457` contains
addresses `0x8014A860`, `0x8014A878`, `0x8014A898`, `0x8014A8DC`,
`0x8014A920`, `0x8014A950`, `0x8014A960`, and `0x8014A974`.
Subtracting `0x80142150` maps them to code offsets `0x8710`, `0x8728`,
`0x8748`, `0x878C`, `0x87D0`, `0x8800`, `0x8810`, and `0x8824`; disassembly
confirms the first entries immediately after a preceding `JR` stub.

This static evidence does not establish when each overlay is loaded, the
relocation or cache policy, or whether multiple files with the same base can
coexist. It should be checked against the retail overlay loader before using
these addresses as a complete runtime lifecycle model. Exact C matching can
still use a different address as a linker copy view when the emitted bytes are
independent of that choice; the scope and target hash must always refer to
the extracted retail overlay file.
