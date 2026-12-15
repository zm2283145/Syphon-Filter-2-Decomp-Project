# TITLE mode table reconstruction

The January 17 SF2 prototype map names `mModes` from `0x80157D54` to the next
symbol at `0x80157F34`: 480 bytes. The corresponding retail TITLE overlay table
is `[0xB2A4, 0xB484)` on both discs. It contains 15 entries of 32 bytes. Each
entry has a flag word, an entry-list pointer, and six callback slots. The
prototype and retail tables have 65 identical words; 46 relocated callback
pointers map to the same named TITLE functions using retail load base
`0x8014B950`. The second-word data pointers retain the prototype's named
owners. The final mode gains an update callback in retail.

[`src/overlays/title/data/title_modes.c`](../../../src/overlays/title/data/title_modes.c) expresses the
table as a typed C initializer with symbolic function and data references.
Callback signatures are opaque; the table does not claim their parameter
types or implementations. [`config/title_modes_data.json`](../../../config/title_modes_data.json)
pins each external reference to the address observed in retail and pins the
target file, region, and executable hashes. It contains no game bytes.

Rebuild and compare the complete table against both local retail discs:

```powershell
python tools/match_title_modes.py
```

For CI without disc images, rebuild the same source with the pinned compiler
and compare its hash to the recorded retail target:

```powershell
python tools/match_title_modes.py --verify
```

Both checks produce **480/480 exact initialized-data bytes** with SHA-256
`00ac7522892e8bff6d376d2650a4e1f371065ca435a63c1c1aae589bed67591b`.
The compiled ELF and other build outputs remain under ignored `local/build/`.
No zero-filled BSS or prototype bytes receive matched credit. ByteMatch data
credit is added only when the tracker report incorporates this verified source.
