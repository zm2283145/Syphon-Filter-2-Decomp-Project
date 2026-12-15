# Syphon Filter 2 decomp — GitHub Copilot handoff (2026-12-04)

> Historical notes. Paths and coverage reflect the work at the time. See the
> [source guide](../SOURCE_LAYOUT.md) for current modules and the
> [project overview](../../README.md) for verified results.

## Qualification addendum: reconciled continuation

The handoff below records the external `7aedd467` publication. It is retained
as history, not blanket current qualification. The user explicitly restarted
the continuation; its original stop note describes that earlier chat only.

At the December 4 snapshot, independent unchanged-source verification
reproduced the selected native bytes, but complete emitted allocations excluded
eight mission entries: the six GARAGE proposals, the TRAIN2 destroyed callback,
and the SLUMS2 particle callback. Their 4,568 bytes were uncredited and their
original source files remained tracked, unchanged, and unregistered. That
snapshot did not confer coverage through another manifest, a cropped function
symbol, or a retry. At that snapshot, GARAGE had 116/3,952 reviewed bytes, TRAIN2
292/636, SLUMS2 844/1,232, and all 22 mission categories totaled 8,600/15,128.
MOSCOW3's complete 240-byte callback and six assembly entries remain admitted.

December 10 follow-up: the unchanged TRAIN2 and SLUMS2 callback sources passed
complete exact 344-byte and 388-byte retail checks with the pinned PSX compiler
and were registered. The six GARAGE proposals subsequently passed complete
exact checks for their owned 3,836 bytes under the December 6 unowned zero
alignment-fill policy; five carry explicit flags. Current reviewed mission
code is 13,292/15,128 bytes; GARAGE, TRAIN2, and SLUMS2 are each complete
within their reviewed code scopes. The four-byte mission IDs remain uncredited.

The continuation also qualifies eleven additional MAIN entries: seven C
routines/2,852 bytes and four GP/SP assembly leaves/72 bytes. Together with
the seven eligible entries already published by `7aedd467`, this is an
18-entry qualified subset, not eighteen newly added functions on that head.
The net code change from that incoming head is -1,644 bytes: +2,924 newly
registered bytes, minus 4,568 unsupported bytes. No data credit changes.
The 144-byte code-denominator correction is separately documented.

See [current integration evidence](../research/SF2_CORE.md#december-4-independently-gated-handoff-integration)
and [mission scopes](../overlays/MISSION_OVERLAY_SCOPES.md). Existing source/header/recipe/
scope/input identities were retained through a normal merge; final report
provenance and guards apply to the reconciled tree. No D-drive checkout was
used or changed by this continuation. Its inputs and outputs use the assigned
worktree and legitimate private C-drive transfers, not the historical
junctions described below. The following commands and completion claims are
historical, not instructions to retry held candidates or access D originals.

## Original publisher's handoff

The user asked this chat to finish the verified batch, publish it, write this
handoff, and stop. No matching agents remain active. Resume only when the user
asks for more work.

## Repository and retail target

- Start from the latest GitHub `main` of
  `https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project.git`.
- The local checkout used for this batch is `D:/Claude/SF2/AI-Resume`, branch
  `codex/sf2-resume-20261203`, based on `23f26fe`. Check `git log -1` and
  `git status` before working; the published batch commit is newer than that
  base. `D:/Claude/SF2/AI-Continuation` and `D:/Claude/SF2/AI-Handoff` hold
  older checkpoints, not this batch's integration base.
- Retail target: NTSC-U `SCUS_944.51_MAIN`. Disc 1 and Disc 2 contain the
  same main executable; both original retail ZIPs are in `D:/Claude/SF2`.
  Prototype maps provide names and leads, but progress requires exact retail
  bytes rebuilt from tracked source.
- The local `analysis` and `local/toolchain` entries in this checkout are
  junctions to `D:/Claude/SF2/analysis` and `D:/Claude/SF2/local/toolchain`.
  They and the retail images are ignored by Git. Do not recursively clean
  through these junctions.

## Verified work in this batch

Nine authored C routines add **4,808 exact mission-overlay code bytes**:

| Retail module | Function | File interval | Bytes |
| --- | --- | --- | ---: |
| `TRAIN2.OVL` | `iTrain2DamageDestroyedCallback` | `[0x7C,0x1D4)` | 344 |
| `MOSCOW3.OVL` | `iMoscow3DamageDestroyedCallback` | `[0x28,0x118)` | 240 |
| `SLUMS2.OVL` | `iSlums2ParticleTimerCallback` | `[0x28,0x1AC)` | 388 |
| `GARAGE.OVL` | `SF2Mission_GarageFirstAction` | `[0x40,0x58C)` | 1,356 |
| `GARAGE.OVL` | `SF2Mission_GarageReferenceAction` | `[0x5B4,0xB8C)` | 1,496 |
| `GARAGE.OVL` | `iGarageDamageDestroyedCallback` | `[0xB8C,0xCFC)` | 368 |
| `GARAGE.OVL` | `SF2Mission_GarageNearAction` | `[0xCFC,0xDA0)` | 164 |
| `GARAGE.OVL` | `SF2Mission_GarageEvent18Action` | `[0xDA0,0xE2C)` | 140 |
| `GARAGE.OVL` | `iGarageFinishInit` | `[0xE2C,0xF64)` | 312 |

The previously matched 40-byte GARAGE flag setter and 76-byte `GarageInit`
complete GARAGE's current reviewed `[0x40,0xFB0)` code interval: **3,952/3,952
bytes**. Across all 22 distinct mission overlays, the current partial scope is
**13,168/15,128 matched code bytes**. This is not whole-overlay or whole-game
completion; the four-byte mission IDs remain uncredited, and unreviewed bytes
are outside these denominators. BNR module matches have separate categories.
See `docs/overlays/MISSION_OVERLAY_SCOPES.md`, `config/mission_overlay_scope.json`, and
`config/mission_overlay_functions.json`.

Six SF1-derived, authored assembly reconstructions add **2,528 exact main
executable bytes**: `EGSDisplaySetupGTE_SP` (700),
`iegsSetupGTE_800D2168` (700), `EGSDisplaySetupGTENoLight` (476),
`iegsDisplay_800D5824` (424), `iegsAddColorSaturate` (156), and
`iegsLoadGTEMatrix` (72). Their sources are under `src/asm/`, and their ledger
rows have `hand_written_assembly: true`. ByteMatch shows these in `main_asm`,
not as C decompilation. Their SF1 sources were themselves labeled assembly
reconstructions derived from SF3. The two `EGSDisplaySetupGTE*` names are
supported by the SF2 prototype map; the other labels are authored. The
previous unregistered SF3-offset scratchpad source at
`src/asm/egs_display_setup_gte_sp.s` was replaced with the exact SF1-offset
variant. See `config/sf2_functions.json` and `docs/research/SF1_CHECKS.md`.

The last SF1 read-only check was at `fbc141f`: 898 exact SF1 functions, 40
unique raw-byte SF2 retail hits, **zero unregistered** after these imports.
The SF3 read-only check at `896a147` found 108 unique SF2 hits and zero new.
Run the SF1 check after each future SF2 matching round.

## Final verification for this batch

- The full retail build completed successfully on 2026-12-04 with the paired
  disc archives and `SF_PSYQ_LIB` path below. It checked 2,044 registered
  code functions exactly and staged a ByteMatch report with 2,966 code/data
  units. The generated report and provenance are in
  `config/progress/SCUS_944.51_MAIN/`.
- `python tools/bytematch.py --ci` passed. The report shows
  `overlay_garage` at 3,952/3,952 reviewed code bytes and `main_asm` at
  16,616/16,616 bytes across 43 assembly routines. Those assembly bytes are
  tracked separately from source-level C progress.
- `python -m unittest discover -s tests` passed 38 tests. The level-script,
  main-data, overlay-data, and SDK checks passed as part of the full build.

## Reproduce and publish future rounds

From `D:/Claude/SF2/AI-Resume` in PowerShell, with locally supplied inputs:

```powershell
$env:SF_PSYQ_LIB = 'D:\Claude\SF2\sdk\4.4\psx\lib'
python tools/build_progress.py --target-exe analysis/disc1/extracted/SCUS_944.51 --disc1-archive "D:/Claude/SF2/Syphon Filter 2 (USA) (Disc 1).zip" --disc2-archive "D:/Claude/SF2/Syphon Filter 2 (USA) (Disc 2).zip"
python tools/bytematch.py --ci
python -m unittest discover -s tests
python tools/check_sf1_reuse.py --sf1-root D:/Claude/SF1/SF1-Continuation-0351fc6 --out local/investigation/sf1_next_round.json
git diff --cached --check
```

The explicit archive paths are needed to extract level-script inputs in a
fresh checkout. The explicit `SF_PSYQ_LIB` path is needed because this checkout
is nested one level deeper than the SDK tool's default relative path. The
SDK check using that path verified 217 library routines and 64,652 bytes.
Stage both `config/progress/SCUS_944.51_MAIN/report.json` and
`provenance.json` with each tracker change. Confirm GitHub Actions and
ByteMatch ingestion after pushing verified commits with Git CLI.

## Remaining investigated code

- `LABS1.OVL` `[0x28,0x1FC)`, 468 bytes: natural C candidates compile to 472
  bytes because of vector-register and color-mask scheduling. Evidence:
  ignored `local/investigation/labs1_nonmatch_ledger_agent.md` and
  `local/investigation/labs1_train2/nonmatch_ledger.md`.
- `MOSCOW3.OVL` has one uncredited complete routine: `[0x600,0x6EC)`,
  236 bytes (first branch delay slot differs). Rounds 63 and 64 matched
  `[0x3A0,0x600)` and `[0x118,0x3A0)` in full. Earlier candidate evidence:
  ignored `local/investigation/moscow3/*variants.md` and companion candidates.
- The other 20 mission categories, including GARAGE, fully match their
  **reviewed code intervals**. Review code/data boundaries before expanding
  any scope; current progress must not imply full module completion.
- The ignored `local/investigation/` sources and manifests are research
  evidence, not tracked progress. Do not register a nonmatching candidate.

The original discs, maps, and SDK libraries are local inputs only. No game
image, executable, extracted overlay, library archive, or unverified scratch
source belongs in Git.
