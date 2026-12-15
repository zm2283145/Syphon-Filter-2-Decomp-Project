# SF2 US source layout

The US game code is grouped by subsystem and by the file the game loads.
These groupings are for navigation. They do not establish the original
developers' filenames or compiler boundaries.

| Area | Source | C modules | Distinct matched routines |
| --- | --- | ---: | ---: |
| Main executable | [main](../src/main) | 82 | 2,029 |
| INIT, MENU, MOVIE and TITLE | [overlays](../src/overlays) | 21 | 430 |
| Mission overlays | [missions](../src/missions) | 22 | 105 |
| Packed objects | [bnr](../src/bnr) | 38 | 184 |
| Total | | 163 | 2,748 |

The count covers the functions previously spread across 1,672 source files.
It counts `EGSFrameLinkParent` once even though the manifests record two
placements. [Assembly](../src/asm), [SDK routines](../src/sdk),
[data](../src/data) and [level scripts](../src/scripts) retain their own build
rules. The TITLE and MOVIE data declarations live under each overlay's
`data/` directory. [Earlier MOVIE work](../src/overlays/movie/legacy.c)
has no current function manifest entries and earns no additional credit.

## Names and addresses

Search the [MAIN manifest](../config/sf2_functions.json) by US address,
then open the entry's `source_path`. A prototype name and a name inferred
from behavior are different kinds of evidence:

| US address | Current name | How to identify it |
| --- | --- | --- |
| `0x8002A7E0` | [SysExecute](../src/main/system.c) | [MainLoop](../src/main/game.c) calls this frame update in states 0 and 5. It drains the message queue before processing movement requests. |
| `0x8002B4C4` | [SysLoadOverlay](../src/main/system.c) | The prototype map places this loader between `SysLoadFromLoadHog` and `iSysFinallyPause`. It tries the open archive before reading from CD. |
| `0x8002DA38` | [LevelMissionFailed](../src/main/level.c) | The prototype map places it between the failure fade and the timer setter. The script and timer callers pass the failed objective. |
| `0x800FAF08` | [snd_StartPanSweep](../src/main/audio/playback.c) | Inferred from the six arguments and the pan event it schedules. The four-argument `snd_SetSoundNoteFine` is a different routine at `0x800FB4C4`. |
| `0x8002AC88` | [SysPostMessage](../src/main/system.c) | The sender selects a preparation callback. Priority 5 dispatches immediately; other priorities enter the queue. |

Use the release's own manifest for PAL addresses. In overlays, search
by file **and** offset: unrelated routines can share an address.

## Shared regional code

The nine PAL builds use the same modules for shared functions. Each PAL
report references all 163 modules, including the 22 mission and 38 packed
object modules. At consolidation, 2,621 of the 2,748 distinct US functions
appeared under the same name and source path in **every** PAL report.

Use the [regional manifests](../regional) to check which version of a
function a build selects. PAL-specific implementations remain in
[regional/src](../regional/src). A change to a shared function can affect
multiple builds, even when their addresses or compiler settings differ.
Run `python3 regional/verify.py` to rebuild the PAL checks and
`python3 regional/regional.py --ci` to verify the regional reports.

## Find code

| Task | Starting points |
| --- | --- |
| Startup, game loop and state changes | [game.c](../src/main/game.c), [system.c](../src/main/system.c), [gamestate.c](../src/main/gamestate.c) |
| Object behavior and level setup | [gameobj.c](../src/main/gameobj.c), [level.c](../src/main/level.c), [INIT objects](../src/overlays/init/gameobj.c) |
| Controller and player | [joystick.c](../src/main/joystick.c), [player.c](../src/main/player.c), [movement.c](../src/main/movement.c) |
| Rendering and sound | [engine](../src/main/engine), [camera.c](../src/main/camera.c), [audio](../src/main/audio) |
| NPCs and collision | [npc.c](../src/main/npc.c), [collision.c](../src/main/collision.c), [sight.c](../src/main/sight.c) |
| HUD and menus | [interface.c](../src/main/interface.c), [MENU](../src/overlays/menu), [TITLE](../src/overlays/title) |
| Script execution | [interpreter.c](../src/main/script/interpreter.c), [script commands](../src/main/script), [script sources](../src/scripts) |

Functions are ordered by address within MAIN subsystems and by file offset
within overlays. For example, `BNR/OBJ_VEH.BNR` maps to
[veh.c](../src/bnr/veh.c), and `MISSION/TRAIN.OVL` maps to
[train.c](../src/missions/train.c). Similar addresses in different overlays
can belong to unrelated functions.

Historical notes and external source attributions may mention
`src/recovered/`. Look up the function name in the current
[MAIN](../config/sf2_functions.json), [shared](../config/shared_functions.json),
[overlay](../config/overlay_functions.json) or
[mission and BNR](../config/mission_overlay_functions.json) manifest.
Each entry's `source_path` points to its current definition.

## Rebuild selected modules

From the repository root, run

```sh
python3 tools/check_us_module.py src/main/game.c src/main/gameobj.c
python3 tools/check_us_module.py src/missions/train.c src/bnr/veh.c
```

The checker selects every matching US manifest entry for the named paths
and compares the rebuilt functions against the pinned fingerprints. It
keeps the results separate from the full build. No disc image is needed
for this check.

The matching compiler takes one function at a time. Some functions use
different local declarations for the same external symbol or need different
compiler versions and flags. Passing a whole merged file to a C compiler
can produce declaration conflicts. Use the module checker to preserve
the individual compiler inputs. The [joint link](LINKING.md#reproduce-the-audit)
combines the resulting objects in the full [US retail build](US_VERIFICATION.md).
