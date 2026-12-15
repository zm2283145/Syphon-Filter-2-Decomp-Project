# SF2 tests

Run the same discovery command as [GitHub Actions](../.github/workflows/bytematch.yml)
from the repository root. The workflow uses Python 3.12 on Ubuntu 24.04
with `cpp` and `binutils-mipsel-linux-gnu`.

```sh
python3 -m unittest discover -s tests
```

| Group | Coverage | Run only this group |
| --- | --- | --- |
| [Matching](matching) | C, assembly, data, SDK routines and scripts | `python3 -m unittest discover -s tests/matching` |
| [Linking](linking) | Link inputs, layouts, runtime tables and disc reconstruction | `python3 -m unittest discover -s tests/linking` |
| [Regions](regions) | PAL variants, shared data, overlays and localization | `python3 -m unittest discover -s tests/regions` |
| [Reports](reports) | Scope, match evidence and ByteMatch views | `python3 -m unittest discover -s tests/reports` |

For one test file, use `python3 -m unittest discover -s tests -p 'test_us_source_modules.py'`.
Keep an `__init__.py` in each group so Python's discovery step visits the folder.

For comparisons against original disc images, see [US verification](../docs/US_VERIFICATION.md)
and [regional releases](../docs/REGIONAL_VERSIONS.md).
