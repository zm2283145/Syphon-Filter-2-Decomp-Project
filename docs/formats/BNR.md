# BNR - relocatable object-class code modules (SF2, also SF3)

**Confidence: high** for container/loading (prototype `__relocDispatch` 0x80029AB4,
`SYSRelocInit` 0x80029A70, map groups `_obj_<name>_*`); the payload is MIPS code.

## Where
A HOG inside `DLF.RFF` (header +0x6C offset, +0x70 size, see [RFF.md](RFF.md)) holding
`OBJ_<NAME>.BNR` blocks, e.g. AIRBASE: `OBJ_DOOR, OBJ_DORP, OBJ_GEN, OBJ_GLSS, OBJ_INTR,
OBJ_LIT, OBJ_SNKF, OBJ_SWIT, OBJ_TGT`. Only the classes a level uses are included.

## Content
Each block is the `.text` (followed by `.rdata`) of one object class, linked separately at
**origin 0** - the prototype map has a group per class (`_obj_door_org = 0`,
`_obj_door_text_size`, `_obj_door_rdata_obj`, ...; classes: beam cat door dorp efx efx2
efx3 efx4 elef elev fire fnpc gen glss heli imag intr ldet lir lit lrot lspt nvis nvns
para part path prop rain rot scam snd snkf snow swit tgt veh). There is no header and no
data/bss section: the block is executed in place.

- Internal calls use PC-relative `bal`; calls into the engine use absolute `jal` into the
  main executable (all `jal` targets in the AIRBASE modules lie in 0x80000000-0x801FFFFF);
  globals are addressed absolutely (`lui 0x8011..0x8013`). Hence a module is
  position independent and needs no relocation table.
- Entry point = offset 0. `__relocDispatch(obj, entry, a2, a3)` looks up the class in
  `gDispatchFunctions` (0x83 entries; +0 function pointer, +4 flags bit 0 = resolved,
  +8 class name), on first use resolves `"%s.BNR"` with `EGSHogGetBlockByName` in the
  level's BNR HOG, caches the pointer, then calls it as `fn(obj, 0, a2, a3)`.
  `SYSRelocInit` clears the resolved flags on level load.

`OBJ_TGT.BNR` is reported as 157920 bytes only because it is the last HOG block and runs
to the end of the enclosing data; its real length is bounded by DLF header +0x70.

## Matching note
These modules are game code (object behaviours); they are outside the main-EXE/overlay
ByteMatch scopes today. Extract with `docs/formats/tools/rff.py DLF.RFF -x OUT` (no BNR split
yet) or `docs/formats/tools/hog.py` on the region at header +0x6C.
