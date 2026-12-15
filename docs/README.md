# SF2 documentation

[Project status](../README.md) · [Source layout](SOURCE_LAYOUT.md) · [Test guide](../tests/README.md) · [Asset formats](formats/README.md)

## Working with the project

| Task | Start here |
| --- | --- |
| Find a function or rebuild a module | [Source layout](SOURCE_LAYOUT.md) and [module checker](../tools/check_us_module.py) |
| Compare the two US discs | [US verification](US_VERIFICATION.md) and [retail build](../tools/build_progress.py) |
| Check linked output or reproduce the boot checks | [Link audit](LINKING.md) and [link tools](../link) |
| Compare PAL revisions | [Regional releases](REGIONAL_VERSIONS.md), [manifests](../regional) and [regional checks](../regional/verify.py) |
| Understand the percentages | [ByteMatch](BYTEMATCH.md), [US reports](../config/progress) and [PAL reports](../regional/progress) |
| Inspect level files | [Level scripts](LEVEL_SCRIPTS.md), [asset formats](formats/README.md) and [format tools](formats/tools) |

## What the builds cover

- **Main executable** · [Code boundaries](RETAIL_CODE_SCOPE.md), [initialized data](MAIN_DATA.md), [SDK libraries](SDK_LIBRARIES.md)
- **Overlays** · [Code boundaries](overlays/OVERLAY_CODE_SCOPE.md), [runtime addresses](overlays/OVERLAY_RUNTIME_MAPPING.md), [C matches](overlays/OVERLAY_MATCHES.md)
- **Overlay data** · [Data ranges](overlays/OVERLAY_DATA.md), [MOVIE globals](overlays/MOVIE_GLOBALS_DATA.md), [TITLE tables](overlays/title)
- **Missions and packed objects** · [Scope and placement](overlays/MISSION_OVERLAY_SCOPES.md), [BNR format](formats/BNR.md)

## Research and history

[Research](research) records the evidence behind the [SF2 core](research/SF2_CORE.md)
and [shared code](research/SHARED_CODE.md), including comparisons with
[SF1](research/SF1_CHECKS.md) and [SF3](research/SF3_CHECKS.md). The
[design document inventory](research/DEVELOPER_DOCUMENTS.md) describes
private reference material.

The [archive](archive) preserves early findings and dated handoffs. Use the
[source guide](SOURCE_LAYOUT.md) to locate a function mentioned under an old
filename. Current measurements are in the [project overview](../README.md).
