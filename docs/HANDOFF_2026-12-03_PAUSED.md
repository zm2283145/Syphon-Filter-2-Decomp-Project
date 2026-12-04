# SF2 decomp handoff — paused 2026-12-03

The user directed this chat to finish the handoff and stop. No new matching
round, build, test, match integration, or push to `main` was performed for this
handoff. The overlay agents are stopped.

## Starting point

- Repository: `D:/Claude/SF2/AI-Continuation`.
- This checkout: branch `codex/sf2-handoff`, commit `681a49d518d06953fc18ecf67ab91e47e517564a`.
- GitHub `main` as observed after a read-only fetch: `23f26fe4f8a9d6edb7d43828496afc991c4abd60`.
- `681a49d` is an ancestor of GitHub `main`. Other work advanced `main`; its
  source and progress report are newer than this checkout. Start any future
  integration from the current `main` after checking its head again. Do not
  push this older branch over `main`.
- The newer `main` report at `23f26fe` records 423,628 matched code bytes out
  of 1,102,312 reviewed, and 207,218 matched data bytes out of 207,312 reviewed.
  These are report values read from Git; this handoff did not rebuild them.
- This checkout's report at `681a49d` records 49,164 matched code bytes out
  of 1,180,376 reviewed, and 2,032 matched data bytes out of 6,196 reviewed.
  The older category detail is in [the prior handoff](HANDOFF_2026-12-02.md).

## Materials and pending work

- Claude's separate paused handoff is `D:/Claude/SF2/AI-Handoff/SF2_HANDOFF.md`.
  Its published checkpoint is older than both refs above. Preserve its
  investigation evidence and holds; do not treat its preliminary R135 lead as
  a verified match.
- `src/recovered/overlay_*_candidate.c` files in this checkout are untracked
  scratch candidates. They were not integrated or credited by this handoff.
  Ignored `local/investigation/` files are also investigation material.
- The earlier overlay scope and ByteMatch setup is documented in
  [the prior handoff](HANDOFF_2026-12-02.md), [ByteMatch](BYTEMATCH.md), and
  [mission overlay scopes](MISSION_OVERLAY_SCOPES.md). Check the versions on
  current `main` before using them, because that branch has advanced.
- SF1 was inspected read-only: `D:/Claude/SF1/SF1-Continuation-0351fc6` was
  at `d7f36da` when this handoff was written. No SF1 reuse scan or import was
  performed after the stop instruction.

When the user explicitly resumes the decomp, inspect current GitHub refs and
the latest SF2 and SF1 handoffs before assigning rounds. Credit and publish
only retail byte-exact source matches after the repository's full checks.

**Paused. No matching agent or helper is running.**
