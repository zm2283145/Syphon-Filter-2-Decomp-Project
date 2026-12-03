# SF2 new containers and files

## Embedded HOGs in the main executable
`SCUS_944.51` contains five complete HOG images linked into RAM (prototype map names
follow the SF1 pattern `gINTRFACEHog` / `gSPFXHog`):

| File offset | RAM | Content |
|---|---|---|
| 0x0B3BF0 | 0x800C33F0 | player animations (166 `.HAN/.UPR/.LWR`, SF1's `COMMON\PCHAN.HOG`) |
| 0x15AC08 | 0x8016A408 | HUD / interface TIMs (87) |
| 0x180C18 | 0x80190418 | effect TIMs (97) |
| 0x1A9AA8 | 0x801B92A8 | XLOAD bundle (BEEPSX.VB/VH, GLOBAL.DAT, INIT/MOVIE/TITLE.OVL, TITLE.HOG, ZZZZLOAD.TXT) |
| 0x1C4310 | 0x801D3B10 | TITLE.HOG |

(The RAM addresses are past the end of `.bss`; these HOGs occupy the load-time heap.)
Animation encoding is unchanged ([ANIM.md](ANIM.md)).

## XLOAD.HOG / TITLE.HOG
Disc copies of the bundles above. `TITLE.HOG`: `LOAD/NEW/ONEPLAY/TWOPLAY/SEARCH/VIDEO.TIM`
and `TITLE.TXT`.

## MPLAYER
`MPLAYER\<NAME>1.HOG` (29 characters, ~47 KB each): `AMODEL.TIM` (the character's own
texture page as a TIM), `MODEL.HMD` (full detail) and `MODELX.HMD` (low detail, flag bit 0)
- the same HMD format as SF1 ([MODELS.md](MODELS.md)). `MPTITLE.HOG` holds the
arena preview TIMs. Disc 2 carries only `MPTITLE.HOG`.

## NPC.HOG (in some FOGs, e.g. AIRBASEX)
A HOG of 16 KB-aligned HOGs, one per NPC (`BUDDY.HOG`, `ELSA.HOG`, ...), each holding
that character's `.HMD`. Lets levels stream character models.

## MOVIE1.HOG / MOVIE2.HOG
A HOG whose first sector (Mode 2 Form 1) is the directory and whose blocks are STR movies in
Mode 2 Form 2 sectors. Here the `offsets[]` are **sector numbers** and `data_off` is
0x920 (2336 = one raw Form 2 sector, i.e. "skip the directory sector"): movie `i` occupies
file sectors `offsets[i] + 1` .. `offsets[i+1]` (verified: each starts with the STR
header `60 01 01 80`). 27 movies on disc 1 (`2_1.STR` .. `ZINTRO.STR`). Payload =
standard STR v2 (MDEC + XA). Read the sectors raw (`psxdisc.Disc.xa_sector`) to split it.
## DISK1.INF / DISK2.INF / GLOBAL.DAT
Sectioned table files (`DISK*.INF` per disc, `GLOBAL.DAT` inside `XLOAD.HOG` / the EXE):

```
u16 section_count
section := u16 0xFEFE ; u16 kind ; u16 record_count ; records...
```
| kind | records (DISK1.INF) |
|---|---|
| 0x0E | 62 x `{u16 id; char text[]}` - level names, HUD/status messages, format strings (`%02d:%02d:%02d`) |
| 0x14 | 36 weapons x `{u16 id; 4 NUL-terminated strings}` - name, "taken", "ammo taken", "ammo maxed" |
| 0x10 | binary weapon/item records (sizes, flags) followed by the model and texture names they use (`GLOKSIL.GMD PISTOL1A.TIM PISTOL1B.TIM`) - record layout not decoded |

The header declares 4 sections; only 3 `0xFEFE` markers were found in DISK1.INF (the 4th
section may be empty or the binary section contains its own sub-tables).
**Confidence:** sectioning and the two string kinds high; binary section low.
## XA
`SCENES1.XA` / `SCENES2.XA` (cut-scene audio) and `TRASH.XA` are standard interleaved
XA-ADPCM; the per-level XA index of SF1 (`INGAME.XH`) is gone.

