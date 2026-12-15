# TITLE filename pointer table

The January 17, 2000 prototype MAP places `mFilenameArray` at TITLE file
`0xA95C` and bounds it by `mFileHeader` 60 bytes later. Its 15 pointers
address successive 40-byte records in `mFileList`, which the same MAP places
at the start of TITLE BSS. Retail TITLE has the corresponding 15-pointer table
at `[0xAD6C, 0xADA8)`. Its first pointer is `0x80157118`; the remaining
pointers increase by `0x28` and address BSS records. The two NTSC-U retail
discs have identical table bytes.

[`src/overlays/title/data/title_filename_array.c`](../../../src/overlays/title/data/title_filename_array.c)
expresses the table as typed C pointers into `mFileList`. The linker resolves
that external BSS symbol to the retail address, but the verifier extracts and
credits only the 60 initialized pointer bytes. It does not credit the 600-byte
file-list BSS or the linker's four padding bytes.

[`config/title_filename_array_data.json`](../../../config/title_filename_array_data.json)
pins the retail executable, overlay, region, and symbol fingerprints. Verify
both discs or rebuild against the pinned hash without disc inputs:

```powershell
python tools/match_title_filename_array.py
python tools/match_title_filename_array.py --verify
```

Both checks rebuild **60/60 exact bytes**, SHA-256
`16bdfa2310c043b3ec1a7dfc79cfe5ec3d939d7f21d227701d2098b71ec9dd7d`.
Read-only searches of SF1 retail TITLE and SF3 retail TITLE/TITLE2 found no
exact 60-byte copy; those games contribute no SF2 matching credit.
