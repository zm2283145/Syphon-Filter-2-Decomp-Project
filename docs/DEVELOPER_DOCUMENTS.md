# Locally supplied design documents

The workspace contains five additional files attributed by the contributor
to an original developer: `ai.doc`, `colo initial design.doc`,
`colo_script.txt`, `interface.doc`, and `WEAPONS.doc`. They remain local and
are excluded from Git. Their provenance and relationship to the retail build
are not independently verified.

- `WEAPONS.doc` explicitly discusses SF2 changes, calls several weapons new,
  and lists returning SF1 weapons. It can guide weapon behavior and naming
  research, subject to retail verification.
- `colo initial design.doc` describes a Rockies level with parachuting, GI
  allies, a cave-in, and snipers. Its setting and goals fit the SF2 Colorado
  material. It is a design plan, so any feature may have changed before retail.
- `colo_script.txt` contains script source syntax: `script`, `gobj`, `on`
  events, timers, conditionals, and commands such as `npc_change_weapon`.
  This is a strong lead for script-language and level-logic analysis, but it
  has not yet been matched to a compiled retail script asset.
- `interface.doc` describes proposed radar, targeting, text, and weapon UI.
  Its references to existing behavior suggest a sequel design, but it is not
  proof that each proposal shipped.
- `ai.doc` is RTF despite its `.doc` extension. Its embedded creation date is
  May 1997 and it describes a subway path network. It may be SF1-era design
  material. The later revision date does not establish which game used it.

These files can help interpret assets, game logic, and a future port. Exact
retail executable matches still require executable evidence and a rebuilt C
comparison; design prose alone contributes no ByteMatch progress.
