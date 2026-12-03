# Asset formats - Syphon Filter 2

SF2 reuses the SF1 engine formats almost unchanged. This directory documents **what is
different from SF1**; unchanged formats link to the SF1 documents
(https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats). All statements were checked against the US retail discs (SCUS-94451 / SCUS-94492)
and the December 21 1999 prototype `SYPHON.MAP` (`analysis\disc4`).
Assets are not part of ByteMatch tracking. `docs/formats/tools/` is the same stdlib-only tool
set as in the SF1 repo (identical code; all tools accept SF2 files).

```
python docs/formats/tools/psxdisc.py "Syphon Filter 2 (USA) (Disc 1).bin" extract local/assets/sf2-d1
python docs/formats/tools/fog.py local/assets/sf2-d1/FOG/AIRBASE.FOG -x local/assets/sf2-d1/fogx   # 20-char names auto-detected
python docs/formats/tools/rff.py local/assets/sf2-d1/fogx/AIRBASE/DLF.RFF -x local/assets/sf2-d1/rffx
python docs/formats/tools/models.py obj --hog local/assets/sf2-d1/fogx/AIRBASE/WLDEMD.HOG -o airbase.obj
```

## Disc inventory (US retail)

| Path | Format | Doc | vs SF1 |
|---|---|---|---|
| `SCUS_944.51` / `SCUS_944.92` | PS-X EXE; **embeds 5 HOGs** (player anims, HUD TIMs, effect TIMs, XLOAD, TITLE) | [MISC.md](MISC.md) | new: SF1 loaded these from `COMMON\` |
| `BIN\INIT.OVL, MENU.OVL, MOVIE.OVL, TITLE.OVL` | code overlays | - | same |
| `DISK1.INF` / `DISK2.INF` | string/table database (level names, messages, weapon table) | [MISC.md](MISC.md) | new |
| `FOG\*.FOG` | level container, 20 slots x 28 bytes | [FOG.md](FOG.md) | changed |
| - `SLF.RFF` | chained HOGs, VB + **SBNK** banks + **MMID** | [SOUND.md](SOUND.md) | changed |
| - `VLF.RFF`, `VRAM.HOG`, `VRAM1.HOG` | VRAM pages | [VRAM.md](VRAM.md) | same |
| - `DLF.RFF` | level data image; adds BNR HOG | [RFF.md](RFF.md), [BNR.md](BNR.md) | changed |
| - `WLDEMD.HOG` | world sectors `.EMD` (`03 05` / `03 04` variants) | [EMD.md](EMD.md) | same (all 272 SF2 disc-1 sectors parse) |
| - `<LEVEL>.BIN/.DAT/.OVL`, `MENU.HOG`, `INIT.OVL` | as SF1 | [LEVEL.md](LEVEL.md) | same layout of headers |
| - `<LEVEL>.SS` | level script (owned by agent "data") | - | new |
| - `NPC.HOG` | HOG of per-NPC HOGs (`BUDDY.HOG` -> `BUDDY.HMD`) | [MISC.md](MISC.md) | new |
| - `MUSIC.HOG` | slot present, empty in every retail FOG | - | new (unused) |
| `TITLE.HOG`, `XLOAD.HOG` | TIMs + text; boot bundle (BEEPSX bank, GLOBAL.DAT, overlays, TITLE.HOG) | [MISC.md](MISC.md) | new |
| `MPLAYER\<CHAR>1.HOG` | multiplayer characters: `AMODEL.TIM` + `MODEL.HMD` + `MODELX.HMD` | [MISC.md](MISC.md) | new |
| `MPLAYER\MPTITLE.HOG` | multiplayer menu TIMs (arena pictures) | [TIM.md](TIM.md) | new |
| `MOVIE1.HOG` / `MOVIE2.HOG` | HOG of STR movies in Mode 2 Form 2 sectors | [MISC.md](MISC.md) | new (SF1 used loose `.STR`) |
| `SCENES1.XA`, `SCENES2.XA`, `TRASH.XA` | XA-ADPCM (Form 2) | standard | renamed |

## One-command extraction
```
python docs/formats/tools/extract_all.py "Syphon Filter 2 (USA) (Disc 1).bin" -o local/export [--levels A,B] [--all-anims]
```
Detects the game from the executable, unpacks the disc, every FOG / RFF / HOG, and writes an
organised tree: `common/png` (all TIMs, including the HOGs embedded in the executable),
`common/sound`, and per level `world.gltf` (textured), `models/*.gltf`, `characters/*.gltf`
(skinned; the player with every animation), `sound/<bank>/*.wav`, `music/*.mid`, `png/menu`,
`level.json` (and SF1 `mission.json`), plus `mplayer/` characters for SF2/SF3.
Each step is logged to `extract_log.txt`; a failing step is logged and skipped. STR movies and
XA audio stay in `disc/` (standard Sony formats). Checked on the extracted retail discs (AIRBASE: world, 36 objects, 5 characters, banks, MIDI, level.json; 29 MPLAYER characters; 6 TIM HOGs incl. the 3 embedded in the EXE).
Give an already extracted disc folder instead of the image to skip the ISO step. Output goes
only to `-o` - keep it in an ignored folder such as `local/`.

## Coverage

All documents in this directory are standalone (SF2-verified). "Extractor-ready" = the layout
is known well enough to convert the data offline and a tool in `docs/formats/tools/` does it
(or the format is a Sony standard).

| Format | Doc | SF2 confidence | Extractor-ready | Tool |
|---|---|---|---|---|
| FOG container | [FOG.md](FOG.md) | high | yes | `fog.py` |
| HOG archive (also embedded in the EXE: `hog.py --scan`) | [HOG.md](HOG.md) | high | yes | `hog.py` |
| SLF / VLF / DLF images (+ BNR HOG) | [RFF.md](RFF.md) | high | yes | `rff.py` |
| BNR object-code modules | [BNR.md](BNR.md) | high (container); payload is MIPS code | yes (split) | `rff.py -x` |
| VRAM pages / TIM | [VRAM.md](VRAM.md), [TIM.md](TIM.md) | high | yes | `vram.py`, `tim.py` |
| EMD world sectors / object EMDs | [EMD.md](EMD.md) | high | yes: textured glTF / OBJ+MTL (per-sector VRAM pages, vertex colours) | `gltf.py`, `models.py` |
| GMD / HMD models (levels, MPLAYER, NPC.HOG) | [MODELS.md](MODELS.md) | high (skeleton resolved) | yes: skinned glTF + skeleton + textures; GMD / object EMD glTF | `gltf.py`, `models.py` |
| HAN / UPR / LWR animations (incl. EXE-embedded HOG) | [ANIM.md](ANIM.md) | high | yes: glTF animations on the HMD skeleton | `gltf.py`, `anim.py` |
| Level BIN / DAT (+ DAT section stream: briefing, objectives, use/lock/object/NPC strings, sounds, movies) | [LEVEL.md](LEVEL.md) | high (object parameter words medium) | yes (JSON) | `level.py` |
| SBNK / MMID sound banks, VB | [SOUND.md](SOUND.md) | high (a few header words open) | yes: WAV per sample (loops, unity note) + JSON sounds/programs/tones, MIDI per stream | `rff.py` (split), `sound.py` |
| MOVIE*.HOG (STR) | [MISC.md](MISC.md) | high | yes (sector offsets) | `psxdisc.py` |
| DISK*.INF / GLOBAL.DAT tables | [MISC.md](MISC.md) | high (weapon ammo / damage / rate / noise / flash fields traced; a few flags open) | yes (JSON, incl. weapon table and bitfields) | `extract_all.py` | one-command extraction of a whole disc (see above) |
| `ovltext.py` | SF1 briefings / objectives from the level-spec overlays (SF1 only) |
| `level.py` |
| Text / fonts | [TEXT.md](TEXT.md) | medium | yes | `hog.py`, `tim.py` |
| `.SS` level scripts | [../LEVEL_SCRIPTS.md](../LEVEL_SCRIPTS.md) (data agent) | - | see that doc | - |
| STR / XA | - | Sony standard | yes | - |