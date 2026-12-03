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
| - `VLF.RFF`, `VRAM.HOG`, `VRAM1.HOG` | VRAM pages | [SF1 VRAM.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/VRAM.md) | same |
| - `DLF.RFF` | level data image; adds BNR HOG | [RFF.md](RFF.md), [BNR.md](BNR.md) | changed |
| - `WLDEMD.HOG` | world sectors `.EMD` (`03 05` / `03 04` variants) | [SF1 EMD.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/EMD.md) | same (all 272 SF2 disc-1 sectors parse) |
| - `<LEVEL>.BIN/.DAT/.OVL`, `MENU.HOG`, `INIT.OVL` | as SF1 | [SF1 LEVEL.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/LEVEL.md) | same layout of headers |
| - `<LEVEL>.SS` | level script (owned by agent "data") | - | new |
| - `NPC.HOG` | HOG of per-NPC HOGs (`BUDDY.HOG` -> `BUDDY.HMD`) | [MISC.md](MISC.md) | new |
| - `MUSIC.HOG` | slot present, empty in every retail FOG | - | new (unused) |
| `TITLE.HOG`, `XLOAD.HOG` | TIMs + text; boot bundle (BEEPSX bank, GLOBAL.DAT, overlays, TITLE.HOG) | [MISC.md](MISC.md) | new |
| `MPLAYER\<CHAR>1.HOG` | multiplayer characters: `AMODEL.TIM` + `MODEL.HMD` + `MODELX.HMD` | [MISC.md](MISC.md) | new |
| `MPLAYER\MPTITLE.HOG` | multiplayer menu TIMs (arena pictures) | [SF1 TIM.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/TIM.md) | new |
| `MOVIE1.HOG` / `MOVIE2.HOG` | HOG of STR movies in Mode 2 Form 2 sectors | [MISC.md](MISC.md) | new (SF1 used loose `.STR`) |
| `SCENES1.XA`, `SCENES2.XA`, `TRASH.XA` | XA-ADPCM (Form 2) | standard | renamed |

## Coverage

| Format | SF2 status |
|---|---|
| FOG | high (code: `EGSFileSearchCD` 20 x 0x1C) |
| HOG / RFF / VRAM / TIM | high (unchanged) |
| DLF additions (+0x6C/+0x70 BNR HOG) | high |
| BNR object modules | high (structure), contents = code |
| EMD / GMD / HMD | high (unchanged; verified by parsing every block on disc 1) |
| HAN / UPR / LWR | high (unchanged; 165 of 166 anims in the EXE HOG decode exactly) |
| SBNK / MMID sound banks | medium (identified, header partly decoded) |
| MOVIE*.HOG | high (directory), STR standard |
| DISK*.INF / GLOBAL.DAT | low-medium |
| .SS scripts | see agent "data" |
