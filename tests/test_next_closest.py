import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import dds  # noqa: E402


class Closest(unittest.TestCase):
    def test_reads_what_is_left(self):
        text = "// name: x\n// attempt: 1 of 9 bytes right, 40 of 41 instructions match\n"
        self.assertEqual(dds.missing_instructions(text), 1)
        self.assertIsNone(dds.missing_instructions("// name: x\n"))


if __name__ == "__main__":
    unittest.main()
