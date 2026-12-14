# US linking status

**No complete executable or overlay has linked yet.** These counts measure
objects that link together at fixed addresses and match both US discs.
They are not a percentage of game content, bytes, or playability.
The [ByteMatch report](US_VERIFICATION.md) checks pieces individually and
is independent of this experiment.

## MAIN

**689/2,382 objects (28.9%)** form a self-contained fixed-address link.
The linked sections match 222,182 bytes on both discs: 138,216 `.text`,
73,248 `.data`, 10,193 `.rodata` and 525 `.sdata`. These are physical
section sizes, not additional ByteMatch credit.

The first source-only trial linked 516 of 2,306 objects. The current
inventory adds 76 original, relocation-free PsyQ exports. All 76 link,
alongside 486 source-built functions and 127 source-built data objects.
That is 613 of the original 2,306 source objects (26.6%). The other 150
SDK manifest entries are not yet translated to relocatable inputs and
are outside the current object count.

All 2,382 inputs combine into a **relocatable** object (`ld.lld -r`),
which permits unresolved references. The full fixed-address link fails.
There are no duplicate global definitions. Of the 1,315 unresolved names,
737 point into the startup-cleared BSS range `[0x8011F48C, 0x80142150)`,
including `gPlayerInfo` and `gExeTick`. The linker uses the established
GP of `0x8011EC64`; it does not create BSS objects from guessed addresses.
Five name conflicts were disambiguated across nine callers by selecting
unique existing definitions at their recorded destinations. `gCameraArray`
and `gWeaponInfo` still have inconsistent bindings. There are also 52
overlapping read-only section pairs, including 16 identical table ranges
emitted by both a function and a separate data object.

## Overlays

**45/452 objects (10.0%)** link across four independent shared-overlay
subsets. MOVIE's two linked objects are data only. The overlays reuse
[runtime addresses](OVERLAY_RUNTIME_MAPPING.md), so each gets its own
link. MAIN imports remain unresolved unless the overlay itself defines them.
The inventory uses 440 distinct function objects and 12 data objects.
The historical shared INIT trial for `EGSFrameLinkParent` duplicates
the same file offset and is not included twice. Mission overlays, BNR
modules and non-object report units are not part of these links.

| Target | Input objects | Linked objects | Verified bytes | Missing names | Binding conflicts | Overlap pairs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| MAIN | 2382 | 689 | 222182 | 1315 | 2 | 52 |
| INIT | 175 | 14 | 2172 | 651 | 1 | 1 |
| MENU | 109 | 19 | 1876 | 303 | 0 | 7 |
| MOVIE | 31 | 2 | 4080 | 140 | 0 | 1 |
| TITLE | 137 | 10 | 1256 | 309 | 1 | 6 |

## Reproduce the audit

Start with a fresh [US retail build](US_VERIFICATION.md#rebuild-the-report-against-both-us-discs).
Use `ld.lld` 18.1.6 on PATH or set `SF_LINK_ZIG` to the Zig 0.13.0
executable to use its bundled LLD. Keep `SF_PSYQ_LIB` set to the private
4.4 library directory.

```sh
python3 link/combined.py MAIN
python3 link/combined.py ALL --partial --check-status
```

The first command tries the full link and currently exits nonzero. The
second also attempts full links but explicitly accepts verified subsets.
It checks the README badges and table above against fresh measurements.
Run it before publishing any change to the counts. Replace `ALL` with an
individual target and omit `--check-status` to inspect just that target.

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
