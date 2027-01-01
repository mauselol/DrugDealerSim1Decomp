import struct
import unittest
from types import SimpleNamespace

from tools.explain import Row, references, report


class Explain(unittest.TestCase):
    def explain(self, game, ours):
        return "\n".join(report(game, ours, {7: 42}, {100: "Work"}, lambda addr, size: b"A" * size))

    def test_shifted_call_uses_object_offset_and_addend(self):
        obj = SimpleNamespace(secs=[(0, 0, 0, [(8, 1, 4)])], syms={1: ("Work", 0, 0, 0, 2)})
        refs = references(obj, bytes(8) + struct.pack("<i", 4), ("f", 0, 1, 0, 2), 0, {"Work": 96})
        text = self.explain([Row(2, "call", 100)], [Row(7, "call", refs[8])])
        self.assertIn("shifted calls: Work", text)
        self.assertIn("~line 42", text)

    def test_repeated_call_does_not_hide_an_extra_call(self):
        game = [Row(2, "call", 100), Row(4, "call", 200), Row(6, "call", 100)]
        text = self.explain(game, [*game[:1], Row(3, "call", 100), *game[1:]])
        self.assertIn("1 unpaired YOURS calls: Work", text)
        self.assertNotIn("agree in order", text)

    def test_wrong_constant_at_a_new_offset(self):
        text = self.explain([Row(3, "load", 100)], [Row(7, "load", b"B")])
        self.assertIn("check constant", text)

    def test_jump_must_land_on_the_paired_operation(self):
        game = [Row(0, "jump", edge=3), Row(2, "read"), Row(3, "end")]
        tail = [Row(5, "read"), Row(7, "end")]
        self.assertIn("paired destinations", self.explain(game, [Row(0, "jump", edge=7), *tail]))
        self.assertIn("check edge", self.explain(game, [Row(0, "jump", edge=5), *tail]))

    def test_moved_store(self):
        game = [Row(1, "read"), Row(2, "add"), Row(3, "store")]
        text = self.explain(game, [Row(7, "store"), Row(8, "read"), Row(9, "add")])
        self.assertIn("possible moves: store", text)
        self.assertIn("~line 42", text)
