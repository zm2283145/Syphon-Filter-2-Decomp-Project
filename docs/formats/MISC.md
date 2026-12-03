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
- the same HMD format as SF1 ([MODELS.md](MODELS.md)). `AMODEL.TIM` is one full 8-bit page stored
with position (512, 0) / CLUT (768, 480), but every MP model's polygons address page 15 with
CLUT row 30 (`tpage 0x8F`, CLUT (768, 510)): the loader uploads the page where the model
points, not at the TIM's own position (export: `gltf.py char MODEL.HMD --model-tim <NAME>1.HOG`;
checked on `BAGLAD1`, every UV sample lands on opaque texels). `MPTITLE.HOG` holds the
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
Common table files, read by INIT.OVL `iLoadCommonDatFile` (SF2 prototype 0x8015DF84) with the
same section reader and handler table as the level DAT ([LEVEL.md](LEVEL.md)), starting at
offset 0 and with the "level file" flag clear:

```
s16 section_count
section := 0xFE* ; s16 type ; s16 count ; count x (0xFE* ; entry)
```
| File | Sections (type:count) |
|---|---|
| SF2 `DISK1.INF` | 14:62, 20:36, 16:2, 15:34 |
| SF2 `GLOBAL.DAT` (XLOAD) | 14:75, 20:36, 22:21, 16:2, 15:34 |
| SF3 `GLOBAL.DAT` (XLOAD) | 14:75, 20:42, 22:19, 16:2, 15:40 |

`docs/formats/tools/level.py FILE` dumps them; every file is consumed to its last byte (SF3
`GLOBAL.DAT` has one pad byte).

* **14 string table** - `{s16 id; text}`: the first 41 entries go to one global table
  (level names, HUD messages), the next ones (up to 73) to a second; the rest are skipped.
* **20 item strings** - `{s16 item; name; "taken"; "ammo taken"; "ammo maxed"}`.
* **22 movie data** - `{u8 movie; u8; u8}` stored into two byte tables indexed by movie.
* **16 level bitfields** - two u32, no entry framing.
* **15 weapon table** - one record per weapon (`iCmnFileWeaponTable` fills a 0x24-byte runtime
  record; the field names below are the runtime offsets they land in):

| Bytes | Field |
|---|---|
| s16 | weapon id (record index) |
| s16 | first description-string index (0xFFFF = none) |
| u8 x3 | record +0x0C, +0x0D, +0x0E |
| u8 | bits 24-26 of word +0x0C |
| u8 | bit 6 of word +0x10 |
| u8 | bits 8-13 of word +0x10 |
| u8 x2 | +0x12, +0x13 |
| s16 | +0x14 (multiplied by 32 when stored) |
| s16 | +0x16 |
| u32 x4 | packed into word +0x18: bits 0-5, 6-15, 16-25, 26-30 |
| u8 x2 | bits 0-2 and 3-5 of word +0x10 |
| u8 | bits 27-29 of word +0x0C |
| u8 x4 | +0x1C..+0x1F |
| u8 x3 | 24-bit value at +0x20 |
| u8 prev, u8 next | `WeaponSetPreviousNextIDs` (weapon-cycle order) |
| string | weapon name (record +0x00) |
| u8 n | number of description strings |
| n strings | description lines (into a global table at the index above); when the index is 0xFFFF a single string is skipped instead |

The layout is from the SF2 prototype handler and parses every retail SF2/SF3 file exactly;
the meanings of the packed parameter fields (damage, range, clip, model/texture selection...)
are not traced - see the weapon code (`Weapon*` in the map) for that.
**Confidence:** framing and string sections high; weapon parameter meanings low.
## XA
`SCENES1.XA` / `SCENES2.XA` (cut-scene audio) and `TRASH.XA` are standard interleaved
XA-ADPCM; the per-level XA index of SF1 (`INGAME.XH`) is gone.

