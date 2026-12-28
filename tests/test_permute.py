import io
import random
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest.mock import patch

from tools import permute
from tools.permute import variants


def rewrites(body, kind):
    source = "void example()\n{\n    " + body + "\n}\n"
    return [text for k, text in variants(source, random.Random(42)) if k == kind]


class PermuteTests(unittest.TestCase):
    def test_address_keeps_call_order(self):
        body = "uint8* data = (uint8*)self;\n    Free(data + 32);\n    Clear(data + 16);"
        result, = rewrites(body, "address")
        self.assertIn("auto elementAddress = data + 16;\n    Free(data + 32);\n    Clear(elementAddress);", result)
        self.assertFalse(rewrites(body.replace("Free", "Remember(data); Free"), "address"))

    def test_guarded_field_stays_guarded(self):
        results = rewrites("struct Item {\n    int32 id;\n};\n    return !(a.id == b.id && a.ptr->num == b.ptr->num);", "temporary")
        self.assertEqual(len(results), 2)
        for result in results:
            self.assertIn("&& a.ptr->num == b.ptr->num", result)
        self.assertFalse(rewrites("return a.ptr && a.ptr->num == b.num;", "temporary"))

    def test_move_cannot_cross_use_or_escape(self):
        self.assertTrue(rewrites("float value; if (ok) { Work(); value = 1.0f; }", "move"))
        for stmt in ("Keep(&value);", "Keep(value);", "value = 2.0f;"):
            self.assertFalse(rewrites(f"float value; {stmt} Work(); value = 1.0f;", "move"))
        self.assertFalse(rewrites("Work(); value = 1.0f;", "move"))

    def test_split_preserves_initialization_order(self):
        result, = rewrites("int32 num = Read(a, b);", "split")
        self.assertIn("int32 num;\n    num = Read(a, b);", result)
        self.assertFalse(rewrites("int32 num = 1, other = 2;", "split"))

    def test_array_stops_at_first_use(self):
        result, = rewrites("TArray<int32> items = {};\n    Work();\n    Fill(items);\n    More();", "move")
        self.assertIn("Work();\n    TArray<int32> items = {};\n    Fill(items);", result)

    def test_store_stops_at_same_field_and_calls(self):
        source = """#include "types/Sample.h"
void Reset(Sample* obj)
{
    obj->a = 1;
    obj->b = 2;
    obj->a = 3;
    Observe(obj);
    obj->b = 4;
}
"""
        with tempfile.TemporaryDirectory() as tmp, patch("dds.SRC", Path(tmp)):
            header = Path(tmp) / "include/types/Sample.h"
            header.parent.mkdir(parents=True)
            header.write_text("struct Sample {\n    int32 a;\n    int32 b;\n};\n")
            results = [t for k, t in variants(source, random.Random(42)) if k == "store"]
        self.assertEqual(len(results), 2)
        for result in results:
            self.assertLess(result.index("a = 1"), result.index("a = 3"))
            self.assertLess(result.index("Observe"), result.index("b = 4"))

    def test_equal_score_can_lead_to_match(self):
        source = "void example()\n{\n    int a = Read();\n    int b = Read();\n}\n"
        seen = set()

        def score(text, *_):
            self.assertNotIn(permute.key(text), seen)
            seen.add(permute.key(text))
            if "int a;" in text and "int b;" in text:
                return (float("inf"),), "MATCH"
            return (1,), "tie"

        with tempfile.TemporaryDirectory() as tmp, patch("dds.LOCAL", Path(tmp)):
            path = Path(tmp) / "1.cpp"
            path.write_text(source)
            log = io.StringIO()
            with patch("dds.find_source", return_value=path), patch.object(permute, "score", score), redirect_stdout(log):
                permute.permute(1, 5, 1, None, None, 42, {})
            self.assertIn("0x1: start tie", log.getvalue())
            self.assertIn("MATCH  <- split", log.getvalue())
            self.assertEqual(source, path.read_text())
            self.assertTrue((Path(tmp) / "permute/1.cpp").is_file())
