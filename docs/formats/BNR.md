# BNR - relocatable object-class code modules (SF2, also SF3)

**Confidence: high** for the container and extracted MIPS payload; retail runtime
loading/call binding remains incomplete. Prototype `__relocDispatch` 0x80029AB4,
`SYSRelocInit` 0x80029A70 and `_obj_<name>_*` groups are image-specific naming leads,
not independently qualified retail loader addresses or contracts.

## Where
A HOG inside `DLF.RFF` (header +0x6C offset, +0x70 size, see [RFF.md](RFF.md)) holding
`OBJ_<NAME>.BNR` blocks, e.g. AIRBASE: `OBJ_DOOR, OBJ_DORP, OBJ_GEN, OBJ_GLSS, OBJ_INTR,
OBJ_LIT, OBJ_SNKF, OBJ_SWIT, OBJ_TGT`. Only the classes a level uses are included.

## Content
Each block is the `.text` (followed by `.rdata`) of one object class, linked separately at
**origin 0** - the prototype map has a group per class (`_obj_door_org = 0`,
`_obj_door_text_size`, `_obj_door_rdata_obj`, ...; classes: beam cat door dorp efx efx2
efx3 efx4 elef elev fire fnpc gen glss heli imag intr ldet lir lit lrot lspt nvis nvns
para part path prop rain rot scam snd snkf snow swit tgt veh). The prototype
description has no separate module header or data/bss section; the retail
allocation and execution location are not established by that description.

- Internal calls can use PC-relative `bal`; external `jal` instructions encode
  low-28-bit targets. Their runtime upper nibble, provider identity and residency
  still require independent qualification. A nominal address need not belong to
  MAIN: the FIRE module's low28 `0x15FA48` corresponds to the already-registered
  `FIREObjInit` in `BIN/INIT.OVL`, without proving that overlay is resident.
- The prototype loading description associates offset 0 with a class dispatch,
  a `"%s.BNR"` lookup in the level's BNR HOG, and a cached function pointer. This
  is not a complete retail loader/allocator/callback ABI proof.

## Independently executed retail binding boundary

For the authenticated retail MAIN input
`75a360bf7465dfdec85c14f9ba93862aae2531b48d83fd8d82ba8c9fffa13d33`,
the existing 528-byte dispatch table at `0x8010C3D4` and 1328-byte data object
at `0x80108AF0` match their entire registered source arrays.

| Existing class carrier | Stub address | Produced A1 address word |
| --- | --- | --- |
| `OBJ_EFX4` | `0x80108C4C` | `0x80108C5C` |
| `OBJ_NVIS` | `0x80108CDC` | `0x80108CEC` |
| `OBJ_FIRE` | `0x80108E3C` | `0x80108E4C` |

Each on-disk stub starts with `lui t0,0x8001; ori t0,t0,0; jalr a1,t0; nop`.
Its transfer therefore reaches the **placeholder `0x80010000`**, while the link
written to A1 is stub+16. It does not establish a runtime BNR heap base or the
selected loader address. Actual `SysPostMessage` execution reached these three
stubs in 768 bounded priority-5/type-2 cases; execution stopped before the
placeholder's first instruction, with real load and branch delays retained.
No held loader or BNR body was executed.

The separately qualified `SYSRelocInit` at `0x8002A050` examines word+20 at each
of its 132 table-selected addresses and clears it **only when the full word is
exactly 1**. Complete native execution with six flag values confirms that it
does not patch the stubs' first 16 bytes. These are minimum observed views,
not recovered complete descriptor declarations or a flags-bit interpretation.

The runtime patch writer, resulting loader target, BNR lookup/allocation,
cached entry lifetime, provider contracts and overlay residency remain
unqualified. Existing native-only EFX4/NVIS/FIRE evidence and all independent
holds stay intact; this trace adds no C, ASM or data coverage.

`OBJ_TGT.BNR` is reported as 157920 bytes only because it is the last HOG block and runs
to the end of the enclosing data; its real length is bounded by DLF header +0x70.

## Matching note
These modules are eligible tracked game code and have separate retail module
categories in the overlay denominator. Only independently confirmed registered
source receives coverage; a catalog code interval or syntactic CFG closure does
not establish runtime entry, ABI or provider qualification. Existing extracted
inputs and catalog identities are retained; no new asset extraction or exhaustive
scope gate is required for an unrelated source batch.
