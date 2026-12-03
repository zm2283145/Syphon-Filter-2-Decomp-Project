# Text, menus and fonts (SF1)

> **SF2 note:** this document was written for SF1 and re-verified on the SF2 retail disc: the layout is identical (every block of the extracted levels parses with `docs/formats/tools`). Function addresses quoted are SF1 prototype (`SIPHON.MAP`) addresses; the same function names exist in the SF2 prototype `SYPHON.MAP`.


**Confidence:** medium (locations verified in the files; renderer names from SIPHON.MAP).

## Where strings live
SF1 has no separate string database: all text is compiled into code/data.
| Place | Content |
|---|---|
| `SCUS_942.40` .data/.rdata | HUD/pick-up messages (`String*Msg` functions, `gStringFillerText`, `gLevelPrettyNames`, `gLoadingStringFmt`) |
| level overlay `<level>.OVL` (also embedded in `DLF.RFF`) | mission briefing / radio text, right after the overlay's 0x18-byte header (`Terrorist resistance is heavy...`) |
| `MENU.OVL`, `TITLE.OVL` | menu captions (`Briefing\nOptions\nWeapons...`, memory-card messages) |
| `MENU.HOG` `WEAPDESC.TXT` | inventory weapon descriptions: plain CRLF text, one block per weapon starting with its upper-case name (`SILENCED 9MM`), tab-separated stat lines (`Fire rate\tIII`), `*` separators |
| `MENU.HOG` `ZZZZZZZZ.PAD` | literal text "This file is needed to prevent the much despised last-sector bug." + zeros - CD padding, not data |

Strings are 8-bit ASCII with `\n` line breaks; `%s`/`%d` placeholders are formatted with
`sprintf` before `TextAddString*`.

## Fonts
`COMMON\INTRFACE.HOG` holds `FONTA.TIM`, `FONTB.TIM` (4640 bytes each) and `FONTC.TIM`
(10876 bytes): 8-bit TIMs uploaded to fixed VRAM positions. Glyphs are not described by a
file - the per-character UV rectangles are tables in the executable (SF2's matched data:
`mCapitalLetterCoords`, `mLowerLetterCoords`, `mNumberCoords`, `mMiniLetterCoords`,
SF2 `src/data/text_letter_coords.c`; SF1 has the same scheme). Text is drawn as sprites by
the `Text*` system (`TextInitialize`, `TextSpriteInitialize`, `TextAddWindow`,
`TextAddString`, `TextStringRect`; `s/text.c`).

## Open questions
- Exact SF1 addresses/layout of the letter-coordinate tables (port from SF2's matched data).
## SF2
SF2 moved most text into data files: `DISK1.INF` / `DISK2.INF` and `GLOBAL.DAT` (sectioned string tables, see MISC.md), `TITLE.TXT`, `MENU.TXT`, `WEAPDESC.TXT` in HOGs. Fonts are in the HUD HOG embedded in the executable (`FONT*.TIM`).
