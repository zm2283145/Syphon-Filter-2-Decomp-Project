# RFF (SLF / VLF / DLF) - SF2 differences

`VLF.RFF` is unchanged. `SLF.RFF` keeps the chained-HOG layout but the bank payloads
changed ([SOUND.md](SOUND.md)). `DLF.RFF` keeps the SF1 header ([SF1 RFF.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/RFF.md))
and adds:

| Off | Field |
|---|---|
| 0x68 | offset of the `MENU.HOG` directory copy (as SF1 retail) |
| 0x6C | offset of the **BNR HOG** - object code modules ([BNR.md](BNR.md)) |
| 0x70 | size of the BNR HOG |

Region order (AIRBASE): header, level overlay image, levdata, world BIN, perm HOG
(now also contains object `.EMD` models such as `CHAIR.EMD`, `DOOR.EMD`,
`SCRIM.EMD`, in the same EMD format as world sectors), menu HOG directory, BNR HOG,
HAN HOG (optional), terrain cache image.

At runtime `__relocDispatch` reads `levelLoadHeader->image + hdr[0x6C]` to find modules
(prototype 0x80029AB4).
