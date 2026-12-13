import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import forced_matches  # noqa: E402


class ForcedMatchAuditTests(unittest.TestCase):
    def test_forced_rows_are_well_formed(self):
        _, errors = forced_matches.audit()
        self.assertEqual(errors, [])


if __name__ == "__main__":
    unittest.main()
