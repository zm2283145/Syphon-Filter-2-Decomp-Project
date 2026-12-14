# US linking status

The [matching report](US_VERIFICATION.md) verifies individual allocations.
The link badges describe a different milestone: combining real definitions
without filling missing pieces with retail bytes or stand-in addresses.
Neither badge represents a bootable game.

## MAIN

**In progress.** The first symbol inventory covers 2,128 source-built
function objects and 178 data objects. No global definition was duplicated,
but 1,830 names used by relocations had no same-name definition in these
objects. Some are aliases; others require SDK or runtime-storage definitions.
The individual matcher's address assignments are not definitions.

## Overlays

**In progress.** INIT, MENU, MOVIE and TITLE need separate links because
their [runtime address ranges](OVERLAY_RUNTIME_MAPPING.md) overlap.
The shared overlay inventory contains 441 source-built function objects,
including the shared INIT routine and MOVIE SDK C and assembly. A per-file
byte match alone does not establish a complete link.
