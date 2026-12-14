# US linking status

**No complete executable or overlay has linked yet.** These counts measure
objects that link together at fixed addresses and match both US discs.
They are not a percentage of game content, bytes, or playability.
The existing [ByteMatch bars](https://bytematch.dev/zm2283145/Syphon-Filter-2-Decomp-Project?version=SCUS_944.51_MAIN)
measure bytes instead. Solid means linked and verified; striped means
matched individually. All tracked code and data still match.

| US scope | Linked code / tracked bytes | Linked data / tracked bytes |
| --- | ---: | ---: |
| MAIN | 214,328 / 834,720 | 86,030 / 106,598 |
| Overlays | 12,880 / 287,500 | 5,144 / 22,197 |
| Level scripts | - | 0 / 97,332 |
| Overall (1,188 of 3,422 report units) | 227,208 / 1,122,220 | 91,174 / 226,127 |

Only whole report units within verified sections count. A single object
can cover several units. The 96-byte ParticleUpdateGlass storage slot
is not code. A 24-byte compiler table covers a complete 20-byte MAIN
unit but only four bytes of its neighbor. Those four bytes and the
16 and 364 bytes inside larger INIT and TITLE tables get no credit.

## MAIN

**1,094/2,382 objects (45.9%)** form a self-contained fixed-address link.
The linked sections match 301,730 bytes on both discs: 214,424 `.text`,
73,248 `.data`, 11,973 `.rodata` and 2,085 `.sdata`. These are physical
section sizes, not additional ByteMatch credit.

The first source-only trial linked 516 of 2,306 objects. The current
inventory adds 76 original, relocation-free PsyQ exports. All 76 link,
alongside 889 source-built functions and 129 source-built data objects.
That is 1,018 of the original 2,306 source objects (44.1%). The other 150
SDK manifest entries are not yet translated to relocatable inputs and
are outside the current object count.

The measured inputs plus `link/runtime.c` combine into a **relocatable** object (`ld.lld -r`),
which permits unresolved references. The full fixed-address link fails.
There are no duplicate global definitions. Of the 1,255 unresolved names,
677 point into the startup-cleared BSS range `[0x8011F48C, 0x80142150)`.
The runtime support object defines shared storage, not file bytes. Its
NOBITS sections must agree with active references. `GameSysLevelStop`
clears 2,744 bytes and `SetupMultiplayer` accesses two 1,372-byte records;
the second player symbol aliases the second record. The linker uses the established
GP of `0x8011EC64`; it does not create BSS objects from guessed addresses.
Five name conflicts were disambiguated across nine callers by selecting
unique existing definitions at their recorded destinations. `gCameraArray`
and `gWeaponInfo` still have inconsistent bindings. There are also 44
overlapping read-only section pairs, including 16 identical table ranges
emitted by both a function and a separate data object.

Since `a508e69b`, 362 additional MAIN objects link on the same inventory.
`InitPointSources` and `SortHMDs` establish ten 44-byte records. The
initialized camera pointer selects record two. This and the sound and
sector storage definitions unlock the two remaining `.sdata` objects.
The display pool, input maps, voice channels, animation slots and text
windows use the array bounds and strides in their matched consumers.
For identical embedded constants, the linker can redirect a local section
reference to the named object in a larger source table. This keeps
`MovementGobjAttachToParent` and the other users of `D_8010A7BC` linked
without discarding its neighboring constants or counting it twice.

## Overlays

**84/452 objects (18.6%)** link across four independent shared-overlay
subsets. MOVIE's two linked objects are data only. The overlays reuse
[runtime addresses](OVERLAY_RUNTIME_MAPPING.md), so each gets its own
link. Each link includes actual verified MAIN dependencies, rechecked
against MAIN on both discs but never counted again. Since `a508e69b`,
26 more overlay objects link with no change in the measured set.
The inventory uses 440 distinct function objects and 12 data objects.
The historical shared INIT trial for `EGSFrameLinkParent` duplicates
the same file offset and is not included twice. Mission overlays, BNR
modules and non-object report units are not part of these links.

| Target | Input objects | Linked objects | Verified bytes | Missing names | Binding conflicts | Overlap pairs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| MAIN | 2382 | 1094 | 301730 | 1255 | 2 | 44 |
| INIT | 175 | 42 | 8728 | 405 | 1 | 1 |
| MENU | 109 | 27 | 3184 | 243 | 0 | 7 |
| MOVIE | 31 | 2 | 4080 | 125 | 0 | 1 |
| TITLE | 137 | 13 | 2412 | 268 | 1 | 6 |

## Reproduce the audit

Start with a fresh [US retail build](US_VERIFICATION.md#rebuild-the-report-against-both-us-discs).
Use `clang` and `ld.lld` 18.1.6 on PATH or set `SF_LINK_ZIG` to the Zig 0.13.0
executable to use its bundled LLD. Keep `SF_PSYQ_LIB` set to the private
4.4 library directory.

```sh
python3 link/combined.py MAIN
python3 link/combined.py ALL --partial --check-status --stage-report
```

The first command tries the full link and currently exits nonzero. The
second also attempts full links but explicitly accepts verified subsets.
It checks the README badges and table above against fresh measurements.
Run it before publishing any change to the counts. Replace `ALL` with an
individual target and omit both reporting options for a diagnostic run.
An overlay invocation first links MAIN. `--stage-report` updates only
US completion metadata and the report digest, not the matched inventory.

Each run writes `audit.json`, `combined.o`, linker scripts, maps, logs
and `closed.elf` under ignored `local/build/combined/<target>/`. The audit
lists definitions, per-object relocation bindings, conflicts, aliases,
overlaps and the selected objects. The linker reads `.o` files, not
ByteMatch target slices. It shortens only verified zero alignment tails
in working copies. SDK code comes from original library symbols checked
against manifest hashes, never from retail relocation fields.

The subset excludes objects with missing or ambiguous dependencies, then
removes their dependents until the remaining set is closed. When a linked
function emits its own table, overlapping data objects are excluded and
dependencies checked again. Real definitions can satisfy alternate names;
no missing function or variable is supplied by a stub or address assignment.
Unused declarations can remain in the symbol table, but no unresolved
relocations are allowed. Every linked section must match its address,
extent, manifest fingerprint and bytes on both discs.
