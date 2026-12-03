# FOG - SF2 differences

Same container as SF1 ([SF1 FOG.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/FOG.md)): magic `0x80000001`, total sectors,
runtime base LBA, reserved word, then the directory. Changes in SF2:

| | SF1 | SF2 |
|---|---|---|
| entry size | 24 (`char name[16]`) | **28** (`char name[20]`, then `u32 start, u32 count`) |
| slots | 16 | **20** (`EGSFileSearchCD` loops 0x14 times, stride 0x1C) |
| members | 14 | 17 |

Member order in every SF2 retail FOG: `SLF.RFF, VLF.RFF, DLF.RFF, WLDEMD.HOG, VRAM.HOG,
VRAM1.HOG, MOVIE.OVL, MENU.OVL, TITLE.OVL, <LEVEL>.BIN, <level>.OVL, <LEVEL>.DAT,
MENU.HOG, INIT.OVL, <LEVEL>.SS, NPC.HOG, MUSIC.HOG` (absent members have count 0;
`MUSIC.HOG` is always absent on disc 1). Level overlays may be shared
(`MOVIE1.FOG` uses `GULAG.OVL`).

`docs/formats/tools/fog.py` detects the name length automatically (`--name-len 20` forces it).
