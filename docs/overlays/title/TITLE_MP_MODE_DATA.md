# TITLE multiplayer mode tables

The January 17, 2000 prototype MAP names adjacent initialized objects
`mTitleMpMode` (28 bytes) and `mMpPositions` (8 bytes) at TITLE file
`[0xB280, 0xB2A4)`. Their 36-byte contents occur in retail TITLE at
`[0xB6B0, 0xB6D4)`, with the same two-disc bytes and the same object order.
The inferred retail addresses are `0x80157000` and `0x8015701C`.

[`src/overlays/title/data/title_mp_mode_data.c`](../../../src/overlays/title/data/title_mp_mode_data.c)
uses typed integer arrays and places both in `.data` so their symbols remain
adjacent as in retail. The pinned linker adds 12 trailing zero padding bytes;
these are excluded from the credited 36-byte region.

Verify against both retail discs and against the pinned fingerprint:

```powershell
python tools/match_title_mp_mode.py
python tools/match_title_mp_mode.py --verify
```

Both modes rebuild **36/36 exact bytes**, SHA-256
`2d4f7bd67540a5a02da80556d7cb023dd6dcd255d3f9281e6595f3fd871f5f4e`.
A read-only comparison finds an exact 36-byte copy in SF3 retail TITLE2 at
file offset `0xC7C0`; SF1 retail TITLE and SF3 retail TITLE do not contain it.
The SF3 copy supports shared data lineage but gives no extra SF2 credit.
